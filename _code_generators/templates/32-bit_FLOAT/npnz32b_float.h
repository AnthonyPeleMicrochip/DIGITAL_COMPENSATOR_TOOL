/* *********************************************************************************
 * Generic floating point library header for z-domain compensation filters
 * *********************************************************************************
 * This file is the FLOAT equivalent of the 32-bit Q31 NPNZ32b controller object.
 * Coefficients, control values, histories, inputs and results are represented
 * using the C float type. Hardware register pointers remain typed explicitly so
 * user code can decide how values are converted when reading or writing device
 * registers.
 **********************************************************************************/
/**********************************************************************************
 * Microchip Technology Inc. and its subsidiaries.  You may use this software
 * and any derivatives exclusively with Microchip products.
 *
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER
 * EXPRESS, IMPLIED, STATUTORY, OR OTHERWISE, APPLY TO THIS SOFTWARE, INCLUDING
 * ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR
 * A PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION.
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
 * BEEN ADVISED OF THE POSSIBILITY OF THE DAMAGES ARE FORESEEABLE.  TO THE
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE
 * TERMS.
 ***********************************************************************************/

#ifndef __SPECIAL_FUNCTION_LAYER_LIB_NPNZ32F_H__
#define __SPECIAL_FUNCTION_LAYER_LIB_NPNZ32F_H__

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>


/***************************************************************************************************
 * @ingroup special-function-layer-npnz32f-object-members
 * @enum    NPNZ_STATUS_FLAGS_e
 * @brief   Common controller status and control flag bits
 *
 * @details
 *  These definitions provide word-level values for the controller status and
 *  control bits. They are equivalent to the flags used by the fixed-point
 *  NPNZ32b controller object.
 ***************************************************************************************************/

enum NPNZ_STATUS_FLAGS_e {
    NPNZ_STATUS_CLEAR               = 0b00000000000000000000000000000000, ///< No status or control flags set
    NPNZ_STATUS_SATURATION_MSK      = 0b00000000000000000000000000000011, ///< Saturation status mask
    NPNZ_STATUS_LSAT_ACTIVE         = 0b00000000000000000000000000000001, ///< Lower saturation event active
    NPNZ_STATUS_LSAT_CLEAR          = 0b00000000000000000000000000000000, ///< Lower saturation event inactive
    NPNZ_STATUS_USAT_ACTIVE         = 0b00000000000000000000000000000010, ///< Upper saturation event active
    NPNZ_STATUS_USAT_CLEAR          = 0b00000000000000000000000000000000, ///< Upper saturation event inactive
    NPNZ_STATUS_INV_INPUT_OFF       = 0b00000000000000000000000000000000, ///< Error input is not inverted
    NPNZ_STATUS_INV_INPUT_ON        = 0b00000000000000000000000100000000, ///< Error input is inverted
    NPNZ_STATUS_TARGET_SINGLE       = 0b00000000000000000000000000000000, ///< Primary target selected
    NPNZ_STATUS_TARGET_MIRROR       = 0b00000000000000000000001000000000, ///< Primary and alternate targets are written
    NPNZ_STATUS_TARGET_DEFAULT      = 0b00000000000000000000000000000000, ///< Primary target selected
    NPNZ_STATUS_TARGET_SWAPED       = 0b00000000000000000000010000000000, ///< Alternate target selected
    NPNZ_STATUS_REFERENCE_DEFAULT   = 0b00000000000000000000000000000000, ///< Primary reference selected
    NPNZ_STATUS_REFERENCE_SWAPED    = 0b00000000000000000000100000000000, ///< Alternate reference selected
    NPNZ_STATUS_SOURCE_DEFAULT      = 0b00000000000000000000000000000000, ///< Primary source selected
    NPNZ_STATUS_SOURCE_SWAPED       = 0b00000000000000000001000000000000, ///< Alternate source selected
    NPNZ_STATUS_AGC_DISABLE         = 0b00000000000000000000000000000000, ///< Adaptive gain control disabled
    NPNZ_STATUS_AGC_ENABLED         = 0b00000000000000000100000000000000, ///< Adaptive gain control enabled
    NPNZ_STATUS_DISABLED            = 0b00000000000000000000000000000000, ///< Control loop disabled
    NPNZ_STATUS_ENABLED             = 0b00000000000000001000000000000000  ///< Control loop enabled
};
typedef enum NPNZ_STATUS_FLAGS_e NPNZ_STATUS_FLAGS_t; ///< NPNZ floating point controller status flags data type

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32f-object-members
 * @struct  NPNZ_STATUS_s
 * @brief   Floating point NPNZ32F controller status and control word
 * @extends NPNZ32F_s
 *
 * @details
 *  The status word provides bit-wise access to controller status and control flags.
 *  The lower bits indicate saturation events while the upper control bits select
 *  source, reference and target signals, invert the input, enable adaptive gain
 *  control and enable or disable the control loop.
 ***************************************************************************************************/

