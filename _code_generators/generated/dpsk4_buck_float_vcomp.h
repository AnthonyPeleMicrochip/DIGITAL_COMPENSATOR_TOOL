/* *********************************************************************************
 * Digital Control Library in FLOAT format
 * *********************************************************************************
 * 3p3z controller function declarations and compensation filter coefficients
 * derived for following operating conditions:
 * *********************************************************************************
 *
 *  Controller Type:    nPnZ Compensator Library
 *  Floating Point Format:  FLOAT
 * * *********************************************************************************
 * User:                M24683
 * Date/Time:           27/10/2026 09:44:00
 * ********************************************************************************/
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

#ifndef __SPECIAL_FUNCTION_LAYER_DPSK4_BUCK_FLOAT_VCOMP_H__
#define __SPECIAL_FUNCTION_LAYER_DPSK4_BUCK_FLOAT_VCOMP_H__

#include "npnz32b_float.h"

#ifndef CONTROL_LOOP_DPSK4_BUCK_FLOAT_VCOMP
#define CONTROL_LOOP_DPSK4_BUCK_FLOAT_VCOMP
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-data-objects
 * @struct  DPSK4_BUCK_FLOAT_VCOMP_CONTROL_LOOP_COEFFICIENTS_s
 * @brief   Floating point A and B coefficient arrays
 * @details This structure packs the 3P3Z controller A and B coefficient arrays
 *          in a linear memory space. All coefficients are stored as float values.
 ********************************************************************************/
struct DPSK4_BUCK_FLOAT_VCOMP_CONTROL_LOOP_COEFFICIENTS_s
{
    volatile float ACoefficients[3];                ///< A coefficients A1 to A3
    volatile float BCoefficients[4];                ///< B coefficients B0 to B3
};
typedef struct DPSK4_BUCK_FLOAT_VCOMP_CONTROL_LOOP_COEFFICIENTS_s DPSK4_BUCK_FLOAT_VCOMP_CONTROL_LOOP_COEFFICIENTS_t; ///< Floating point coefficient array data type

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-data-objects
 * @struct  DPSK4_BUCK_FLOAT_VCOMP_CONTROL_LOOP_HISTORIES_s
 * @brief   Floating point control and error history arrays
 * @details This structure packs the 3P3Z control output and error input history
 *          arrays in a linear memory space. All history samples are stored as
 *          float values.
 ********************************************************************************/
struct DPSK4_BUCK_FLOAT_VCOMP_CONTROL_LOOP_HISTORIES_s
{
    volatile float ControlHistory[3];               ///< Control output history u(n-1) to u(n-3)
    volatile float ErrorHistory[4];                 ///< Control error history e(n) to e(n-3)
};
typedef struct DPSK4_BUCK_FLOAT_VCOMP_CONTROL_LOOP_HISTORIES_s DPSK4_BUCK_FLOAT_VCOMP_CONTROL_LOOP_HISTORIES_t;     ///< Floating point history array data type

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-data-objects
 * @brief   External references to the floating point controller data objects
 ********************************************************************************/
extern volatile NPNZ32F_t dpsk4_buck_float_vcomp;
extern volatile DPSK4_BUCK_FLOAT_VCOMP_CONTROL_LOOP_COEFFICIENTS_t dpsk4_buck_float_vcomp_coefficients;
extern volatile DPSK4_BUCK_FLOAT_VCOMP_CONTROL_LOOP_HISTORIES_t dpsk4_buck_float_vcomp_histories;

extern volatile uint32_t dpsk4_buck_float_vcomp_ACoefficients_size;
extern volatile uint32_t dpsk4_buck_float_vcomp_BCoefficients_size;
extern volatile uint32_t dpsk4_buck_float_vcomp_ControlHistory_size;
extern volatile uint32_t dpsk4_buck_float_vcomp_ErrorHistory_size;

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-variables
 * @var     dpsk4_buck_float_vcomp_pterm_factor
 * @brief   Floating point P-Term factor used for plant measurements
 ********************************************************************************/
