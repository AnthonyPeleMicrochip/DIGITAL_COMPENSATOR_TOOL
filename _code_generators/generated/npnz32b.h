 /* *********************************************************************************
 * Generic library header for z-domain compensation filter Assembler functions
 * ********************************************************************************/
/**********************************************************************************
 * Microchip Technology Inc. and its subsidiaries.  You may use this software 
 * and any derivatives exclusively with Microchip products. 
 * 
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER 
 * EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED 
 * WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A 
 * PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION 
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION. 
 * 
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS 
 * BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE 
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS 
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF 
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE. 
 * 
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE 
 * TERMS.
 ***********************************************************************************/

// This is a guard condition so that contents of this file are not included
// more than once.
#ifndef __SPECIAL_FUNCTION_LAYER_LIB_NPNZ32B_H__
#define __SPECIAL_FUNCTION_LAYER_LIB_NPNZ32B_H__

#include <dsp.h>                                    // include DSP data types (e.g. fractional)
#include <stdint.h>                                 // include standard integer number data types
#include <stddef.h>                                 // include standard definition data types
#include <stdbool.h>                                // include standard boolean data types (true/false)

/***************************************************************************************************
 * @enum    NPNZ_STATUS_FLAGS_e
 * @brief   Common Controller Status and Control Flag Bits
 * @details
 *  The 32-bit wide NPNZ_STATUS_s data object holds status and control bits for
 *  monitoring and control of the NPNZ32b_t controller during runtime. The lower 8 bit
 *  of the status word are used for status indication while the upper 8 bit are used
 *  by control bits.
 *  For enhanced programming convenience, definitions of status and control flags are
 *  provided in single bit and full word format. All available flags are consolidated
 *  in the npnzFlagList object.
 ***************************************************************************************************/
enum NPNZ_STATUS_FLAGS_e {
    NPNZ_STATUS_CLEAR               = 0b00000000000000000000000000000000,
    NPNZ_STATUS_SATURATION_MSK      = 0b00000000000000000000000000000011,
    NPNZ_STATUS_LSAT_ACTIVE         = 0b00000000000000000000000000000001,
    NPNZ_STATUS_LSAT_CLEAR          = 0b00000000000000000000000000000000,
    NPNZ_STATUS_USAT_ACTIVE         = 0b00000000000000000000000000000010,
    NPNZ_STATUS_USAT_CLEAR          = 0b00000000000000000000000000000000,
    NPNZ_STATUS_INV_INPUT_OFF       = 0b00000000000000000000000000000000,
    NPNZ_STATUS_INV_INPUT_ON        = 0b00000000000000000000000100000000,
    NPNZ_STATUS_TARGET_SINGLE       = 0b00000000000000000000000000000000,
    NPNZ_STATUS_TARGET_MIRROR       = 0b00000000000000000000001000000000,
    NPNZ_STATUS_TARGET_DEFAULT      = 0b00000000000000000000000000000000,
    NPNZ_STATUS_TARGET_SWAPED       = 0b00000000000000000000010000000000,
    NPNZ_STATUS_REFERENCE_DEFAULT   = 0b00000000000000000000000000000000,
    NPNZ_STATUS_REFERENCE_SWAPED    = 0b00000000000000000000100000000000,
    NPNZ_STATUS_SOURCE_DEFAULT      = 0b00000000000000000000000000000000,
    NPNZ_STATUS_SOURCE_SWAPED       = 0b00000000000000000001000000000000,
    NPNZ_STATUS_AGC_DISABLE         = 0b00000000000000000000000000000000,
    NPNZ_STATUS_AGC_ENABLED         = 0b00000000000000000100000000000000,
    NPNZ_STATUS_DISABLED            = 0b00000000000000000000000000000000,
    NPNZ_STATUS_ENABLED             = 0b00000000000000001000000000000000
};                                                  ///< NPNZ controller status flags
typedef enum NPNZ_STATUS_FLAGS_e NPNZ_STATUS_FLAGS_t; ///< NPNZ controller status flags data type

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32-object-members
 * @struct  NPNZ_STATUS_s
 * @brief   NPNZ32b controller object status and control word
 * @extends NPNZ32b_s
 *
 * @details
 *  The NPNZ32b_t status word is providing status flag bits for monitoring and controlling the
 *  NPNZ32b control library code execution from outside the library module.
 *
 *  1) Status Byte
 *  The low byte of the NPNZ32b_t status word is used for READ ONLY status flags, set and cleared
 *  automatically by the control loop library routine.
 *
 *  2) Control Byte
 *  The high byte of the status word is used for control flags, through which users can control
 *  the control loop execution. This includes enabling/disabling the control loop execution,
 *  switch between different input and output sources, invert input values or enable/disable
 *  advanced functions.
 *
 ***************************************************************************************************/
