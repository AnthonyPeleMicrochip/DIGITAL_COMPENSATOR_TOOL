from dataclasses import dataclass
from datetime import datetime
from typing import List, Optional


@dataclass
class HeaderGenContext:
    comp_name_string: str
    comp_display_name: str
    comp_format: str
    fp0_freq: float
    zeros_freqs: List[float]
    poles_freqs: List[float]
    compensator: object

    # Metadata used in the generated header comment block.
    generated_at: Optional[datetime] = None
    source_config_file: str = ""
    description: str = ""
    filter_type: str = ""
    version: str = ""
    author: str = ""
    company: str = ""
    sampling_frequency_hz: float = 0.0
    bode_plot_min_freq_hz: float = 0.0
    bode_plot_max_freq_hz: float = 0.0
    bode_plot_nb_points: int = 0


_FORMAT_GENERATORS = {}


def register_format(name: str):
    def decorator(func):
        _FORMAT_GENERATORS[name] = func
        return func
    return decorator


def _build_preamble(ctx: HeaderGenContext) -> str:
    generated_at = ctx.generated_at or datetime.now().astimezone()
    h = [
        "#ifndef " + ctx.comp_name_string + "_H",
        "#define " + ctx.comp_name_string + "_H",
        "",
        "/***************************************************************************************",
        "* DSP COEFFICIENT HEADER FILE",
        "*",
        "* Generated file. Manual edits may be overwritten.",
    ]

    def add_line(label: str, value: object = "") -> None:
        h.append(f"* {label}: {value}")

    add_line("Generated at", generated_at.isoformat(timespec="seconds"))
    if ctx.source_config_file:
        add_line("Source configuration", ctx.source_config_file)
    add_line("Compensator", ctx.comp_display_name)
    if ctx.description:
        add_line("Description", ctx.description)
    if ctx.filter_type:
        add_line("Filter type", ctx.filter_type)
    if ctx.version:
        add_line("Version", ctx.version)
    if ctx.author:
        add_line("Author", ctx.author)
    if ctx.company:
        add_line("Company", ctx.company)

    h += [
        "*",
        "* FILTER PARAMETERS",
    ]
    add_line("Coefficient format", ctx.comp_format)
    if ctx.sampling_frequency_hz:
        add_line("Sampling frequency [Hz]", ctx.sampling_frequency_hz)

    h += [
        "*",
        "* LINEAR DIFFERENCE EQUATION",
        "*",
        "* Transfer function:",
        "*",
    ]

    tf_z = getattr(ctx.compensator, "transfer_function_z", None)
    if tf_z is not None:
        b_order = len(tf_z.B_Terms_DSP) - 1
        a_order = len(tf_z.A_Terms_DSP) - 1

        numerator = " + ".join(
            f"B{i}*z^-{i}" if i > 0 else "B0"
            for i in range(b_order + 1)
        )
        denominator = "1"
        if a_order:
            denominator += " + " + " + ".join(
                f"A{i}*z^-{i}" for i in range(1, a_order + 1)
            )

        h += [
            f"*   H(z) = ({numerator}) / ({denominator})",
            "*",
            "* Mathematical LDE:",
        ]

        b_terms = " + ".join(
            f"B{i}*e(n-{i})" if i > 0 else "B0*e(n)"
            for i in range(b_order + 1)
        )
        a_terms = ""
        if a_order:
            a_terms = " - " + " - ".join(
                f"A{i}*u(n-{i})" for i in range(1, a_order + 1)
            )
        h.append(f"*   u(n) = {b_terms}{a_terms}")

        h += [
            "*",
            "* DSP implementation:",
            "*   A_dsp(k) = -A(k)",
            "*   The generated A coefficients are sign-adjusted so the DSP can use",
            "*   multiply-accumulate and add operations only.",
            "*",
        ]

        dsp_b_terms = " + ".join(
            f"B{i}*e(n-{i})" if i > 0 else "B0*e(n)"
            for i in range(b_order + 1)
        )
        dsp_a_terms = " + ".join(
            f"A{i}*u(n-{i})" for i in range(1, a_order + 1)
        ) if a_order else "0"

        h += [
            f"*   y_A(n) = {dsp_a_terms}",
            f"*   y_B(n) = {dsp_b_terms}",
            "*",
        ]

        if ctx.comp_format in ("Q15", "Q31"):
            h += [
                "*   u(n) = POST_SCALER(SHIFT_A(y_A(n)) + SHIFT_B(y_B(n)))",
                "*   POST_SCALER is applied after the A and B accumulators are summed.",
                "*",
                "*   e(n) = (reference(n) - source(n)) << PRE_SHIFT",
            ]
        else:
            h += [
                "*   u(n) = y_A(n) + y_B(n)",
            ]

    h += [
        "*",
        "* POLES AND ZEROS",
        f"*   fP0 integrator pole frequency [Hz]: {ctx.fp0_freq}",
    ]
    for i, freq in enumerate(ctx.zeros_freqs):
        h.append(f"*   fZ{i + 1} zero frequency [Hz]: {freq}")
    for i, freq in enumerate(ctx.poles_freqs):
        h.append(f"*   fP{i + 1} pole frequency [Hz]: {freq}")

    h += [
        "****************************************************************************************/",
        "",
    ]
    return "\n".join(h)


def _build_footer(ctx: HeaderGenContext) -> str:
    return "\n#endif   //" + ctx.comp_display_name.upper() + "_H\n"


def generate_header_file(ctx: HeaderGenContext) -> str:
    if ctx.generated_at is None:
        ctx.generated_at = datetime.now().astimezone()

    if ctx.comp_format not in _FORMAT_GENERATORS:
        raise ValueError(
            f"Unknown coefficient format '{ctx.comp_format}'. "
            f"Supported formats: {list(_FORMAT_GENERATORS.keys())}"
        )
    h_file = _build_preamble(ctx)
    h_file += _FORMAT_GENERATORS[ctx.comp_format](ctx)
    h_file += _build_footer(ctx)
    return h_file


from . import header_gen_float
from . import header_gen_Q31
from . import header_gen_Q15