extern volatile float dpsk4_buck_float_vcomp_pterm_factor;

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-variables
 * @var     dpsk4_buck_float_vcomp_agc_factor
 * @brief   Floating point AGC factor and median used for AGC feature
 ********************************************************************************/
extern volatile float dpsk4_buck_float_vcomp_agc_factor;
extern volatile float dpsk4_buck_float_vcomp_agc_median;


/* *******************************************************************************
 * Function call prototypes for initialization routines and control loop handling
 * ******************************************************************************/

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Initializes controller coefficient, history, and scaling parameters
 * @param   controller: Pointer to NPNZ32F_t controller data object
 * @return  Returns 1 after successful initialization
 *
 * @details
 *  This function loads the generated A and B coefficients, clears all histories,
 *  connects the filter pointers to the internal coefficient and history arrays,
 *  and disables the control loop. User code must configure ports, limits and
 *  optional advanced features before enabling the loop.
 ********************************************************************************/
extern int dpsk4_buck_float_vcomp_Initialize(volatile NPNZ32F_t* controller);

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Clears the controller output and error histories
 * @param   controller: Pointer to NPNZ32F_t controller data object
 *
 * @details
 *  This function clears all entries in the control output and error histories.
 ********************************************************************************/
extern void dpsk4_buck_float_vcomp_Reset(volatile NPNZ32F_t* controller);

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Clears the control output history
 * @param   controller: Pointer to NPNZ32F_t controller data object
 ********************************************************************************/
extern void dpsk4_buck_float_vcomp_ResetControlHistory(volatile NPNZ32F_t* controller);

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Clears the error input history
 * @param   controller: Pointer to NPNZ32F_t controller data object
 ********************************************************************************/
extern void dpsk4_buck_float_vcomp_ResetErrorHistory(volatile NPNZ32F_t* controller);

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Loads user-defined values into the controller histories
 * @param   controller: Pointer to NPNZ32F_t controller data object
 * @param   controlInput: User-defined error history value
 * @param   controlOutput: User-defined control output history value
 ********************************************************************************/
extern void dpsk4_buck_float_vcomp_Precharge(volatile NPNZ32F_t* controller, float controlInput, float controlOutput);

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Loads a user-defined value into the control output history
 * @param   controller: Pointer to NPNZ32F_t controller data object
 * @param   controlOutput: User-defined control output history value
 ********************************************************************************/
extern void dpsk4_buck_float_vcomp_PrechargeControlHistory(volatile NPNZ32F_t* controller, float controlOutput);

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Loads a user-defined value into the error input history
 * @param   controller: Pointer to NPNZ32F_t controller data object
 * @param   controlInput: User-defined error input history value
 ********************************************************************************/
extern void dpsk4_buck_float_vcomp_PrechargeErrorHistory(volatile NPNZ32F_t* controller, float controlInput);

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Executes one floating point 3P3Z compensator calculation
 * @param   controller: Pointer to NPNZ32F_t controller data object
 *
 * @details
 *  This function calculates the latest control error, updates the error and
 *  control histories, evaluates the 3P3Z difference equation, applies optional
 *  gain and limit processing, and writes the result to the target signal.
 ********************************************************************************/
extern float dpsk4_buck_float_vcomp_Update(volatile NPNZ32F_t* controller);

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Executes a P-term measurement update
 * @param   controller: Pointer to NPNZ32F_t controller data object
 *
 * @details
 *  This function applies the configured P-term factor to the latest control error
 *  and writes the result to the target signal. It is intended for plant
 *  measurements only.
 ********************************************************************************/
extern float dpsk4_buck_float_vcomp_PTermUpdate(volatile NPNZ32F_t* controller);

#ifdef __cplusplus
}
#endif

#endif                                              // end of __SPECIAL_FUNCTION_LAYER_DPSK4_BUCK_FLOAT_VCOMP_H__
