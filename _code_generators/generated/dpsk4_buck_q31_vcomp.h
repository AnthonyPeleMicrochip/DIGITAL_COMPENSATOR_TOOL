/* *********************************************************************************
 * Digital Control Library in Q31 format
 * *********************************************************************************
 * 3p3z controller function declarations and compensation filter coefficients
 * derived for following operating conditions:
 * *********************************************************************************
 *
 *  Controller Type:    3P3Z Compensator Library
 *  Fixed Point Format: Q31
 *  Scaling Mode:       - Error Input Pre-Normalization (bit-shift) using 3p3z_q31_comp_lib_pre_shift
 *                      - A-Term result Post-Normalization (bit-shift) using 3p3z_q31_comp_lib_post_shift_A
 *                      - B-Term result Post-Normalization (bit-shift) using 3p3z_q31_comp_lib_post_shift_B
 *                      - Output result scaler before clamping (bit-shit) using 3p3z_q31_comp_lib_post_scaler
 * *********************************************************************************
 * User:                M24683
 * Date/Time:           23/10/2026 17:56:00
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
#ifndef __SPECIAL_FUNCTION_LAYER_DPSK4_BUCK_Q31_VCOMP_H__
#define __SPECIAL_FUNCTION_LAYER_DPSK4_BUCK_Q31_VCOMP_H__

#include <dsp.h>                                    // include DSP data types (e.g. fractional)
#include <stdint.h>                                 // include standard integer number data types
#include <stdbool.h>                                // include standard boolean data types (true/false)

#include "npnz32b.h"                                // include NPNZ library header file

#ifndef CONTROL_LOOP_DPSK4_BUCK_Q31_VCOMP
#define CONTROL_LOOP_DPSK4_BUCK_Q31_VCOMP                          // Public macro to be used to verify presence on this control loop
#endif

/* *******************************************************************************
 * Data Arrays:
 * The NPNZ32b_t data structure contains pointers to coefficient, control and error
 * history arrays. The pointer target objects (variables and arrays) are defined
 * in controller source file dpsk4_buck_q31_vcomp.c
 *
 * Type definitions for A- and B- coefficient arrays as well as error- and control
 * history arrays are aligned in memory using the 'packed' attribute for optimized
 * addressing during DSP computations. These aligned data structures need to be
 * placed in specific memory locations to allow direct X/Y-access from the DSP.
 * This X/Y-memory placement is covered by the declarations used in controller
 * source file vcomp.c
 * ******************************************************************************/

/*********************************************************************************
 * @ingroup special-function-layer-npnz32-data-objects
 * @struct  DPSK4_BUCK_Q31_VCOMP_CONTROL_LOOP_COEFFICIENTS_s
 * @brief   Data structure packing A- and B- coefficient arrays in a linear memory space for optimized DSP code execution
 ********************************************************************************/
struct DPSK4_BUCK_Q31_VCOMP_CONTROL_LOOP_COEFFICIENTS_s
{
    volatile int32_t ACoefficients[3];              // A-Coefficients
    volatile int32_t BCoefficients[4];              // B-Coefficients
} __attribute__((packed));                          // Data structure packing A- and B- coefficient arrays in a linear memory space for optimized DSP code execution
typedef struct DPSK4_BUCK_Q31_VCOMP_CONTROL_LOOP_COEFFICIENTS_s DPSK4_BUCK_Q31_VCOMP_CONTROL_LOOP_COEFFICIENTS_t;

/*********************************************************************************
 * @ingroup special-function-layer-npnz32-data-objects
 * @struct  DPSK4_BUCK_Q31_VCOMP_CONTROL_LOOP_HISTORIES_s
 * @brief   Data structure packing A- and B- coefficient arrays in a linear memory space for optimized DSP code execution
 ********************************************************************************/
