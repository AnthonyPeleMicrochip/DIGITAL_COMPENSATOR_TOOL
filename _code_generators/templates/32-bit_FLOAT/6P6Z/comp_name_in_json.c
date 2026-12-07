/* *********************************************************************************
 * Digital Control Library in FLOAT format
 * *********************************************************************************
 * 6p6z controller function declarations and compensation filter coefficients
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


#include "comp_name_in_json.h"
#include "comp_name_coefficient_header_in_json.h"

volatile COMP_NAME_IN_JSON_CONTROL_LOOP_COEFFICIENTS_t comp_name_in_json_coefficients =
{
    .ACoefficients =
    {
        COMP_NAME_IN_JSON_A1,
        COMP_NAME_IN_JSON_A2,
        COMP_NAME_IN_JSON_A3,
        COMP_NAME_IN_JSON_A4,
        COMP_NAME_IN_JSON_A5,
        COMP_NAME_IN_JSON_A6
    },
    .BCoefficients =
    {
        COMP_NAME_IN_JSON_B0,
        COMP_NAME_IN_JSON_B1,
        COMP_NAME_IN_JSON_B2,
        COMP_NAME_IN_JSON_B3,
        COMP_NAME_IN_JSON_B4,
        COMP_NAME_IN_JSON_B5,
        COMP_NAME_IN_JSON_B6
    }
};

volatile COMP_NAME_IN_JSON_CONTROL_LOOP_HISTORIES_t comp_name_in_json_histories =
{
    .ControlHistory = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    .ErrorHistory = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }
};

// Public Computation normalization factors & additionnal features
volatile float comp_name_in_json_pre_scaler = 1.0f;
volatile float comp_name_in_json_post_scaler = 1.0f;
volatile float comp_name_in_json_pterm_factor = 0.0f;
volatile float comp_name_in_json_agc_factor = 1.0f;
volatile float comp_name_in_json_agc_median = 1.0f;


volatile uint32_t comp_name_in_json_ACoefficients_size =
    (uint32_t)(sizeof(comp_name_in_json_coefficients.ACoefficients) /
               sizeof(comp_name_in_json_coefficients.ACoefficients[0]));

volatile uint32_t comp_name_in_json_BCoefficients_size =
    (uint32_t)(sizeof(comp_name_in_json_coefficients.BCoefficients) /
               sizeof(comp_name_in_json_coefficients.BCoefficients[0]));

volatile uint32_t comp_name_in_json_ControlHistory_size =
    (uint32_t)(sizeof(comp_name_in_json_histories.ControlHistory) /
               sizeof(comp_name_in_json_histories.ControlHistory[0]));

volatile uint32_t comp_name_in_json_ErrorHistory_size =
    (uint32_t)(sizeof(comp_name_in_json_histories.ErrorHistory) /
               sizeof(comp_name_in_json_histories.ErrorHistory[0]));

volatile NPNZ32F_t comp_name_in_json;

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Initializes controller coefficient, history, and scaling parameters
 * @param   controller: Pointer to NPNZ32F_t controller data object
 * @return  Returns 1 after successful initialization
 ********************************************************************************/
