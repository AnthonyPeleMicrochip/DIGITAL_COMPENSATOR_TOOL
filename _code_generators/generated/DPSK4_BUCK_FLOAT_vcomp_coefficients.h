#ifndef DPSK4_BUCK_FLOAT_VCOMP_H
#define DPSK4_BUCK_FLOAT_VCOMP_H

/***************************************************************************************
* DSP COEFFICIENT HEADER FILE
*
* Generated file. Manual edits may be overwritten.
* Generated at: 2026-10-27T09:39:48+01:00
* Source configuration: filter_config_DPSK4_BUCK_FLOAT_with_plant.json
* Compensator: dpsk4_buck_float_vcomp
* Description: 3P3Z Buck Voltage Compensator for DPSK4, for floating point format
* Filter type: 3P3Z
* Version: 1.0.0
* Author: Anthony PELE - M24683
* Company: Microchip Technology Inc.
*
* FILTER PARAMETERS
* Coefficient format: FLOAT
* Sampling frequency [Hz]: 500000
*
* LINEAR DIFFERENCE EQUATION
*
* Transfer function:
*
*   H(z) = (B0 + B1*z^-1 + B2*z^-2 + B3*z^-3) / (1 + A1*z^-1 + A2*z^-2 + A3*z^-3)
*
* Mathematical LDE:
*   u(n) = B0*e(n) + B1*e(n-1) + B2*e(n-2) + B3*e(n-3) - A1*u(n-1) - A2*u(n-2) - A3*u(n-3)
*
* DSP implementation:
*   A_dsp(k) = -A(k)
*   The generated A coefficients are sign-adjusted so the DSP can use
*   multiply-accumulate and add operations only.
*
*   y_A(n) = A1*u(n-1) + A2*u(n-2) + A3*u(n-3)
*   y_B(n) = B0*e(n) + B1*e(n-1) + B2*e(n-2) + B3*e(n-3)
*
*   u(n) = y_A(n) + y_B(n)
*
* POLES AND ZEROS
*   fP0 integrator pole frequency [Hz]: 1200
*   fZ1 zero frequency [Hz]: 2551
*   fZ2 zero frequency [Hz]: 3827
*   fP1 pole frequency [Hz]: 80000
*   fP2 pole frequency [Hz]: 170000
****************************************************************************************/
// DSP IIR Filter Coefficients for Compensator: dpsk4_buck_float_vcomp in FLOAT format 
#define DPSK4_BUCK_FLOAT_VCOMP_A1                        (float) 1.298029
#define DPSK4_BUCK_FLOAT_VCOMP_A2                        (float) -0.287124
#define DPSK4_BUCK_FLOAT_VCOMP_A3                        (float) -0.010905
#define DPSK4_BUCK_FLOAT_VCOMP_B0                        (float) 3.51655
#define DPSK4_BUCK_FLOAT_VCOMP_B1                        (float) -3.240454
#define DPSK4_BUCK_FLOAT_VCOMP_B2                        (float) -3.51134
#define DPSK4_BUCK_FLOAT_VCOMP_B3                        (float) 3.245665


#endif   //DPSK4_BUCK_FLOAT_VCOMP_H