struct DPSK4_BUCK_Q31_VCOMP_CONTROL_LOOP_HISTORIES_s
{
    volatile fractional ControlHistory[3];          // Control History Array
    volatile fractional ErrorHistory[4];            // Error History Array
} __attribute__((packed));                          // Data structure packing control and error histories arrays in a linear memory space for optimized DSP code execution
typedef struct DPSK4_BUCK_Q31_VCOMP_CONTROL_LOOP_HISTORIES_s DPSK4_BUCK_Q31_VCOMP_CONTROL_LOOP_HISTORIES_t; // Data type of data structure packing control and error histories arrays


/*********************************************************************************
 * @ingroup special-function-layer-npnz32-objects
 * @brief   External reference to user-defined npnz32b controller data object 'dpsk4_buck_q31_vcomp'
 ********************************************************************************/
extern volatile NPNZ32b_t dpsk4_buck_q31_vcomp;                    // user-controller data object
extern volatile DPSK4_BUCK_Q31_VCOMP_CONTROL_LOOP_COEFFICIENTS_t dpsk4_buck_q31_vcomp_coefficients; // A/B-Coefficients
extern volatile DPSK4_BUCK_Q31_VCOMP_CONTROL_LOOP_HISTORIES_t dpsk4_buck_q31_vcomp_histories; // Control/Error Histories

extern volatile int32_t dpsk4_buck_q31_vcomp_ACoefficients_size; // A-coefficient array size
extern volatile int32_t dpsk4_buck_q31_vcomp_BCoefficients_size; // B-coefficient array size
extern volatile int32_t dpsk4_buck_q31_vcomp_ControlHistory_size; // Control history array size
extern volatile int32_t dpsk4_buck_q31_vcomp_ErrorHistory_size; // Error history array size

/*********************************************************************************
 * @ingroup special-function-layer-npnz16-variables
 * @var     dpsk4_buck_q31_vcomp_pterm_factor
 * @brief   Q15 fractional of the P-Term Coefficient for Plant Measurements
 ********************************************************************************/
extern volatile int32_t dpsk4_buck_q31_vcomp_pterm_factor;       // Q15 fractional of the P-Term factor

/*********************************************************************************
 * @ingroup special-function-layer-npnz16-variables
 * @var     dpsk4_buck_q31_vcomp_pterm_scaler
 * @brief   Bit-shift scaler of the P-Term Coefficient for Plant Measurements
 ********************************************************************************/
extern volatile int32_t dpsk4_buck_q31_vcomp_pterm_scaler;       // Bit-shift scaler of the P-Term factor


/* *******************************************************************************
 * Function call prototypes for initialization routines and control loop handling
 * ******************************************************************************/

/*********************************************************************************
 * @ingroup special-function-layer-npnz32-functions
 * @brief   Initializes controller coefficient arrays and normalization factors
 * @param   controller: Pointer to NPNZ Controller Data Object of type NPNZ32b_t
 *
 * @details
 *  This function needs to be called from user code at startup once to initialize
 *  coefficient arrays and number normalization settings of the dpsk4_buck_q31_vcomp controller
 *  object.
 *
 * @attention
 *  This routine DOES NOT initialize the complete controller object.
 *  User-defined settings such as pointers to the control reference, source and
 *  target registers, output minima and maxima and further, design-dependent
 *  settings, need to be specified in user code.
 ********************************************************************************/
extern volatile int dpsk4_buck_q31_vcomp_Initialize(               // dpsk4_buck_q31_vcomp initialization function call
        volatile NPNZ32b_t* controller              // Pointer to npnz32b data object
    );

/*********************************************************************************
 * @ingroup special-function-layer-npnz32-functions
 * @brief   Prototype of the Assembler routine '_dpsk4_buck_q31_vcomp_Reset' clearing the npnz32b controller output and error histories
 * @param   controller: Pointer to npnz32b data object of type NPNZ32b_t*
 *
 * @details
 *  This Assembler function clears the npnz32b controller output and
 *  error histories by settings all elements of the delay lines to zero. This
 *  resets the controller to its default state. This function should be called
 *  every time before the control loop is started from a disabled, unbiased output.
 * @note
 *  Use function 'dpsk4_buck_q31_vcomp_Precharge' to start the feedback loop controller when
 *  the output is pre-biased.
 ********************************************************************************/