int comp_name_in_json_Initialize(volatile NPNZ32F_t* controller)
{
    controller->Status.bits.Enable = false;
    controller->Status.value &= ~NPNZ_STATUS_SATURATION_MSK;

    controller->Filter.ptrACoefficients =
        comp_name_in_json_coefficients.ACoefficients;
    controller->Filter.ptrBCoefficients =
        comp_name_in_json_coefficients.BCoefficients;
    controller->Filter.ptrControlHistory =
        comp_name_in_json_histories.ControlHistory;
    controller->Filter.ptrErrorHistory =
        comp_name_in_json_histories.ErrorHistory;

    controller->Filter.ACoefficientsArraySize = comp_name_in_json_ACoefficients_size;
    controller->Filter.BCoefficientsArraySize = comp_name_in_json_BCoefficients_size;
    controller->Filter.ControlHistoryArraySize = comp_name_in_json_ControlHistory_size;
    controller->Filter.ErrorHistoryArraySize = comp_name_in_json_ErrorHistory_size;

    controller->Filter.PreScaler = comp_name_in_json_pre_scaler;
    controller->Filter.PostScaler = comp_name_in_json_post_scaler;
    controller->Filter.PTermFactor = comp_name_in_json_pterm_factor;

    controller->GainControl.AgcFactor = comp_name_in_json_agc_factor;
    controller->GainControl.AgcMedian = comp_name_in_json_agc_median;

    comp_name_in_json_Reset(controller);

    return 1;
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Clears the controller output and error histories
 * @param   controller: Pointer to NPNZ32F_t controller data object
 ********************************************************************************/
void comp_name_in_json_Reset(volatile NPNZ32F_t* controller)
{
    comp_name_in_json_ResetControlHistory(controller);
    comp_name_in_json_ResetErrorHistory(controller);
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Clears the control output history
 * @param   controller: Pointer to NPNZ32F_t controller data object
 ********************************************************************************/
void comp_name_in_json_ResetControlHistory(volatile NPNZ32F_t* controller)
{
    for (uint32_t i = 0U; i < controller->Filter.ControlHistoryArraySize; ++i)
    {
        comp_name_in_json_histories.ControlHistory[i] = 0.0f;
    }
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Clears the error input history
 * @param   controller: Pointer to NPNZ32F_t controller data object
 ********************************************************************************/
void comp_name_in_json_ResetErrorHistory(volatile NPNZ32F_t* controller)
{
    for (uint32_t i = 0U; i < controller->Filter.ErrorHistoryArraySize; ++i)
    {
        comp_name_in_json_histories.ErrorHistory[i] = 0.0f;
    }
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Loads user-defined values into the controller histories
 * @param   controller: Pointer to NPNZ32F_t controller data object
 * @param   controlInput: User-defined error history value
 * @param   controlOutput: User-defined control output history value
 ********************************************************************************/
void comp_name_in_json_Precharge(volatile NPNZ32F_t* controller, float controlInput, float controlOutput)
{
    comp_name_in_json_PrechargeControlHistory(controller, controlOutput);
    comp_name_in_json_PrechargeErrorHistory(controller, controlInput);
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Loads a user-defined value into the control output history
 * @param   controller: Pointer to NPNZ32F_t controller data object
 * @param   controlOutput: User-defined control output history value
 ********************************************************************************/
void comp_name_in_json_PrechargeControlHistory(volatile NPNZ32F_t* controller, float controlOutput)
{
    for (uint32_t i = 0U; i < controller->Filter.ControlHistoryArraySize; ++i)
    {
        comp_name_in_json_histories.ControlHistory[i] = controlOutput;
    }
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Loads a user-defined value into the error input history
 * @param   controller: Pointer to NPNZ32F_t controller data object
 * @param   controlInput: User-defined error input history value
 ********************************************************************************/
void comp_name_in_json_PrechargeErrorHistory(volatile NPNZ32F_t* controller, float controlInput)
{
    for (uint32_t i = 0U; i < controller->Filter.ErrorHistoryArraySize; ++i)
    {
        comp_name_in_json_histories.ErrorHistory[i] = controlInput;
    }
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Executes one floating point 6P6Z compensator calculation
 * @param   controller: Pointer to NPNZ32F_t controller data object
 ********************************************************************************/
float comp_name_in_json_Update(volatile NPNZ32F_t* controller)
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
    comp_name_in_json_histories.ErrorHistory[6] = comp_name_in_json_histories.ErrorHistory[5];
    comp_name_in_json_histories.ErrorHistory[5] = comp_name_in_json_histories.ErrorHistory[4];
    comp_name_in_json_histories.ErrorHistory[4] = comp_name_in_json_histories.ErrorHistory[3];
    comp_name_in_json_histories.ErrorHistory[3] = comp_name_in_json_histories.ErrorHistory[2];
    comp_name_in_json_histories.ErrorHistory[2] = comp_name_in_json_histories.ErrorHistory[1];
    comp_name_in_json_histories.ErrorHistory[1] = comp_name_in_json_histories.ErrorHistory[0];
    comp_name_in_json_histories.ErrorHistory[0] = error;

    // Calculating new output. The control history must be read before it is
    // shifted, otherwise A1 and A2 both multiply u(n-1) and u(n-6) is dropped.
    float control_output =
    comp_name_in_json_histories.ErrorHistory[0] * comp_name_in_json_coefficients.BCoefficients[0] +
    comp_name_in_json_histories.ErrorHistory[1] * comp_name_in_json_coefficients.BCoefficients[1] +
    comp_name_in_json_histories.ErrorHistory[2] * comp_name_in_json_coefficients.BCoefficients[2] +
    comp_name_in_json_histories.ErrorHistory[3] * comp_name_in_json_coefficients.BCoefficients[3] +
    comp_name_in_json_histories.ErrorHistory[4] * comp_name_in_json_coefficients.BCoefficients[4] +
    comp_name_in_json_histories.ErrorHistory[5] * comp_name_in_json_coefficients.BCoefficients[5] +
    comp_name_in_json_histories.ErrorHistory[6] * comp_name_in_json_coefficients.BCoefficients[6] +
    comp_name_in_json_histories.ControlHistory[0] * comp_name_in_json_coefficients.ACoefficients[0] +
    comp_name_in_json_histories.ControlHistory[1] * comp_name_in_json_coefficients.ACoefficients[1] +
    comp_name_in_json_histories.ControlHistory[2] * comp_name_in_json_coefficients.ACoefficients[2] +
    comp_name_in_json_histories.ControlHistory[3] * comp_name_in_json_coefficients.ACoefficients[3] +
    comp_name_in_json_histories.ControlHistory[4] * comp_name_in_json_coefficients.ACoefficients[4] +
    comp_name_in_json_histories.ControlHistory[5] * comp_name_in_json_coefficients.ACoefficients[5];

    // Apply Post scaling factor. Can be skipped if none.
    control_output *= controller->Filter.PostScaler;

    // Updating Control history (shifted after the computation above)
    comp_name_in_json_histories.ControlHistory[5] = comp_name_in_json_histories.ControlHistory[4];
    comp_name_in_json_histories.ControlHistory[4] = comp_name_in_json_histories.ControlHistory[3];
    comp_name_in_json_histories.ControlHistory[3] = comp_name_in_json_histories.ControlHistory[2];
    comp_name_in_json_histories.ControlHistory[2] = comp_name_in_json_histories.ControlHistory[1];
    comp_name_in_json_histories.ControlHistory[1] = comp_name_in_json_histories.ControlHistory[0];
    comp_name_in_json_histories.ControlHistory[0] = control_output;

    // AGC; skipped by default here. Can be in future be modulating PostScaler for single Scale step,
    // aka, multiply PostScaler with AGC gain
    /*if (controller->Status.bits.AgcEnable)
    {
        comp_name_in_json_histories.ControlHistory[0] *= controller->GainControl.AgcFactor;
    }
    */

    // Output clamping
    if (comp_name_in_json_histories.ControlHistory[0] > controller->Limits.MaxOutput)
    {
        comp_name_in_json_histories.ControlHistory[0] = controller->Limits.MaxOutput;
        controller->Status.bits.UpperSaturationEvent = true;
        controller->Status.bits.LowerSaturationEvent = false;
    } else {
        controller->Status.bits.UpperSaturationEvent = false;
    }
    if (comp_name_in_json_histories.ControlHistory[0] < controller->Limits.MinOutput)
    {
        comp_name_in_json_histories.ControlHistory[0] = controller->Limits.MinOutput;
        controller->Status.bits.UpperSaturationEvent = false;
        controller->Status.bits.LowerSaturationEvent = true;
    } else
    {
        controller->Status.bits.LowerSaturationEvent = false;
    }
    return(comp_name_in_json_histories.ControlHistory[0]);
}

/*********************************************************************************
 * @ingroup special-function-layer-float-compensator-functions
 * @brief   Executes a P-term measurement update
 * @param   controller: Pointer to NPNZ32F_t controller data object
 ********************************************************************************/
float comp_name_in_json_PTermUpdate(volatile NPNZ32F_t* controller)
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

    comp_name_in_json_histories.ControlHistory[0] = error * comp_name_in_json_pterm_factor;

    // Output clamping
    if (comp_name_in_json_histories.ControlHistory[0] > controller->Limits.MaxOutput)
    {
        comp_name_in_json_histories.ControlHistory[0] = controller->Limits.MaxOutput;
        controller->Status.bits.UpperSaturationEvent = true;
        controller->Status.bits.LowerSaturationEvent = false;
    } else {
        controller->Status.bits.UpperSaturationEvent = false;
    }
    if (comp_name_in_json_histories.ControlHistory[0] < controller->Limits.MinOutput)
    {
        comp_name_in_json_histories.ControlHistory[0] = controller->Limits.MinOutput;
        controller->Status.bits.UpperSaturationEvent = false;
        controller->Status.bits.LowerSaturationEvent = true;
    } else
    {
        controller->Status.bits.LowerSaturationEvent = false;
    }
    return(comp_name_in_json_histories.ControlHistory[0]);
}