/* Controller status data structure */
struct NPNZ_STATUS_s {

    volatile bool LowerSaturationEvent : 1;         ///< Bit 0: control loop is clamped at minimum output level
    volatile bool UpperSaturationEvent : 1;         ///< Bit 1: control loop is clamped at maximum output level
    volatile unsigned : 1;                          ///< Bit 2: reserved
    volatile unsigned : 1;                          ///< Bit 3: reserved
    volatile unsigned : 1;                          ///< Bit 4: reserved
    volatile unsigned : 1;                          ///< Bit 5: reserved
    volatile unsigned : 1;                          ///< Bit 6: reserved
    volatile unsigned : 1;                          ///< Bit 7: reserved

    volatile bool InvertInput: 1;                   ///< Bit 8: when set, most recent error input value to controller is inverted
    volatile bool MirrorTarget : 1;                 ///< Bit 9: when set, control output is written to Target and AtlTarget simultaneously
    volatile bool SwapTarget: 1;                    ///< Bit 10: when set, AltTarget is used as data output of controller
    volatile bool SwapReference: 1;                 ///< Bit 11: when set, AltControlReference is used as control reference input of controller
    volatile bool SwapSource: 1;                    ///< Bit 12: when set, AltSource is used as data input to controller
    volatile unsigned : 1;                          ///< Bit 13: reserved
    volatile bool AgcEnable: 1;                     ///< Bit 14: when set, Adaptive Gain Control Modulation is enabled
    volatile bool Enable : 1;                       ///< Bit 15: enables/disables control loop execution

    volatile unsigned : 16;                         ///< Bit 16-31: (reserved)
} __attribute__((packed));                          ///< Controller status word data structure allowing bit-wise access to status and control bits
typedef struct NPNZ_STATUS_s NPNZ_STATUS_BITS_t;     ///< Controller status bit-field data type

union NPNZ_STATUS_u {
    struct NPNZ_STATUS_s bits;                      ///< Controller status bit-field for direct bit access
    volatile uint32_t value;                        ///< Controller status full register access
} __attribute__((packed));                                                  ///< Controller status word data structure allowing selective bit-wise or word access to status and control bits
typedef union NPNZ_STATUS_u NPNZ_STATUS_t;          ///< Data type of controller status word data structure allowing bit-wise access to status and control bits

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32-object-members
 * @struct  NPNZ_PORT_s
 * @brief   Data Input/Output Port declaration of memory addresses, signal offsets and normalization settings
 * @extends NPNZ_PORTS_s
 *
 * @details
 *  The NPNZ_PORT_s data object defines the basic parameters required to read data from or write
 *  data to user-defined memory addresses as well as offers data fields for additional settings
 *  such as normalization scaling factors or signal offsets, which can be used to compensate analog
 *  offsets and normalize raw ADC data to other ADC input values and their respective physical
 *  struct NPNZ_PORT_s declares its individual source/target memory address, normalization
 *  quantity.
 *
 ***************************************************************************************************/