extern void dpsk4_buck_q31_vcomp_Reset(                            // dpsk4_buck_q31_vcomp reset function call (Assembler)
        volatile NPNZ32b_t* controller              // Pointer to npnz32b data object
    );

/*********************************************************************************
 * @ingroup special-function-layer-npnz32-functions
 * @brief   Prototype of the Assembler routine '_dpsk4_buck_q31_vcomp_ResetControlHistory' clearing the npnz32b control output history delay line array
 * @param   controller: Pointer to npnz32b data object of type NPNZ32b_t*
 *
 * @details
 *  This Assembler function clears the npnz32b control output history delay line array
 *  by settings all elements of the delay line to zero. This effectively resets the controller
 *  to its default state. This function should be called every time before the control loop is
 *  started from a disabled, unbiased output.
 * @note
 *  Use function 'dpsk4_buck_q31_vcomp_Precharge' to start the feedback loop controller when
 *  the control loop must start with an initial non-zero output value.
 *  (e.g. Converter output is pre-biased)
 ********************************************************************************/
extern void dpsk4_buck_q31_vcomp_ResetControlHistory(              // dpsk4_buck_q31_vcomp reset control history function call (Assembler)
        volatile NPNZ32b_t* controller              // Pointer to npnz32b data object
    );

/*********************************************************************************
 * @ingroup special-function-layer-npnz32-functions
 * @brief   Prototype of the Assembler routine '_dpsk4_buck_q31_vcomp_ResetErrorHistory' clearing the npnz32b control output history delay line array
 * @param   controller: Pointer to npnz32b data object of type NPNZ32b_t*
 *
 * @details
 *  This Assembler function clears the npnz32b error input history delay line array
 *  by settings all elements of the delay line to zero. This effectively resets the controller
 *  to its default state. This function should be called every time before the control loop is
 *  started from a disabled state.
 ********************************************************************************/
extern void dpsk4_buck_q31_vcomp_ResetErrorHistory(                // dpsk4_buck_q31_vcomp reset error history function call (Assembler)
        volatile NPNZ32b_t* controller              // Pointer to npnz32b data object
    );

/*********************************************************************************
 * @ingroup special-function-layer-npnz32-functions
 * @brief   Prototype of the Assembler routine '_dpsk4_buck_q31_vcomp_Precharge' loading user-defined values into the npnz32b  controller output and error histories
 * @param   controller: Pointer to npnz32b data object of type NPNZ32b_t*
 * @param   controlInput: user-defined, constant error history value of type fractional
 * @param   controlOutput: user-defined, constant control output history value of type fractional
 *
 * @details
 *  This function loads user-defined values into npnz32b controller
 *  output and error histories where the parameters controlInput and controlOutput
 *  will written to the entire delay line of the filter emulating a pre-existing
 *  steady state operation under the user defined conditions.
 ********************************************************************************/
extern void dpsk4_buck_q31_vcomp_Precharge(                        // dpsk4_buck_q31_vcomp history pre-charge function call (Assembler)
        volatile NPNZ32b_t* controller,             // Pointer to npnz32b data object
        volatile fractional controlInput,           // user-defined, constant error history value
        volatile fractional controlOutput           // user-defined, constant control output history value
    );

/*********************************************************************************
 * @ingroup special-function-layer-npnz32-functions
 * @brief   Prototype of the Assembler routine '_dpsk4_buck_q31_vcomp_PrechargeControlHistory' loading user-defined values into the npnz32b  control output history delay line array
 * @param   controller: Pointer to npnz32b data object of type NPNZ32b_t*
 * @param   controlOutput: user-defined, constant control output history value of type fractional
 *
 * @details
 *  This function loads the user-defined value controlOutput into each cell of the
 *  npnz32b control output delay line array of the compensation filter
 *  emulating a pre-existing steady state operation under the user defined conditions.
 ********************************************************************************/