struct NPNZ_STATUS_s {
    volatile bool LowerSaturationEvent : 1;          ///< Bit 0: control loop is clamped at minimum output level
    volatile bool UpperSaturationEvent : 1;         ///< Bit 1: control loop is clamped at maximum output level
    volatile unsigned : 1;                          ///< Bit 2: reserved
    volatile unsigned : 1;                          ///< Bit 3: reserved
    volatile unsigned : 1;                          ///< Bit 4: reserved
    volatile unsigned : 1;                          ///< Bit 5: reserved
    volatile unsigned : 1;                          ///< Bit 6: reserved
    volatile unsigned : 1;                          ///< Bits 2-7: reserved

    volatile bool InvertInput : 1;                   ///< Bit 8: invert the most recent control error input
    volatile bool MirrorTarget : 1;                 ///< Bit 9: write output to primary and alternate targets
    volatile bool SwapTarget : 1;                    ///< Bit 10: use alternate target as data output
    volatile bool SwapReference : 1;                ///< Bit 11: use alternate reference input
    volatile bool SwapSource : 1;                   ///< Bit 12: use alternate feedback source
    volatile unsigned : 1;                          ///< Bit 13: reserved
    volatile bool AgcEnable : 1;                    ///< Bit 14: enable adaptive gain control
    volatile bool Enable : 1;                        ///< Bit 15: enable or disable control loop execution

    volatile unsigned : 16;                         ///< Bits 16-31: reserved
};
typedef struct NPNZ_STATUS_s NPNZ_STATUS_BITS_t;     ///< Controller status bit-field data type

union NPNZ_STATUS_u {
    struct NPNZ_STATUS_s bits;                      ///< Controller status bit-field for direct bit access
    volatile uint32_t value;                         ///< Controller status full register access
};
typedef union NPNZ_STATUS_u NPNZ_STATUS_t;          ///< Controller status word data type

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32f-object-members
 * @struct  NPNZ_PORT_s
 * @brief   Floating point controller input or output port
 * @extends NPNZ_PORTS_s
 *
 * @details
 *  Each port provides a floating point signal handle, a multiplicative gain and
 *  an additive offset. The controller implementation applies the gain and offset
 *  when reading or writing the corresponding signal.
 ***************************************************************************************************/
 /* Controller Input/Output Port */
struct NPNZ_PORT_s {
    volatile float* handle;                         ///< Pointer to floating point input or output signal
    volatile float Gain;                            ///< Multiplicative port scaling factor
    volatile float Offset;                          ///< Additive port offset
};
typedef struct NPNZ_PORT_s NPNZ_PORT_t;             ///< Floating point controller port data type

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32f-object-members
 * @struct  NPNZ_PORTS_s
 * @brief   Floating point controller input and output ports
 * @extends NPNZ32F_s
 *
 * @details
 *  This object groups the primary and alternate feedback, reference and target
 *  ports used by the floating point NPNZ controller.
 ***************************************************************************************************/

struct NPNZ_PORTS_s {
    volatile NPNZ_PORT_t Source;                    ///< Primary feedback input port
    volatile NPNZ_PORT_t AltSource;                 ///< Alternate feedback input port
    volatile NPNZ_PORT_t Target;                    ///< Primary control output port
    volatile NPNZ_PORT_t AltTarget;                 ///< Alternate control output port
    volatile NPNZ_PORT_t ControlReference;          ///< Primary control reference port
    volatile NPNZ_PORT_t AltControlReference;       ///< Alternate control reference port
};
typedef struct NPNZ_PORTS_s NPNZ_PORTS_t;           ///< Floating point controller port list data type

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32f-object-members
 * @struct  NPNZ_FILTER_PARAMS_s
 * @brief   Floating point filter coefficient, history and scaling parameters
 * @extends NPNZ32F_s
 *
 * @details
 *  This object holds pointers to floating point coefficient and history arrays,
 *  the array sizes and the floating point pre- and post-scaling factors used by
 *  the compensation filter implementation.
 ***************************************************************************************************/

struct NPNZ_FILTER_PARAMS_s {
    volatile float* ptrACoefficients;               ///< Pointer to A coefficient array
    volatile float* ptrBCoefficients;               ///< Pointer to B coefficient array
    volatile float* ptrControlHistory;              ///< Pointer to control output history array
    volatile float* ptrErrorHistory;                ///< Pointer to control error history array

    volatile uint32_t ACoefficientsArraySize;       ///< Number of A coefficients
    volatile uint32_t BCoefficientsArraySize;       ///< Number of B coefficients
    volatile uint32_t ControlHistoryArraySize;      ///< Number of control history samples
    volatile uint32_t ErrorHistoryArraySize;       ///< Number of error history samples

