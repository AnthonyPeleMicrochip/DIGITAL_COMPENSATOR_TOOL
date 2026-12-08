;  LICENSE / DISCLAIMER
; **********************************************************************************
;  Microchip Technology Inc. and its subsidiaries.  You may use this software 
;  and any derivatives exclusively with Microchip products. 
;  
;  THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER 
;  EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED 
;  WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A 
;  PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION 
;  WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION. 
;  
;  IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
;  INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
;  WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS 
;  BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE 
;  FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS 
;  IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF 
;  ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE. 
;  
;  MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE 
;  TERMS.
; **********************************************************************************
;------------------------------------------------------------------------------
; Define status flags bit positions
    .equ NPNZ32_STATUS_ENABLED,                 15  ; bit position of the ENABLE control bit
    .equ NPNZ32_STATUS_AGC_ENABLED,             14  ; bit position of the AGC_ENABLED control bit
    .equ NPNZ32_STATUS_SWAP_SOURCE,             12  ; bit position of the SWAP_SOURCE control bit
    .equ NPNZ32_STATUS_SWAP_REFERENCE,          11  ; bit position of the SWAP_REFERENCE control bit
    .equ NPNZ32_STATUS_SWAP_TARGET,             10  ; bit position of the SWAP_TARGET control bit
    .equ NPNZ32_STATUS_MIRROR_TARGET,           9   ; bit position of the MIRROR_TARGET_FLAG status bit
    .equ NPNZ32_STATUS_INVERT_INPUT,            8   ; bit position of the INVERT_INPUT control bit
    .equ NPNZ32_STATUS_USAT,                    1   ; bit position of the UPPER_SATURATION_FLAG status bit
    .equ NPNZ32_STATUS_LSAT,                    0   ; bit position of the LOWER_SATURATION_FLAG status bit
    