extern void dpsk4_buck_q31_vcomp_PrechargeControlHistory(          // dpsk4_buck_q31_vcomp control history pre-charge function call (Assembler)
        volatile NPNZ32b_t* controller,             // Pointer to npnz32b data object
        volatile fractional controlOutput           // user-defined, constant control output history value
    );

/*********************************************************************************
 * @ingroup special-function-layer-npnz32-functions
 * @brief   Prototype of the Assembler routine '_dpsk4_buck_q31_vcomp_PrechargeControlHistory' loading user-defined values into the npnz32b  control output history delay line array
 * @param   controller: Pointer to npnz32b data object of type NPNZ32b_t*
 * @param   controlInput: user-defined, constant control input (error) history value of type fractional
 *
 * @details
 *  This function loads the user-defined value controlInput into each cell of the
 *  npnz32b error input delay line array of the compensation filter
 *  emulating a pre-existing steady state operation under the user defined conditions.
 ********************************************************************************/
extern void dpsk4_buck_q31_vcomp_PrechargeErrorHistory(            // dpsk4_buck_q31_vcomp error history pre-charge function call (Assembler)
        volatile NPNZ32b_t* controller,             // Pointer to npnz32b data object
        volatile fractional controlInput            // user-defined, constant error input history value
    );

/*********************************************************************************
 * @ingroup special-function-layer-npnz32-functions
 * @brief   Prototype of the Assembler feedback control loop routine helping to call the dpsk4_buck_q31_vcomp controller from C-code
 * @param   controller: Pointer to npnz32b data object of type NPNZ32b_t*
 *
 * @details
 *  This function is the main controller function which must be called at
 *  the control frequency from the control interrupt service routine. It
 *  calculates the most recent control error and processes it in the compensation
 *  filter computation after which the new result is written to the control
 *  output target.
 *  Runtime control is provided through the npnz32b data object status & control word.
 * @note
 *  Available control options depend on the controller feature configuration.
 *  Please refer to the user guide for more detailed information.
 ********************************************************************************/
extern void dpsk4_buck_q31_vcomp_Update(                           // Calls the 3P3Z controller (Assembler)
        volatile NPNZ32b_t* controller              // Pointer to npnz32b data object
    );

/*********************************************************************************
 * @fn void dpsk4_buck_q31_vcomp_PTermUpdate(volatile struct NPNZ32b_s* controller)
 * @ingroup special-function-layer-npnz16-functions
 * @brief Prototype of the alternate Assembler P-Term control loop helping to call the dpsk4_buck_q31_vcomp P-Term controller from C-code
 * @param controller: Pointer to NPNZ16b data object of type struct NPNZ32b_s*
 *
 * @details
 * This function has been added as extension function supporting the development
 * process, introducing an alternative control loop able to replace the conventional
 * compensation feedback loop with a simple P-Term controller, allowing users to
 * perform measurements of the plant transfer function.
 * To use this function, users may replace the default compensation feedback loop
 * function call dpsk4_buck_q31_vcomp_Update by dpsk4_buck_q31_vcomp_PTermUpdate to perform the measurement.
 *
 * This additional controller seamlessly fits into the controller data
 * interface by using the same NPNZ16b_s data structure and does not need
 * additional configuration or initialization.
 *
 * @attention
 * THIS CONTROLLER IS USED FOR MEASUREMENTS OF THE PLANT TRANSFER FUNCTION ONLY.
 * THIS LOOP IS BY DEFAULT UNSTABLE AND ONLY WORKS UNDER STABLE TEST CONDITIONS.
 * DO NOT USE THIS CONTROLLER TYPE FOR NORMAL OPERATION
 ********************************************************************************/
extern void dpsk4_buck_q31_vcomp_PTermUpdate(                    // Calls the P-Term controller (Assembler)
        volatile struct NPNZ32b_s* controller     // Pointer to NPNZ16b data object
    );

#endif                                              // end of __SPECIAL_FUNCTION_LAYER_DPSK4_BUCK_Q31_VCOMP_H__
