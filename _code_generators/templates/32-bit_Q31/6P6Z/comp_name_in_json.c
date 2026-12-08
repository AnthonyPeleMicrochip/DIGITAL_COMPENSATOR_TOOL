/* *********************************************************************************
 * Digital Control Library in Q31 format
 * *********************************************************************************
 * 6p6z controller function declarations and compensation filter coefficients
 * derived for following operating conditions:
 * *********************************************************************************
 *
 *  Controller Type:    6P6Z Compensator Library
 *  Fixed Point Format: Q31
 *  Scaling Mode:       - Error Input Pre-Normalization (bit-shift) using 6p6z_q31_comp_lib_pre_shift
 *                      - A-Term result Post-Normalization (bit-shift) using 6p6z_q31_comp_lib_post_shift_A
 *                      - B-Term result Post-Normalization (bit-shift) using 6p6z_q31_comp_lib_post_shift_B
 *                      - Output result scaler before clamping (bit-shit) using 6p6z_q31_comp_lib_post_scaler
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

#include "comp_name_in_json.h"                                  // include individual controller header file
#include "comp_name_coefficient_header_in_json.h"


/* *********************************************************************************
 * Data Arrays:
 * ============
 *
 * This source file declares the default parameters of the z-domain compensation
 * filter. The NPNZ32b_t data structure contains two pointers to A- and B-
 * coefficient arrays and two pointers to control and error history arrays.
 *
 * For optimized data processing during DSP computations, these arrays must be
 * located in specific memory locations (X-space for coefficient arrays and
 * Y-space for control and error history arrays).
 *
 * The following declarations are used to define the array data contents, their
 * length and memory location. These declarations are made publicly accessible
 * through extern declarations in header file comp_name_in_json.h
 * ********************************************************************************/

volatile int32_t comp_name_in_json_ACoefficients_size = (sizeof(comp_name_in_json_coefficients.ACoefficients)/sizeof(comp_name_in_json_coefficients.ACoefficients[0])); // A-coefficient array size
volatile int32_t comp_name_in_json_BCoefficients_size = (sizeof(comp_name_in_json_coefficients.BCoefficients)/sizeof(comp_name_in_json_coefficients.BCoefficients[0])); // B-coefficient array size
volatile int32_t comp_name_in_json_ControlHistory_size = (sizeof(comp_name_in_json_histories.ControlHistory)/sizeof(comp_name_in_json_histories.ControlHistory[0])); // Control history array size
volatile int32_t comp_name_in_json_ErrorHistory_size = (sizeof(comp_name_in_json_histories.ErrorHistory)/sizeof(comp_name_in_json_histories.ErrorHistory[0])); // Error history array size

volatile int32_t comp_name_in_json_ACoefficients [6] =						
{						
    COMP_NAME_IN_JSON_A1, // Coefficient A1 will be multiplied with controller output u(n-1)
    COMP_NAME_IN_JSON_A2, // Coefficient A2 will be multiplied with controller output u(n-2)
    COMP_NAME_IN_JSON_A3, // Coefficient A3 will be multiplied with controller output u(n-3)
    COMP_NAME_IN_JSON_A4, // Coefficient A4 will be multiplied with controller output u(n-4)
    COMP_NAME_IN_JSON_A5, // Coefficient A5 will be multiplied with controller output u(n-5)
    COMP_NAME_IN_JSON_A6  // Coefficient A6 will be multiplied with controller output u(n-6)
};						
						
volatile int32_t comp_name_in_json_BCoefficients [7] =						
{						
    COMP_NAME_IN_JSON_B0, // Coefficient B0 will be multiplied with error input e(n-0)
    COMP_NAME_IN_JSON_B1, // Coefficient B1 will be multiplied with error input e(n-1)
    COMP_NAME_IN_JSON_B2, // Coefficient B2 will be multiplied with error input e(n-2)
    COMP_NAME_IN_JSON_B3, // Coefficient B3 will be multiplied with error input e(n-3)
    COMP_NAME_IN_JSON_B4, // Coefficient B4 will be multiplied with error input e(n-4)
    COMP_NAME_IN_JSON_B5, // Coefficient B5 will be multiplied with error input e(n-5)
    COMP_NAME_IN_JSON_B6  // Coefficient B6 will be multiplied with error input e(n-6)
};