/* Controller Input/Output Port */
struct NPNZ_PORT_s {
    volatile uint32_t* handle;                      ///< Pointer to register or variable where the value is read from (e.g. ADCBUFx) or written to (e.g. PGxDC)
    volatile int32_t   NormScaler;                  ///< Bit-shift scaler of the Q31 normalization factor
    volatile fractional NormFactor;                 ///< Q31 normalization factor
    volatile int32_t   Offset;                      ///< Value/signal offset of this port
} __attribute__((packed));                          ///< Data structure defining parameters of a controller input or output port
typedef struct NPNZ_PORT_s NPNZ_PORT_t;             ///< Data structure data type defining parameters of a controller input or output port

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32-object-members
 * @struct  NPNZ_PORTS_s
 * @brief   Filter Coefficient Arrays, Number Format Handling and Input/Output History Parameters
 * @extends NPNZ32b_s
 *
 *  @details
 *  The NPNZ_PORTS_t data object holds a list of nested NPNZ_PORT_t data objects, each
 *  defining an individual controller input or output port. The NPNZ32b_t data objects defines
 *  up to two input and two output ports of type struct NPNZ_PORT_s and one additional
 *  pointer to an external, user-defined 32-bit reference source variable. Each port of type
 *  struct NPNZ_PORT_s declares its individual source/target memory address, normalization
 *  scaler and offset:
 *
 *   - Primary Source:   common feedback input object
 *   - Alternate Source: additional, alternate feedback input object (optional)
 *   - Primary Target:   common control output target object
 *   - Alternate Target: additional, alternate control output target object (optional)
 *   - Control Reference: pointer to external 32-bit reference source variable
 *
 ***************************************************************************************************/
/* List of Controller Input/Output Ports */
struct NPNZ_PORTS_s {
    volatile NPNZ_PORT_t Source;                    ///< Primary data input port declaration
    volatile NPNZ_PORT_t AltSource;                 ///< Secondary data input port declaration
    volatile NPNZ_PORT_t Target;                    ///< Primary data output port declaration
    volatile NPNZ_PORT_t AltTarget;                 ///< Secondary data output port declaration
    volatile NPNZ_PORT_t ControlReference;          ///< Pointer to global variable of input register holding the controller reference value (e.g. uint32_t my_ref)
    volatile NPNZ_PORT_t AltControlReference;       ///< Pointer to global variable or data register holding the controller reference value (e.g. uint32_t my_alt_ref)
} __attribute__((packed));                          ///< Data structure merging all defined controller input and output ports
typedef struct NPNZ_PORTS_s NPNZ_PORTS_t;           ///< Data structure merging all defined controller input and output ports

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32-object-members
 * @struct  NPNZ_FILTER_PARAMS_s
 * @brief   Filter Coefficient Arrays, Number Format Handling and Input/Output History Parameters
 * @extends NPNZ32b_s
 *
 * @details
 *  The NPNZ_FILTER_PARAMS_t data object holds all configuration parameters of the compensation
 *  filter. These parameters include pointers to external arrays of filter coefficients, error
 *  and control history as well as number format normalization parameters like pre- and post-
 *  scalers.
 *
 ***************************************************************************************************/
struct NPNZ_FILTER_PARAMS_s {
    // Pointers to Coefficient and History Arrays
    volatile int32_t* ptrACoefficients;             ///< Pointer to A coefficients located in X-space
    volatile int32_t* ptrBCoefficients;             ///< Pointer to B coefficients located in X-space
    volatile fractional* ptrControlHistory;         ///< Pointer to n delay-line samples located in Y-space with first sample being the most recent
    volatile fractional* ptrErrorHistory;           ///< Pointer to n+1 delay-line samples located in Y-space with first sample being the most recent