    volatile float PreScaler;                       ///< Input scaling factor
    volatile float PostScaler;                      ///< Final output scaling factor
    volatile float PTermFactor;                     ///< P-term factor used for plant measurements
};
typedef struct NPNZ_FILTER_PARAMS_s NPNZ_FILTER_PARAMS_t; ///< Floating point filter parameter data type

struct NPNZ32F_s;

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32f-object-members
 * @struct  NPNZ_GAIN_CONTROL_s
 * @brief   Floating point adaptive gain control parameters
 * @extends NPNZ32F_s
 *
 * @details
 *  This object holds the floating point adaptive gain factor, nominal operating
 *  point and observer function used to modulate the controller loop gain.
 ***************************************************************************************************/

struct NPNZ_GAIN_CONTROL_s {
    volatile float AgcFactor;                       ///< Adaptive gain multiplication factor
    volatile float AgcMedian;                      ///< Nominal adaptive gain operating point
    volatile void* ptrAgcObserverFunction; ///< Observer function updating the AGC factor
};
typedef struct NPNZ_GAIN_CONTROL_s NPNZ_GAIN_CONTROL_t; ///< Floating point adaptive gain control data type

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32f-object-members
 * @struct  NPNZ_LIMITS_s
 * @brief   Floating point output clamping thresholds
 * @extends NPNZ32F_s
 *
 * @details
 *  This object holds floating point minimum and maximum output values for the
 *  primary and alternate controller targets. Target offsets may be used by
 *  advanced output scaling implementations.
 ***************************************************************************************************/

struct NPNZ_LIMITS_s {
    volatile float MinOutput;                       ///< Minimum primary output value
    volatile float MaxOutput;                       ///< Maximum primary output value
    volatile float AltMinOutput;                    ///< Minimum alternate output value
    volatile float AltMaxOutput;                    ///< Maximum alternate output value
    volatile float MinTargetOffset;                 ///< Minimum primary target offset
    volatile float MaxTargetOffset;                ///< Maximum primary target offset
    volatile float AltMinTargetOffset;              ///< Minimum alternate target offset
    volatile float AltMaxTargetOffset;              ///< Maximum alternate target offset
};
typedef struct NPNZ_LIMITS_s NPNZ_LIMITS_t;         ///< Floating point output limit data type

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32f-object-members
 * @struct  NPNZ_ADC_TRGCTRL_s
 * @brief   ADC trigger placement parameters
 * @extends NPNZ32F_s
 *
 * @details
 *  This object holds pointers and offsets used to update primary and secondary
 *  ADC trigger registers from the most recent controller output.
 ***************************************************************************************************/

struct NPNZ_ADC_TRGCTRL_s {
    volatile uint32_t* ptrAdcTriggerARegister;      ///< Pointer to primary ADC trigger register
    volatile uint32_t AdcTriggerAOffset;            ///< Primary ADC trigger offset
    volatile uint32_t* ptrAdcTriggerBRegister;      ///< Pointer to secondary ADC trigger register
    volatile uint32_t AdcTriggerBOffset;            ///< Secondary ADC trigger offset
};
typedef struct NPNZ_ADC_TRGCTRL_s NPNZ_ADC_TRGCTRL_t; ///< ADC trigger control data type

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32f-object-members
 * @struct  NPNZ_DATA_PROVIDERS_s
 * @brief   Optional floating point data provider buffers
 * @extends NPNZ32F_s
 *
 * @details
 *  These pointers allow the controller to publish the latest input, compensated
 *  input, control error and output values to user-defined floating point buffers.
 ***************************************************************************************************/

struct NPNZ_DATA_PROVIDERS_s {
    volatile float* ptrDProvControlInput;           ///< Latest raw control input
    volatile float* ptrDProvControlInputCompensated; ///< Latest compensated control input
    volatile float* ptrDProvControlError;          ///< Latest control error
    volatile float* ptrDProvControlOutput;          ///< Latest control output
};
typedef struct NPNZ_DATA_PROVIDERS_s NPNZ_DATA_PROVIDERS_t; ///< Floating point data provider data type

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32f-object-members
 * @struct  NPNZ_EXTENSION_HOOKS_s
 * @brief   Optional user extension hooks
 * @extends NPNZ32F_s
 *
 * @details
 *  These function pointers allow user code to extend the controller execution
 *  sequence at well-defined control-loop stages. Each hook receives a generic
 *  parameter pointer supplied by user code.
 ***************************************************************************************************/

struct NPNZ_EXTENSION_HOOKS_s {
    volatile void* ptrExtHookStartFunction; ///< Hook called at control-loop start
    volatile void* ExtHookStartFunctionParam;       ///< Start hook parameter

