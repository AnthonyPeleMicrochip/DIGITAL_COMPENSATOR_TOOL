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


#include "dpsk4_buck_float_vcomp.h"
#include "DPSK4_BUCK_FLOAT_vcomp_coefficients.h"

volatile DPSK4_BUCK_FLOAT_VCOMP_CONTROL_LOOP_COEFFICIENTS_t dpsk4_buck_float_vcomp_coefficients =
{
    .ACoefficients =
    {
        DPSK4_BUCK_FLOAT_VCOMP_A1,
        DPSK4_BUCK_FLOAT_VCOMP_A2,
        DPSK4_BUCK_FLOAT_VCOMP_A3
    },
    .BCoefficients =
    {
        DPSK4_BUCK_FLOAT_VCOMP_B0,
        DPSK4_BUCK_FLOAT_VCOMP_B1,
        DPSK4_BUCK_FLOAT_VCOMP_B2,
        DPSK4_BUCK_FLOAT_VCOMP_B3
    }
};

// Public Computation normalization factors & additionnal features
volatile float dpsk4_buck_float_vcomp_pre_scaler = 1.0f;
volatile float dpsk4_buck_float_vcomp_post_scaler = 1.0f;
volatile float dpsk4_buck_float_vcomp_pterm_factor = 0.0f;
volatile float dpsk4_buck_float_vcomp_agc_factor = 1.0f;
volatile float dpsk4_buck_float_vcomp_agc_median = 1.0f;


volatile uint32_t dpsk4_buck_float_vcomp_ACoefficients_size =
    (uint32_t)(sizeof(dpsk4_buck_float_vcomp_coefficients.ACoefficients) /
               sizeof(dpsk4_buck_float_vcomp_coefficients.ACoefficients[0]));

volatile uint32_t dpsk4_buck_float_vcomp_BCoefficients_size =
    (uint32_t)(sizeof(dpsk4_buck_float_vcomp_coefficients.BCoefficients) /
               sizeof(dpsk4_buck_float_vcomp_coefficients.BCoefficients[0]));

volatile uint32_t dpsk4_buck_float_vcomp_ControlHistory_size =
    (uint32_t)(sizeof(dpsk4_buck_float_vcomp_histories.ControlHistory) /
               sizeof(dpsk4_buck_float_vcomp_histories.ControlHistory[0]));

volatile uint32_t dpsk4_buck_float_vcomp_ErrorHistory_size =
    (uint32_t)(sizeof(dpsk4_buck_float_vcomp_histories.ErrorHistory) /
               sizeof(dpsk4_buck_float_vcomp_histories.ErrorHistory[0]));

volatile NPNZ32F_t dpsk4_buck_float_vcomp;

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Initializes controller coefficient, history, and scaling parameters
 * @param   controller: Pointer to NPNZ32F_t controller data object
 * @return  Returns 1 after successful initialization
 ********************************************************************************/