    // Array size and location information
    volatile uint32_t ACoefficientsArraySize;       ///< Size of the A coefficients array in X-space
    volatile uint32_t BCoefficientsArraySize;       ///< Size of the B coefficients array in X-space
    volatile uint32_t ControlHistoryArraySize;      ///< Size of the control history array in Y-space
    volatile uint32_t ErrorHistoryArraySize;        ///< Size of the error history array in Y-space
    volatile int32_t  EdsDataPage;                  ///< Extended Data Space page index in which data arrays are located (used by devices with EDS only)

    // Feedback scaling Input/Output Normalization
    volatile int32_t normPreShift;                  ///< Normalization of ADC-resolution to Q31 (R/W)
    volatile int32_t normPostShiftA;                ///< Normalization of A-term control output to Q31 (R/W)
    volatile int32_t normPostShiftB;                ///< Normalization of B-term control output to Q31 (R/W)
    volatile int32_t normPostScaler;                ///< Control output normalization factor (Q31) (R/W)

    // P-Term Coefficients (for plant measurements only)
    volatile int32_t PTermScaler;                   ///< Q31 P-Term Coefficient Bit-Shift Scaler (R/W)
    volatile int32_t PTermFactor;                   ///< Q31 P-Term Coefficient Factor (R/W)
} __attribute__((packed));                          ///< Data structure for filter parameters such as pointer to history and coefficient arrays and number scaling factors
typedef struct NPNZ_FILTER_PARAMS_s NPNZ_FILTER_PARAMS_t; ///< Data structure for filter parameters such as pointer to history and coefficient arrays and number scaling factors

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32-object-members
 * @struct  NPNZ_LIMITS_s
 * @brief   System Anti-Windup (Output Clamping) Thresholds
 * @extends NPNZ32b_s
 *
 * @details
 *  The NPNZ_LIMITS_t data object holds all parameters required to automatically clamp the
 *  most recent control output to user-defined thresholds. This data type allows the
 *  definition of individual minimum and maximum output values for the NPNZ controller primary
 *  and alternate output port.
 *
 *  This feature is optional and needs to be enabled, configured and managed manually in
 *  user code.
 *
 ***************************************************************************************************/
struct NPNZ_LIMITS_s {
    volatile int32_t MinOutput;                     ///< Minimum output value used for clamping (R/W)
    volatile int32_t MaxOutput;                     ///< Maximum output value used for clamping (R/W)
    volatile int32_t AltMinOutput;                  ///< Alternate minimum output value used for clamping (R/W)
    volatile int32_t AltMaxOutput;                  ///< Alternate maximum output value used for clamping (R/W)
    volatile int32_t MinTargetOffset;               ///< Minimum control output offset value used for clamping (R/W)
    volatile int32_t MaxTargetOffset;               ///< Maximum control output offset value used for clamping (R/W)
    volatile int32_t AltMinTargetOffset;            ///< Alternate minimum control output offset value used for clamping (R/W)
    volatile int32_t AltMaxTargetOffset;            ///< Alternate maximum control output offset value used for clamping (R/W)
} __attribute__((packed));                          ///< Data strucure holding control output clamping threshold values
typedef struct NPNZ_LIMITS_s NPNZ_LIMITS_t;         ///< Data strucure holding control output clamping threshold values

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32-object-members
 * @struct  NPNZ_ADC_TRGCTRL_s
 * @brief   Automated ADC Trigger handling
 * @extends NPNZ32b_s
 *
 * @details
 *  The NPNZ_ADC_TRGCTRL_t data object holds all parameters required to automatically position
 *  ADC triggers based on the most recent control output. This feature is used in voltage or
 *  average current mode control to automatically track average values in triangular feedback
 *  signal waveforms.
 *
 *  This feature is optional and needs to be enabled, configured and managed manually in
 *  user code.
 *
 ***************************************************************************************************/