;------------------------------------------------------------------------------
; NPNZ32b_t data structure address offset declarations for data structure addressing
    .equ Status,                              0     ; controller object status word at address-offset = 0
    .equ ptrSourceRegister,                   4     ; parameter group Ports.Source: pointer to source memory address
    .equ SourceNormShift,                     8     ; parameter group Ports.Source: bit-shift scaler of normalization factor
    .equ SourceNormFactor,                    12    ; parameter group Ports.Source: Q31 normalization factor
    .equ SourceOffset,                        16    ; parameter group Ports.Source: value of source input signal/value offset
    .equ ptrAltSourceRegister,                20    ; parameter group Ports.AltSource: pointer to alternate source memory address
    .equ AltSourceNormShift,                  24    ; parameter group Ports.AltSource: bit-shift scaler of normalization factor
    .equ AltSourceNormFactor,                 28    ; parameter group Ports.AltSource: Q31 normalization factor
    .equ AltSourceOffset,                     32    ; parameter group Ports.AltSource: value of alternate source input signal/value offset
    .equ ptrTargetRegister,                   36    ; parameter group Ports.Target: pointer to target memory address
    .equ TargetNormShift,                     40    ; parameter group Ports.Target: bit-shift scaler of normalization factor
    .equ TargetNormFactor,                    44    ; parameter group Ports.Target: Q31 normalization factor
    .equ TargetOffset,                        48    ; parameter group Ports.Target: value of target output signal/value offset
    .equ ptrAltTargetRegister,                52    ; parameter group Ports.AltTarget: pointer to alternate target memory address
    .equ AltTargetNormShift,                  56    ; parameter group Ports.AltTarget: bit-shift scaler of normalization factor
    .equ AltTargetNormFactor,                 60    ; parameter group Ports.AltTarget: Q31 normalization factor
    .equ AltTargetOffset,                     64    ; parameter group Ports.AltTarget: value of alternate target output signal/value offset
    .equ ptrControlReference,                 68    ; parameter group Ports.ConrolReference: pointer to control reference variable/register memory address
    .equ ControlRefNormShift,                 72    ; parameter group Ports.ConrolReference: bit-shift scaler of normalization factor
    .equ ControlRefFactor,                    76    ; parameter group Ports.ConrolReference: Q31 normalization factor
    .equ ControlRefOffset,                    80    ; parameter group Ports.ConrolReference: value of alternate target output signal/value offset
    .equ ptrAltControlReference,              84    ; parameter group Ports.AltConrolReference: pointer to alternate control reference variable/register memory address
    .equ AltControlRefNormShift,              88    ; parameter group Ports.AltConrolReference: bit-shift scaler of normalization factor
    .equ AltControlRefFactor,                 92    ; parameter group Ports.AltConrolReference: Q31 normalization factor
    .equ AltControlRefOffset,                 96    ; parameter group Ports.AltConrolReference: value of alternate target output signal/value offset
    .equ ptrACoefficients,                    100   ; parameter group Filter: pointer to A-coefficients array start address
    .equ ptrBCoefficients,                    104   ; parameter group Filter: pointer to B-coefficients array start address
    .equ ptrControlHistory,                   108   ; parameter group Filter: pointer to control history array start address
    .equ ptrErrorHistory,                     112   ; parameter group Filter: pointer to error history array start address
    .equ ACoefficientsArraySize,              116   ; parameter group Filter: size of the A-coefficients array
    .equ BCoefficientsArraySize,              120   ; parameter group Filter: size of the B-coefficients array
    .equ ControlHistoryArraySize,             124   ; parameter group Filter: size of the control history array
    .equ ErrorHistoryArraySize,               128   ; parameter group Filter: size of the error history array
    .equ EdsDataPage,                         132   ; parameter group Filter: extended data space page index where data arrays are stored
    .equ normPreShift,                        136   ; parameter group Filter: value of input value normalization bit-shift scaler
    .equ normPostShiftA,                      140   ; parameter group Filter: value of A-term normalization bit-shift scaler
    .equ normPostShiftB,                      144   ; parameter group Filter: value of B-term normalization bit-shift scaler
    .equ normPostScaler,                      148   ; parameter group Filter: control loop output normalization factor
    .equ PTermScaler,                         152   ; parameter group Filter: P-Term coefficient scaler
    .equ PTermFactor,                         156   ; parameter group Filter: P-Term coefficient fractional factor
    .equ AgcScaler,                           160   ; parameter group GainControl: bit-shift scaler of Adaptive Gain Control Modulation factor
    .equ AgcFactor,                           164   ; parameter group GainControl: Q31 value of Adaptive Gain Control Modulation factor
    .equ AgcMedian,                           168   ; parameter group GainControl: Q31 value of Adaptive Gain Control Modulation nominal operating point
    .equ ptrAgcObserverFunction,              172   ; parameter group GainControl: function pointer to observer function updating the AGC modulation factor
    .equ MinOutput,                           176   ; parameter group Limits: minimum clamping value of primary control output
    .equ MaxOutput,                           180   ; parameter group Limits: maximum clamping value of primary control output
    .equ AltMinOutput,                        184   ; parameter group Limits: minimum clamping value of alternate control output
    .equ AltMaxOutput,                        188   ; parameter group Limits: maximum clamping value of alternate control output
    .equ MinTargetOffset,                     192   ; parameter group Limits: minimum clamping value of primary control output offset
    .equ MaxTargetOffset,                     196   ; parameter group Limits: maximum clamping value of primary control output offset
    .equ AltMinTargetOffset,                  200   ; parameter group Limits: minimum clamping value of alternate control output offset
    .equ AltMaxTargetOffset,                  204   ; parameter group Limits: maximum clamping value of alternate control output offset
    .equ ptrAdcTriggerARegister,              208   ; parameter group AdcTriggerControl: pointer to ADC trigger A register memory address
    .equ AdcTriggerAOffset,                   212   ; parameter group AdcTriggerControl: value of ADC trigger A offset
    .equ ptrAdcTriggerBRegister,              216   ; parameter group AdcTriggerControl: pointer to ADC trigger B register memory address
    .equ AdcTriggerBOffset,                   220   ; parameter group AdcTriggerControl: value of ADC trigger B offset
    .equ ptrDProvControlInput,                224   ; parameter group DataProviders: pointer to external variable/register the most recent, raw control input will be pushed to
    .equ ptrDProvControlInputComp,            228   ; parameter group DataProviders: pointer to external variable/register the most recent, compensated control input will be pushed to
    .equ ptrDProvControlError,                232   ; parameter group DataProviders: pointer to external variable/register the most recent control error will be pushed to
    .equ ptrDProvControlOutput,               236   ; parameter group DataProviders: pointer to external variable/register the most recent control output will be pushed to
    .equ ptrExtHookStartFunction,             240   ; parameter group ExtensionHooks: pointer to external extension function which will be called by this controller at the beginning after evaluating the enable flag. This function call will be bypassed when the controller is disabled.
    .equ ExtHookStartFunctionParam,           244   ; parameter group ExtensionHooks: 32-bit wide function parameter variable or pointer to a parameter variable or data structure of extension function
    .equ ptrExtHookSourceFunction,            248   ; parameter group ExtensionHooks: pointer to external extension function which will be called by this controller after the most recent controller input has been read and compensated but before the most recent error is calculated.
    .equ ExtHookSourceFunctionParam,          252   ; parameter group ExtensionHooks: 32-bit wide function parameter variable or pointer to a parameter variable or data structure of extension function
    .equ ptrExtHookPreAntiWindupFunction,     256   ; parameter group ExtensionHooks: pointer to external extension function which will be called by this controller after the most recent compensation filter result has been computed and before  anti-windup clamping is applied
    .equ ExtHookPreAntiWindupFunctionParam,   260   ; parameter group ExtensionHooks: 32-bit wide function parameter variable or pointer to a parameter variable or data structure of extension function
    .equ ptrExtHookPreTargetWriteFunction,    264   ; parameter group ExtensionHooks: pointer to external extension function which will be called by this controller before the most recent controller output is written to target, after the value has passed through anti-windup clamping.
    .equ ExtHookPreTargetWriteFunctionParam,  268   ; parameter group ExtensionHooks: 32-bit wide function parameter variable or pointer to a parameter variable or data structure of extension function
    .equ ptrExtHookPreAdcUpdateFunction,      272   ; parameter group ExtensionHooks: pointer to external extension function which will be called by this controller after the most recent controller output is written to target but before the ADC trigger registers have been updated.
    .equ ExtHookPreAdcUpdateFunctionParam,    276   ; parameter group ExtensionHooks: 32-bit wide function parameter variable or pointer to a parameter variable or data structure of extension function
    .equ ptrExtHookPostWritebackFunction,     280   ; parameter group ExtensionHooks: pointer to external extension function which will be called by this controller after the most recent controller output is written to target and after the ADC trigger registers have been updated.
    .equ ExtHookPostWritebackFunctionParam,   284   ; parameter group ExtensionHooks: 32-bit wide function parameter variable or pointer to a parameter variable or data structure of extension function
    .equ ptrExtHookEndOfLoopFunction,         288   ; parameter group ExtensionHooks: pointer to external extension function which will be called by this controller after the compensation loop computation has been completed. This function call will be bypassed when the controller is disabled.
    .equ ExtHookEndOfLoopFunctionParam,       292   ; parameter group ExtensionHooks: 32-bit wide function parameter variable or pointer to a parameter variable or data structure of extension function
    .equ ptrExtHookExitFunction,              296   ; parameter group ExtensionHooks: pointer to external extension function which will be called by this controller after the compensation loop computation has been completed, regardless of the loop execution being bypassed or not
    .equ ExtHookExitFunctionParam,            300   ; parameter group ExtensionHooks: 32-bit wide function parameter variable or pointer to a parameter variable or data structure of extension function
    .equ usrParam0,                           304   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #1 for user-defined, advanced control options
    .equ usrParam1,                           308   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #2 for user-defined, advanced control options
    .equ usrParam2,                           312   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #3 for user-defined, advanced control options
    .equ usrParam3,                           316   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #4 for user-defined, advanced control options
    .equ usrParam4,                           320   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #5 for user-defined, advanced control options
    .equ usrParam5,                           324   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #6 for user-defined, advanced control options
    .equ usrParam6,                           328   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #7 for user-defined, advanced control options
    .equ usrParam7,                           332   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #8 for user-defined, advanced control options
    .equ usrParam8,                           336   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #9 for user-defined, advanced control options
    .equ usrParam9,                           340   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #10 for user-defined, advanced control options
    .equ usrParam10,                          344   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #11 for user-defined, advanced control options
    .equ usrParam11,                          348   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #12 for user-defined, advanced control options
    .equ usrParam12,                          352   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #13 for user-defined, advanced control options
    .equ usrParam13,                          356   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #14 for user-defined, advanced control options
    .equ usrParam14,                          360   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #15 for user-defined, advanced control options
    .equ usrParam15,                          364   ; parameter group Advanced: generic 32-bit wide, user-defined parameter #16 for user-defined, advanced control options
    
;------------------------------------------------------------------------------
;end of include of NPNZ32b_t data structure and global constants