int dpsk4_buck_float_vcomp_Initialize(volatile NPNZ32F_t* controller)
{
    controller->Status.bits.Enable = false;
    controller->Status.value &= ~NPNZ_STATUS_SATURATION_MSK;

    controller->Filter.ptrACoefficients =
        dpsk4_buck_float_vcomp_coefficients.ACoefficients;
    controller->Filter.ptrBCoefficients =
        dpsk4_buck_float_vcomp_coefficients.BCoefficients;
    controller->Filter.ptrControlHistory =
        dpsk4_buck_float_vcomp_histories.ControlHistory;
    controller->Filter.ptrErrorHistory =
        dpsk4_buck_float_vcomp_histories.ErrorHistory;

    controller->Filter.ACoefficientsArraySize = dpsk4_buck_float_vcomp_ACoefficients_size;
    controller->Filter.BCoefficientsArraySize = dpsk4_buck_float_vcomp_BCoefficients_size;
    controller->Filter.ControlHistoryArraySize = dpsk4_buck_float_vcomp_ControlHistory_size;
    controller->Filter.ErrorHistoryArraySize = dpsk4_buck_float_vcomp_ErrorHistory_size;

    controller->Filter.PreScaler = dpsk4_buck_float_vcomp_pre_scaler;
    controller->Filter.PostScaler = dpsk4_buck_float_vcomp_post_scaler;
    controller->Filter.PTermFactor = dpsk4_buck_float_vcomp_pterm_factor;

    controller->GainControl.AgcFactor = dpsk4_buck_float_vcomp_agc_factor;
    controller->GainControl.AgcMedian = dpsk4_buck_float_vcomp_agc_median;

    dpsk4_buck_float_vcomp_Reset(controller);

    return 1;
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Clears the controller output and error histories
 * @param   controller: Pointer to NPNZ32F_t controller data object
 ********************************************************************************/
void dpsk4_buck_float_vcomp_Reset(volatile NPNZ32F_t* controller)
{
    dpsk4_buck_float_vcomp_ResetControlHistory(controller);
    dpsk4_buck_float_vcomp_ResetErrorHistory(controller);
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Clears the control output history
 * @param   controller: Pointer to NPNZ32F_t controller data object
 ********************************************************************************/
void dpsk4_buck_float_vcomp_ResetControlHistory(volatile NPNZ32F_t* controller)
{
    for (uint32_t i = 0U; i < controller->Filter.ControlHistoryArraySize; ++i)
    {
        dpsk4_buck_float_vcomp_histories.ControlHistory[i] = 0.0f;
    }
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Clears the error input history
 * @param   controller: Pointer to NPNZ32F_t controller data object
 ********************************************************************************/
void dpsk4_buck_float_vcomp_ResetErrorHistory(volatile NPNZ32F_t* controller)
{
    for (uint32_t i = 0U; i < controller->Filter.ErrorHistoryArraySize; ++i)
    {
        dpsk4_buck_float_vcomp_histories.ErrorHistory[i] = 0.0f;
    }
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Loads user-defined values into the controller histories
 * @param   controller: Pointer to NPNZ32F_t controller data object
 * @param   controlInput: User-defined error history value
 * @param   controlOutput: User-defined control output history value
 ********************************************************************************/
void dpsk4_buck_float_vcomp_Precharge(volatile NPNZ32F_t* controller, float controlInput, float controlOutput)
{
    dpsk4_buck_float_vcomp_PrechargeControlHistory(controller, controlOutput);
    dpsk4_buck_float_vcomp_PrechargeErrorHistory(controller, controlInput);
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Loads a user-defined value into the control output history
 * @param   controller: Pointer to NPNZ32F_t controller data object
 * @param   controlOutput: User-defined control output history value
 ********************************************************************************/
void dpsk4_buck_float_vcomp_PrechargeControlHistory(volatile NPNZ32F_t* controller, float controlOutput)
{
    for (uint32_t i = 0U; i < controller->Filter.ControlHistoryArraySize; ++i)
    {
        dpsk4_buck_float_vcomp_histories.ControlHistory[i] = controlOutput;
    }
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Loads a user-defined value into the error input history
 * @param   controller: Pointer to NPNZ32F_t controller data object
 * @param   controlInput: User-defined error input history value
 ********************************************************************************/
void dpsk4_buck_float_vcomp_PrechargeErrorHistory(volatile NPNZ32F_t* controller, float controlInput)
{
    for (uint32_t i = 0U; i < controller->Filter.ErrorHistoryArraySize; ++i)
    {
        dpsk4_buck_float_vcomp_histories.ControlHistory[i] = controlInput;
    }
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Executes one floating point 3P3Z compensator calculation
 * @param   controller: Pointer to NPNZ32F_t controller data object
 ********************************************************************************/
float dpsk4_buck_float_vcomp_Update(volatile NPNZ32F_t* controller)
{
    if (!controller->Status.bits.Enable)
    {
        return(0);
    }

    // Error calculation with scaling factor. If Scaling factor done outside,
    // like when doing (uint32_t) ADC result to (float)), scaling might be done
    // outside Update routine
    float error = (*(controller->Ports.ControlReference.handle) - *(controller->Ports.Source.handle)) * (controller->Filter.PreScaler);
    // If no scaling, could be shortened to
    // float error = *(controller->Ports.ControlReference.handle) - *(controller->Ports.Source.handle);

    // FUTURE INVESTIGATION: do compensator calculations At beginning and update histories after target write
    // Updating Error history
    dpsk4_buck_float_vcomp_histories.ErrorHistory[3] = dpsk4_buck_float_vcomp_histories.ErrorHistory[2];
    dpsk4_buck_float_vcomp_histories.ErrorHistory[2] = dpsk4_buck_float_vcomp_histories.ErrorHistory[1];
    dpsk4_buck_float_vcomp_histories.ErrorHistory[1] = dpsk4_buck_float_vcomp_histories.ErrorHistory[0];
    dpsk4_buck_float_vcomp_histories.ErrorHistory[0] = error;
    
    // Updating Control history
    dpsk4_buck_float_vcomp_histories.ControlHistory[2] = dpsk4_buck_float_vcomp_histories.ControlHistory[1];
    dpsk4_buck_float_vcomp_histories.ControlHistory[1] = dpsk4_buck_float_vcomp_histories.ControlHistory[0];
    // Calculating new output
    dpsk4_buck_float_vcomp_histories.ControlHistory[0] =
    dpsk4_buck_float_vcomp_histories.ErrorHistory[0] * dpsk4_buck_float_vcomp_coefficients.BCoefficients[0] +
    dpsk4_buck_float_vcomp_histories.ErrorHistory[1] * dpsk4_buck_float_vcomp_coefficients.BCoefficients[1] +
    dpsk4_buck_float_vcomp_histories.ErrorHistory[2] * dpsk4_buck_float_vcomp_coefficients.BCoefficients[2] +
    dpsk4_buck_float_vcomp_histories.ErrorHistory[3] * dpsk4_buck_float_vcomp_coefficients.BCoefficients[3] +
    dpsk4_buck_float_vcomp_histories.ControlHistory[0] * dpsk4_buck_float_vcomp_coefficients.ACoefficients[0] +
    dpsk4_buck_float_vcomp_histories.ControlHistory[1] * dpsk4_buck_float_vcomp_coefficients.ACoefficients[1] +
    dpsk4_buck_float_vcomp_histories.ControlHistory[2] * dpsk4_buck_float_vcomp_coefficients.ACoefficients[2];

    // Apply Post scaling factor. Can be skipped if none.
    dpsk4_buck_float_vcomp_histories.ControlHistory[0] *= controller->Filter.PostScaler;

    // AGC; skipped by default here. Can be in future be modulating PostScaler for single Scale step,
    // aka, multiply PostScaler with AGC gain
    /*if (controller->Status.bits.AgcEnable)
    {
        dpsk4_buck_float_vcomp_histories.ControlHistory[0] *= controller->GainControl.AgcFactor;
    }
    */

    // Output clamping
    if (dpsk4_buck_float_vcomp_histories.ControlHistory[0] > controller->Limits.MaxOutput)
    {
        dpsk4_buck_float_vcomp_histories.ControlHistory[0] = controller->Limits.MaxOutput;
        controller->Status.bits.UpperSaturationEvent = true;
        controller->Status.bits.LowerSaturationEvent = false;
    } else {
        controller->Status.bits.UpperSaturationEvent = false;
    }
    if (dpsk4_buck_float_vcomp_histories.ControlHistory[0] < controller->Limits.MinOutput)
    {
        dpsk4_buck_float_vcomp_histories.ControlHistory[0] = controller->Limits.MinOutput;
        controller->Status.bits.UpperSaturationEvent = false;
        controller->Status.bits.LowerSaturationEvent = true;
    } else
    {
        controller->Status.bits.LowerSaturationEvent = false;
    }
    return(dpsk4_buck_float_vcomp_histories.ControlHistory[0]);
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Executes a P-term measurement update
 * @param   controller: Pointer to NPNZ32F_t controller data object
 ********************************************************************************/
float dpsk4_buck_float_vcomp_PTermUpdate(volatile NPNZ32F_t* controller)
{
    if (!controller->Status.bits.Enable)
    {
        return(0);
    }

    // Error calculation with scaling factor. If Scaling factor done outside,
    // like when doing (uint32_t) ADC result to (float)), scaling might be done
    // outside Update routine
    float error = (*(controller->Ports.ControlReference.handle) - *(controller->Ports.Source.handle)) * (controller->Filter.PreScaler);
    // If no scaling, could be shortened to
    // float error = *(controller->Ports.ControlReference.handle) - *(controller->Ports.Source.handle);

    dpsk4_buck_float_vcomp_histories.ControlHistory[0] = error * dpsk4_buck_float_vcomp_pterm_factor;

    // Output clamping
    if (dpsk4_buck_float_vcomp_histories.ControlHistory[0] > controller->Limits.MaxOutput)
    {
        dpsk4_buck_float_vcomp_histories.ControlHistory[0] = controller->Limits.MaxOutput;
        controller->Status.bits.UpperSaturationEvent = true;
        controller->Status.bits.LowerSaturationEvent = false;
    } else {
        controller->Status.bits.UpperSaturationEvent = false;
    }
    if (dpsk4_buck_float_vcomp_histories.ControlHistory[0] < controller->Limits.MinOutput)
    {
        dpsk4_buck_float_vcomp_histories.ControlHistory[0] = controller->Limits.MinOutput;
        controller->Status.bits.UpperSaturationEvent = false;
        controller->Status.bits.LowerSaturationEvent = true;
    } else
    {
        controller->Status.bits.LowerSaturationEvent = false;
    }
    return(dpsk4_buck_float_vcomp_histories.ControlHistory[0]);
}