struct NPNZ_ADC_TRGCTRL_s{
    volatile uint32_t* ptrAdcTriggerARegister;      ///< Pointer to ADC trigger #1 register (e.g. TRIG1)
    volatile uint32_t  AdcTriggerAOffset;           ///< ADC trigger #1 offset to compensate propagation delays
    volatile uint32_t* ptrAdcTriggerBRegister;      ///< Pointer to ADC trigger #2 register (e.g. TRIG2)
    volatile uint32_t  AdcTriggerBOffset;           ///< ADC trigger #2 offset to compensate propagation delays
} __attribute__((packed));                          ///< Automatic ADC trigger placement parameters for primary ADC trigger A and secondary trigger B
typedef struct NPNZ_ADC_TRGCTRL_s NPNZ_ADC_TRGCTRL_t; ///< Automatic ADC trigger placement parameters for primary ADC trigger A and secondary trigger B

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32-object-members
 * @struct  NPNZ_DATA_PROVIDERS_s
 * @brief   Data Provider Target Memory Addresses
 * @extends NPNZ32b_s
 *
 * @details
 *  The NPNZ_DATA_PROVIDERS_t data object holds pointers to external, user-defined, global
 *  variables allowing the NPNZ controller to push internal data to external, user-defined,
 *  global variables during the execution of the NPNZ controller, resulting in an automated
 *  updated of user-code variable values during runtime.
 *
 *  This feature is optional and needs to be enabled, configured and managed manually in
 *  user code.
 *
 ***************************************************************************************************/
struct NPNZ_DATA_PROVIDERS_s {
    volatile int32_t* ptrDProvControlInput;         ///< Pointer to external data buffer of most recent, raw control input
    volatile int32_t* ptrDProvControlInputCompensated; ///< Pointer to external data buffer of most recent, compensated control input
    volatile int32_t* ptrDProvControlError;         ///< Pointer to external data buffer of most recent control error
    volatile int32_t* ptrDProvControlOutput;        ///< Pointer to external data buffer of most recent control output
} __attribute__((packed));                          ///< Automated data provider pointers used to push most recent data points to user-defined variables
typedef struct NPNZ_DATA_PROVIDERS_s NPNZ_DATA_PROVIDERS_t; ///< Automated data provider pointers used to push most recent data points to user-defined variables

/**************************************************************************************************
 * @ingroup special-function-layer-npnz32-object-members
 * @struct  NPNZ_EXTENSION_HOOKS_s
 * @brief   User Extension Function Call Parameters
 * @extends NPNZ32b_s
 *
 * @details
 *  The NPNZ_EXTENSION_HOOKS_s data object holds all parameters required to call user-defined extension
 *  functions supporting advanced use cases, which are not covered by the standard functions provided.
 *  When enabled, the NPNZ controller can automatically call user-defined functions at specific points
 *  within the control loop execution flow. Each function pointer is supporting function calls with one
 *  additional, 32-bit wide function parameter for each extension call. These parameters can either be
 *  variables or pointers to variables including start addresses of user defined data structures.
 *
 *  Each extension function call is optional and needs to be enabled, configured and managed manually
 *  in user code.
 *
 ***************************************************************************************************/
struct NPNZ_EXTENSION_HOOKS_s {
    volatile uint32_t ptrExtHookStartFunction;      ///< Pointer to Function which will be called at the beginning of the control loop. This function pointer is stored in the data field as common unsigned integer value and needs to be casted as such. Example: my_loop.ExtensionHooks.ptrExtHookStartFunction = (uint32_t)(&my_StartHookFunction).
    volatile uint32_t ExtHookStartFunctionParam;    ///< Parameter of function called (can be a variable or pointer to a data structure). This parameter is optional and needs to be supported by the Assembler routine to be pushed to the user function. Parameter support can be enabled/disabled for each hook function by selecting the respective option in PS-DCLD.