    volatile void* ptrExtHookSourceFunction; ///< Hook called after source read
    volatile void* ExtHookSourceFunctionParam;      ///< Source hook parameter

    volatile void* ptrExtHookPreAntiWindupFunction; ///< Hook called before anti-windup
    volatile void* ExtHookPreAntiWindupFunctionParam; ///< Pre-anti-windup hook parameter

    volatile void* ptrExtHookPreTargetWriteFunction; ///< Hook called before target write
    volatile void* ExtHookPreTargetWriteFunctionParam; ///< Pre-target-write hook parameter

    volatile void* ptrExtHookPreAdcUpdateFunction; ///< Hook called before ADC update
    volatile void* ExtHookPreAdcUpdateFunctionParam; ///< Pre-ADC-update hook parameter

    volatile void* ptrExtHookPostWritebackFunction; ///< Hook called after target write
    volatile void* ExtHookPostWritebackFunctionParam; ///< Post-writeback hook parameter

    volatile void* ptrExtHookEndOfLoopFunction; ///< Hook called at enabled-loop end
    volatile void* ExtHookEndOfLoopFunctionParam;   ///< End-of-loop hook parameter

    volatile void* ptrExtHookExitFunction; ///< Hook called on every loop exit
    volatile void* ExtHookExitFunctionParam;        ///< Exit hook parameter
};
typedef struct NPNZ_EXTENSION_HOOKS_s NPNZ_EXTENSION_HOOKS_t; ///< Floating point extension hook data type

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32f-object-members
 * @struct  NPNZ_USER_DATA_BUFFER_s
 * @brief   User data space for advanced floating point control functions
 * @extends NPNZ32F_s
 *
 * @details
 *  This buffer reserves sixteen floating point parameters for user-defined
 *  advanced control algorithms.
 ***************************************************************************************************/
struct NPNZ_USER_DATA_BUFFER_s
{
    volatile float usrParam0;                       ///< User-defined floating point parameter 1
    volatile float usrParam1;                       ///< User-defined floating point parameter 2
    volatile float usrParam2;                       ///< User-defined floating point parameter 3
    volatile float usrParam3;                       ///< User-defined floating point parameter 4
    volatile float usrParam4;                       ///< User-defined floating point parameter 5
    volatile float usrParam5;                       ///< User-defined floating point parameter 6
    volatile float usrParam6;                       ///< User-defined floating point parameter 7
    volatile float usrParam7;                       ///< User-defined floating point parameter 8
    volatile float usrParam8;                       ///< User-defined floating point parameter 9
    volatile float usrParam9;                       ///< User-defined floating point parameter 10
    volatile float usrParam10;                      ///< User-defined floating point parameter 11
    volatile float usrParam11;                      ///< User-defined floating point parameter 12
    volatile float usrParam12;                      ///< User-defined floating point parameter 13
    volatile float usrParam13;                      ///< User-defined floating point parameter 14
    volatile float usrParam14;                      ///< User-defined floating point parameter 15
    volatile float usrParam15;                      ///< User-defined floating point parameter 16
};
typedef struct NPNZ_USER_DATA_BUFFER_s NPNZ_USER_DATA_BUFFER_t; ///< Floating point user data buffer data type

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32f-data-objects
 * @struct  NPNZ32F_s
 * @brief   Global floating point NPNZ controller data object
 *
 * @details
 *  This data object holds all configuration, status, control and monitoring values
 *  of a z-domain nPnZ compensator. It follows the organization of the fixed-point
 *  NPNZ32b_t object while representing coefficients, histories, inputs and results
 *  as floating point values.
 ***************************************************************************************************/

struct NPNZ32F_s
{
    volatile NPNZ_STATUS_t Status;                  ///< Control loop status and control flags
    volatile NPNZ_PORTS_t Ports;                    ///< Controller input and output ports
    volatile NPNZ_FILTER_PARAMS_t Filter;           ///< Filter coefficients, histories and scaling factors
    volatile NPNZ_GAIN_CONTROL_t GainControl;       ///< Adaptive gain control parameters
    volatile NPNZ_LIMITS_t Limits;                   ///< Output clamping thresholds
    volatile NPNZ_ADC_TRGCTRL_t AdcTriggerControl;  ///< ADC trigger placement options
    volatile NPNZ_DATA_PROVIDERS_t DataProviders;   ///< Optional floating point data providers
    volatile NPNZ_EXTENSION_HOOKS_t ExtensionHooks; ///< Optional user extension hooks
    volatile NPNZ_USER_DATA_BUFFER_t Advanced;      ///< User-defined floating point parameters
};
typedef struct NPNZ32F_s NPNZ32F_t;                 ///< Global floating point NPNZ controller data type

#endif                                              // end of __SPECIAL_FUNCTION_LAYER_LIB_NPNZ32F_H__