// Computation normalization factors						
volatile int32_t comp_name_in_json_pre_shift = 8;       // Bit-shift value used to perform input value normalization. 12-bit ADC input shifted to Q20						
volatile int32_t comp_name_in_json_post_shift_A = COMP_NAME_IN_JSON_A_TERMS_BIT_SHIFT_SCALING;   // Bit-shift value A used to perform control output value backward normalization						
volatile int32_t comp_name_in_json_post_shift_B = COMP_NAME_IN_JSON_B_TERMS_BIT_SHIFT_SCALING;    // Bit-shift value B used to perform control output value backward normalization						
volatile int32_t comp_name_in_json_post_scaler = 0;     // Q31 fractional factor used to perform control output value backward normalization						
											
				
// User-defined NPNZ32b_t controller data object						
volatile NPNZ32b_t comp_name_in_json;                  // user-controller data object						
						
/* ********************************************************************************/						

/* *********************************************************************************
 * Controller Initialization:
 * ==========================
  *
 * Public controller initialization function loading known default settings
 * into the NPNZ32b data structure.
 *
 * ********************************************************************************/

volatile int comp_name_in_json_Initialize(volatile NPNZ32b_t* controller)
{
    // Initialize controller data structure at runtime with pre-defined default values
    controller->Status.bits.Enable = false;         // turn off feedback loop
    controller->Status.value  &= ~NPNZ_STATUS_SATURATION_MSK; // clear status flag bits

    controller->Filter.ptrACoefficients = &comp_name_in_json_coefficients.ACoefficients[0]; // initialize pointer to A-coefficients array
    controller->Filter.ptrBCoefficients = &comp_name_in_json_coefficients.BCoefficients[0]; // initialize pointer to B-coefficients array
    controller->Filter.ptrControlHistory = &comp_name_in_json_histories.ControlHistory[0]; // initialize pointer to control history array
    controller->Filter.ptrErrorHistory = &comp_name_in_json_histories.ErrorHistory[0]; // initialize pointer to error history array
    controller->Filter.normPostShiftA = comp_name_in_json_post_shift_A; // initialize A-coefficients/single bit-shift scaler
    controller->Filter.normPostShiftB = comp_name_in_json_post_shift_B; // initialize B-coefficients/dual/post scale factor bit-shift scaler
    controller->Filter.normPostScaler = comp_name_in_json_post_scaler; // initialize control output value normalization scaling factor
    controller->Filter.normPreShift = comp_name_in_json_pre_shift; // initialize A-coefficients/single bit-shift scaler
    
    controller->Filter.ACoefficientsArraySize = comp_name_in_json_ACoefficients_size; // initialize A-coefficients array size
    controller->Filter.BCoefficientsArraySize = comp_name_in_json_BCoefficients_size; // initialize B-coefficients array size
    controller->Filter.ControlHistoryArraySize = comp_name_in_json_ControlHistory_size; // initialize control history array size
    controller->Filter.ErrorHistoryArraySize = comp_name_in_json_ErrorHistory_size; // initialize error history array size

    // Load default set of A-coefficients from user RAM into controller A-array located in X-Space
    for (int i=0; i<controller->Filter.ACoefficientsArraySize; i++)
    {
        comp_name_in_json_coefficients.ACoefficients[i] = comp_name_in_json_ACoefficients[i]; // Load coefficient A(n) value into comp_name_in_json coefficient(i) data space
    }

    // Load default set of B-coefficients from user RAM into controller B-array located in X-Space
    for (int i=0; i<controller->Filter.BCoefficientsArraySize; i++)
    {
        comp_name_in_json_coefficients.BCoefficients[i] = comp_name_in_json_BCoefficients[i]; // Load coefficient B(n) value into comp_name_in_json coefficient(i) data space
    }
    
    // Clear error and control histories of the 6P6Z controller
    comp_name_in_json_Reset(controller);
    
    // Load P-Term factor and scaler into data structure
    //controller->Filter.PTermFactor = comp_name_in_json_pterm_factor;
    //controller->Filter.PTermScaler = comp_name_in_json_pterm_scaler;
    
    return(1);
}