    volatile uint32_t ptrExtHookSourceFunction;     ///< Pointer to Function which will be called after the source has been read and compensated. This function pointer is stored in the data field as common unsigned integer value and needs to be casted as such. Example: my_loop.ExtensionHooks.ptrExtHookSourceFunction = (uint32_t)(&my_SourceHookFunction).
    volatile uint32_t ExtHookSourceFunctionParam;   ///< Parameter of function called (can be a variable or a pointer to a data structure). This parameter is optional and needs to be supported by the Assembler routine to be pushed to the user function. Parameter support can be enabled/disabled for each hook function by selecting the respective option in PS-DCLD.

    volatile uint32_t ptrExtHookPreAntiWindupFunction; ///< Pointer to Function which will be called after the compensation filter computation is complete and before anti-windup clamping is applied. This function pointer is stored in the data field as common unsigned integer value and needs to be casted as such. Example: my_loop.ExtensionHooks.ptrExtHookPreAntiWindupFunction = (uint32_t)(&my_PreAntiWindupHookFunction).
    volatile uint32_t ExtHookPreAntiWindupFunctionParam; ///< Parameter of function called (can be a variable or a pointer to a data structure). This parameter is optional and needs to be supported by the Assembler routine to be pushed to the user function. Parameter support can be enabled/disabled for each hook function by selecting the respective option in PS-DCLD.

    volatile uint32_t ptrExtHookPreTargetWriteFunction; ///< Pointer to Function which will be called before the most recent control output is written to target. This function pointer is stored in the data field as common unsigned integer value and needs to be casted as such. Example: my_loop.ExtensionHooks.ptrExtHookPreTargetWriteFunction = (uint32_t)(&my_PreTargetWriteHookFunction).
    volatile uint32_t ExtHookPreTargetWriteFunctionParam; ///< Parameter of function called (can be a variable or a pointer to a data structure). This parameter is optional and needs to be supported by the Assembler routine to be pushed to the user function. Parameter support can be enabled/disabled for each hook function by selecting the respective option in PS-DCLD.

    volatile uint32_t ptrExtHookPreAdcUpdateFunction; ///< Pointer to Function which will be called after the most recent control output has been written to target but berfore ADC trigger registers are updated. This function pointer is stored in the data field as common unsigned integer value and needs to be casted as such. Example: my_loop.ExtensionHooks.ptrExtHookPreAdcUpdateFunction = (uint32_t)(&my_PreAdcUpdateHookFunction).
    volatile uint32_t ExtHookPreAdcUpdateFunctionParam; ///< Parameter of function called (can be a variable or a pointer to a data structure). This parameter is optional and needs to be supported by the Assembler routine to be pushed to the user function. Parameter support can be enabled/disabled for each hook function by selecting the respective option in PS-DCLD.

    volatile uint32_t ptrExtHookPostWritebackFunction; ///< Pointer to Function which will be called after the most recent control output is written to target and after ADC trigger registers have been updated. This function pointer is stored in the data field as common unsigned integer value and needs to be casted as such. Example: my_loop.ExtensionHooks.ptrExtHookPostWritebackFunction = (uint32_t)(&my_PostWritebackHookFunction).
    volatile uint32_t ExtHookPostWritebackFunctionParam; ///< Parameter of function called (can be a variable or a pointer to a data structure). This parameter is optional and needs to be supported by the Assembler routine to be pushed to the user function. Parameter support can be enabled/disabled for each hook function by selecting the respective option in PS-DCLD.

    volatile uint32_t ptrExtHookEndOfLoopFunction;  ///< Pointer to Function which is called at the end of the control loop but will be bypassed when the control loop is disabled. This function pointer is stored in the data field as common unsigned integer value and needs to be casted as such. Example: my_loop.ExtensionHooks.ptrExtHookEndOfLoopFunction = (uint32_t)(&my_EndOfLoopHookFunction).
    volatile uint32_t ExtHookEndOfLoopFunctionParam; ///< Parameter of function called (can be a variable or a pointer to a data structure). This parameter is optional and needs to be supported by the Assembler routine to be pushed to the user function. Parameter support can be enabled/disabled for each hook function by selecting the respective option in PS-DCLD.

    volatile uint32_t ptrExtHookExitFunction;       ///< Pointer to Function which is called at the end of the control loop and will also be called when the control loop is disabled. This function pointer is stored in the data field as common unsigned integer value and needs to be casted as such. Example: my_loop.ExtensionHooks.ptrExtHookExitFunction = (uint32_t)(&my_ExitHookFunction).
    volatile uint32_t ExtHookExitFunctionParam;     ///< Parameter of function called (can be a variable or a pointer to a data structure). This parameter is optional and needs to be supported by the Assembler routine to be pushed to the user function. Parameter support can be enabled/disabled for each hook function by selecting the respective option in PS-DCLD.

} __attribute__((packed));                          ///< Set of function pointers and parameters used to tie in user-defined, external extension functions at specific points of the control loop execution
typedef struct NPNZ_EXTENSION_HOOKS_s NPNZ_EXTENSION_HOOKS_t; ///< Function pointers and parameters used to tie in user-defined, external extension functions at specific points of the control loop execution

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32-object-members
 * @struct  NPNZ_GAIN_CONTROL_s
 * @brief   Adaptive Gain Control Modulation Parameters
 * @extends NPNZ32b_s
 *
 * @details
 *  The NPNZ_GAIN_CONTROL_t data object holds all parameters required to perform real-time
 *  gain modulation of the z-domain feedback loop. The loop gain is modulated by multiplying
 *  the result of the NPNZ controller B-term with an additional scaling factor. This scaling
 *  factor is represented by a fast floating point number, consisting of a factional factor
 *  <AgcFactor> between -1 and 1 and an integer bit-shift scaler <AgcScaler>.
 *
 *  This feature is optional and needs to be enabled, configured and managed manually in
 *  user code.
 *
 ***************************************************************************************************/
struct NPNZ_GAIN_CONTROL_s{
    volatile uint32_t AgcScaler;                    ///< Bit-shift scaler of Adaptive Gain Modulation factor
    volatile fractional AgcFactor;                  ///< Q31 value of Adaptive Gain Modulation factor
    volatile fractional AgcMedian;                  ///< Q31 value of Adaptive Gain Modulation nominal operating point
    volatile uint32_t ptrAgcObserverFunction;       ///< Function Pointer to Observer function updating the AGC modulation factor. This function pointer is stored in the data field as common unsigned integer value and needs to be casted as such. Example: my_loop.GainControl.ptrAgcObserverFunction = (uint32_t)(&my_AGCFactorUpdate);
} __attribute__((packed));                          ///< Data structure holding parameters required for adaptive or manual loop gain manipulation during runtime
typedef struct NPNZ_GAIN_CONTROL_s NPNZ_GAIN_CONTROL_t; ///< Data structure data type holding parameters required for adaptive or manual loop gain manipulation during runtime

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32-object-members
 * @struct  NPNZ_USER_DATA_BUFFER_s
 * @brief   User Data Space for Advanced Control Functions
 * @extends NPNZ32b_s

 * @details
 *  The NPNZ_USER_DATA_BUFFER_t data object reserves four word of additional data space for
 *  user parameters. These parameters may be handled by user code and are not assigned to any
 *  specific, pre-defined functions.
 *
 ***************************************************************************************************/
struct NPNZ_USER_DATA_BUFFER_s {
    volatile uint32_t usrParam0;                    ///< generic 32-bit wide, user-defined parameter #1 for advanced control options
    volatile uint32_t usrParam1;                    ///< generic 32-bit wide, user-defined parameter #2 for advanced control options
    volatile uint32_t usrParam2;                    ///< generic 32-bit wide, user-defined parameter #3 for advanced control options
    volatile uint32_t usrParam3;                    ///< generic 32-bit wide, user-defined parameter #4 for advanced control options
    volatile uint32_t usrParam4;                    ///< generic 32-bit wide, user-defined parameter #5 for advanced control options
    volatile uint32_t usrParam5;                    ///< generic 32-bit wide, user-defined parameter #6 for advanced control options
    volatile uint32_t usrParam6;                    ///< generic 32-bit wide, user-defined parameter #7 for advanced control options
    volatile uint32_t usrParam7;                    ///< generic 32-bit wide, user-defined parameter #8 for advanced control options
    volatile uint32_t usrParam8;                    ///< generic 32-bit wide, user-defined parameter #9 for advanced control options
    volatile uint32_t usrParam9;                    ///< generic 32-bit wide, user-defined parameter #10 for advanced control options
    volatile uint32_t usrParam10;                   ///< generic 32-bit wide, user-defined parameter #11 for advanced control options
    volatile uint32_t usrParam11;                   ///< generic 32-bit wide, user-defined parameter #12 for advanced control options
    volatile uint32_t usrParam12;                   ///< generic 32-bit wide, user-defined parameter #13 for advanced control options
    volatile uint32_t usrParam13;                   ///< generic 32-bit wide, user-defined parameter #14 for advanced control options
    volatile uint32_t usrParam14;                   ///< generic 32-bit wide, user-defined parameter #15 for advanced control options
    volatile uint32_t usrParam15;                   ///< generic 32-bit wide, user-defined parameter #16 for advanced control options
} __attribute__((packed));                          ///< Generic data buffer for undetermined use. These data buffers may be used by advanced control algorithms or be used by proprietary user code modules
typedef struct NPNZ_USER_DATA_BUFFER_s NPNZ_USER_DATA_BUFFER_t; ///< Data type of generic data buffer for undetermined use. These data buffers may be used by advanced control algorithms or be used by proprietary user code modules

/***************************************************************************************************
 * @ingroup special-function-layer-npnz32-data-objects
 * @struct  NPNZ32b_s
 * @brief   Global NPNZ controller data object
 *
 * @details
 *  The NPNZ32b_t data object holds all configuration, status, control and monitoring values
 *  of a z-domain lead-lag compensator based controller. All data types of this data object,
 *  including floating, are scaled to a 32-bit number space, optimized for code execution on
 *  Microchip dsPIC33 family of devices. Please refer to the description of nested data
 *  structures above for more information about nested data objects.
 *
 ***************************************************************************************************/

struct NPNZ32b_s {

    volatile NPNZ_STATUS_t Status;                  ///< Control Loop Status and Control flags
    volatile NPNZ_PORTS_t Ports;                    ///< Controller input and output ports
    volatile NPNZ_FILTER_PARAMS_t Filter;           ///< Filter parameters such as pointer to history and coefficient arrays and number scaling
    volatile NPNZ_GAIN_CONTROL_t GainControl;       ///< Parameter section for advanced control options
    volatile NPNZ_LIMITS_t Limits;                  ///< Input and output clamping values
    volatile NPNZ_ADC_TRGCTRL_t AdcTriggerControl;  ///< Automatic ADC trigger placement options for ADC Trigger A and B
    volatile NPNZ_DATA_PROVIDERS_t DataProviders;   ///< Automated data sources pushing recent data points to user-defined variables
    volatile NPNZ_EXTENSION_HOOKS_t ExtensionHooks; ///< User extension function triggers using function pointers with parameters
    volatile NPNZ_USER_DATA_BUFFER_t Advanced;      ///< Parameter section for advanced user control options

} __attribute__((packed));                          ///< Generic NPNZ32b Controller Object. This data structure is the main API data object providing single-point access to all controller settings and parameters
typedef struct NPNZ32b_s NPNZ32b_t;                 ///< Generic NPNZ32b Controller Object Data Type. This data structure is the main API data object providing single-point access to all controller settings and parameters


#endif                                              // end of __SPECIAL_FUNCTION_LAYER_LIB_NPNZ32B_H__ header file section

