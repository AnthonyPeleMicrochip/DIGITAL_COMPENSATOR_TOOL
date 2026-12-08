; **********************************************************************************
;  6P6Z Control Library File
; **********************************************************************************
    
;------------------------------------------------------------------------------
;file start
    .nolist                                         ; (no external dependencies)
    .list                                           ; list of all external dependencies
    
;------------------------------------------------------------------------------
;local inclusions.
    .section .data                                  ; place constant data in the data section
    
;------------------------------------------------------------------------------
;include NPNZ32b_t data structure and global constants.
    .include "npnz32b.inc"                          ; include NPNZ32b_t object data structure value offsets and status flag labels
    
;------------------------------------------------------------------------------
;source code section.
    .section .text                                  ; place code in the text section
    
;------------------------------------------------------------------------------
; Global function declaration
; This function calls the z-domain controller processing the latest data point input
;------------------------------------------------------------------------------

    .global _comp_name_in_json_Update                           ; provide global scope to routine
    _comp_name_in_json_Update:                                  ; local function label
    
    btst.lz [w0], #NPNZ32_STATUS_ENABLED            ; Check if bit #15 is set, skip next instruction if it is
    bra z, COMP_NAME_IN_JSON_EXIT
    
;------------------------------------------------------------------------------
; Setup pointers to A-Term data arrays
    mov.l [w0 + #ptrACoefficients], w4              ; load pointer to first index of A coefficients array
    
;------------------------------------------------------------------------------
; Load pointer to first element of control history array
    mov.l [w0 + #ptrControlHistory], w6             ; load pointer address into working register
    
;------------------------------------------------------------------------------
; Compute compensation filter term
    clr a                                           ; clear accumulator A and prefetch first operands
    mac.l [w4]+=4, [w6]+=4, a                       ; multiply control output (n-1) from the delay line with coefficient A1
    mac.l [w4]+=4, [w6]+=4, a                       ; multiply control output (n-2) from the delay line with coefficient A2
    mac.l [w4]+=4, [w6]+=4, a                       ; multiply control output (n-3) from the delay line with coefficient A3
    mac.l [w4]+=4, [w6]+=4, a                       ; multiply control output (n-4) from the delay line with coefficient A4
    mac.l [w4]+=4, [w6]+=4, a                       ; multiply control output (n-5) from the delay line with coefficient A5
    mac.l [w4]+=4, [w6]+=4, a                       ; multiply control output (n-6) from the delay line with coefficient A6
    
; Backward normalization of recent result
    mov.l [w0 + #normPostShiftA], w6                ; load A-coefficients post bit-shift scaler value into working register
    sftac.l a, w6                                   ; shift accumulator A by number of bits loaded in working register

;------------------------------------------------------------------------------
; Setup pointer to first element of error history array
    mov.l [w0 + #ptrErrorHistory], w6               ; load pointer address into working register
    
;------------------------------------------------------------------------------
; Update error history (move error one tick down the delay line)
    mov.l [w6 + #20], w5                            ; move entry (n-6) into buffer
    mov.l w5, [w6 + #24]                            ; move buffered value one tick down the delay line
    mov.l [w6 + #16], w5                            ; move entry (n-5) into buffer
    mov.l w5, [w6 + #20]                            ; move buffered value one tick down the delay line
    mov.l [w6 + #12], w5                            ; move entry (n-4) into buffer
    mov.l w5, [w6 + #16]                            ; move buffered value one tick down the delay line
    mov.l [w6 + #8], w5                             ; move entry (n-3) into buffer
    mov.l w5, [w6 + #12]                            ; move buffered value one tick down the delay line
    mov.l [w6 + #4], w5                             ; move entry (n-2) into buffer
    mov.l w5, [w6 + #8]                             ; move buffered value one tick down the delay line
    mov.l [w6 + #0], w5                             ; move entry (n-1) into buffer
    mov.l w5, [w6 + #4]                             ; move buffered value one tick down the delay line
    
;------------------------------------------------------------------------------
; Read data from input source
    mov.l [w0 + #ptrSourceRegister], w2             ; load pointer to input source register
    mov.l [w2], w1                                  ; move value from input source into working register
    
;------------------------------------------------------------------------------
; Load reference and calculate error input to transfer function
    mov.l [w0 + #ptrControlReference], w2           ; move pointer to control reference into working register
    mov.l [w2], w3                                  ; move pointer to control reference into working register
    subr.l w1, w3, w1                               ; calculate error (=reference - input)
    mov.l [w0 + #normPreShift], w2                  ; move error input scaler into working register
    sl.l w1, w2, w1                                 ; normalize error result to fractional number format
    mov.l w1, [w6]                                  ; add most recent error input to history array
    
;------------------------------------------------------------------------------
; Setup pointers to B-Term data arrays
    mov.l [w0 + #ptrBCoefficients], w4              ; load pointer to first index of B coefficients array
    
;------------------------------------------------------------------------------
; Compute B-Term of the compensation filter
    clr b                                           ; clear accumulator B and prefetch first operands
    mac.l [w4]+=4, [w6]+=4, b                       ; multiply & accumulate error input (n-6) from the delay line with coefficient B6 and prefetch next operands
    mac.l [w4]+=4, [w6]+=4, b                       ; multiply & accumulate error input (n-5) from the delay line with coefficient B5 and prefetch next operands
    mac.l [w4]+=4, [w6]+=4, b                       ; multiply & accumulate error input (n-4) from the delay line with coefficient B4 and prefetch next operands
    mac.l [w4]+=4, [w6]+=4, b                       ; multiply & accumulate error input (n-3) from the delay line with coefficient B3 and prefetch next operands
    mac.l [w4]+=4, [w6]+=4, b                       ; multiply & accumulate error input (n-2) from the delay line with coefficient B2 and prefetch next operands
    mac.l [w4]+=4, [w6]+=4, b                       ; multiply & accumulate error input (n-1) from the delay line with coefficient B1 and prefetch next operands
    mac.l [w4], [w6], b                             ; multiply & accumulate error input (n-0) from the delay line with coefficient B0 and prefetch next operands
    
;------------------------------------------------------------------------------
; Backward normalization of recent result
    mov.l [w0 + #normPostShiftB], w6                ; load B-coefficients post bit-shift scaler value into working register
    sftac.l b, w6                                   ; shift accumulator A by number of bits loaded in working register

;------------------------------------------------------------------------------
; Add accumulators finalizing LDE computation
    add a                                           ; add accumulator b to accumulator a
    
    mov.l [w0 + #normPostScaler], w6                ; load B-coefficients post bit-shift scaler value into working register
    sftac.l a, w6                                   ; shift accumulator A by number of bits loaded in working register
    
    sacr.l a, w4                                    ; store most recent accumulator result in working register
    
;------------------------------------------------------------------------------
; Controller Anti-Windup (control output value clamping)
     
; Check for lower limit violation
    mov.l [w0 + #MaxOutput], w5                     ; load lower limit value
    mov.l [w0 + #MinOutput], w6                     ; load lower limit value
    flim.l w5, w4                                   ; compare values and skip next instruction if control output is within operating range (control output > lower limit)
    
;------------------------------------------------------------------------------
; Write control output value to target
    mov.l [w0 + #ptrTargetRegister], w8             ; capture pointer to target in working register
    mov.l w4, [w8]                                  ; move control output to target address
    
;------------------------------------------------------------------------------
; Load pointer to first element of control history array
    mov.l [w0 + #ptrControlHistory], w6             ; load pointer address into working register
    
;------------------------------------------------------------------------------
; Update control output history (move entries one tick down the delay line)
    mov.l [w6 + #16], w5                            ; move entry (n-5) one tick down the delay line
    mov.l w5, [w6 + #20]                            ; 
    mov.l [w6 + #12], w5                            ; move entry (n-4) one tick down the delay line
    mov.l w5, [w6 + #16]                            ; 
    mov.l [w6 + #8], w5                             ; move entry (n-3) one tick down the delay line
    mov.l w5, [w6 + #12]                            ; 
    mov.l [w6 + #4], w5                             ; move entry (n-2) one tick down the delay line
    mov.l w5, [w6 + #8]                             ; 
    mov.l [w6 + #0], w5                             ; move entry (n-1) one tick down the delay line
    mov.l w5, [w6 + #4]                             ; 
    mov.l w4, [w6 + #0]                             ; add latest control output to history

COMP_NAME_IN_JSON_BYPASS:    
    mov.l [w0 + #ptrSourceRegister], w2             ; load pointer to input source register
    mov.l [w2], w1                                  ; move value from input source into working register
    
COMP_NAME_IN_JSON_EXIT:
;------------------------------------------------------------------------------
; End of routine
    return                                          ; end of function; return to caller
    
;------------------------------------------------------------------------------

    
;------------------------------------------------------------------------------
; Global function declaration comp_name_in_json_Reset
; This function clears control and error history delay line arrays 
;------------------------------------------------------------------------------

    .global _comp_name_in_json_Reset                            ; provide global scope to routine
    _comp_name_in_json_Reset:                                   ; local function label
    
;------------------------------------------------------------------------------
; Save working registers
    push w0                                         ; save shadowed working registers WREG0
    
;------------------------------------------------------------------------------
; Clear control history array
    mov [w0 + #ptrControlHistory], w0               ; set pointer to the base address of control history array
    clr.l [w0++]                                    ; clear next address of control history array
    clr.l [w0++]                                    ; clear next address of control history array
    clr.l [w0++]                                    ; clear next address of control history array
    clr.l [w0++]                                    ; clear next address of control history array
    clr.l [w0++]                                    ; clear next address of control history array
    clr.l [w0++]                                    ; clear last address of control history array
    clr.l [w0++]                                    ; clear next address of error history array
    clr.l [w0++]                                    ; clear next address of error history array
    clr.l [w0++]                                    ; clear next address of error history array
    clr.l [w0++]                                    ; clear next address of error history array
    clr.l [w0++]                                    ; clear next address of error history array
    clr.l [w0++]                                    ; clear next address of error history array
    clr.l [w0]                                      ; clear last address of error history array
    
;------------------------------------------------------------------------------
; Restore working registers in reverse order
    pop w0                                          ; restore shadowed working registers WREG0
    
;------------------------------------------------------------------------------
; End of routine
    return                                          ; end of function; return to caller
    
;------------------------------------------------------------------------------

    
;------------------------------------------------------------------------------
; Global function declaration comp_name_in_json_ResetControlHistory
; This function clears the control history delay line array
;------------------------------------------------------------------------------

    .global _comp_name_in_json_ResetControlHistory              ; provide global scope to routine
    _comp_name_in_json_ResetControlHistory:                     ; local function label
    
;------------------------------------------------------------------------------
; Save working registers
    push w0                                         ; save shadowed working registers WREG0
    push w1                                         ; save shadowed working registers WREG1
    
;------------------------------------------------------------------------------
; Clear control history array
    mov [w0 + #ptrControlHistory], w0               ; set pointer to the base address of control history array
    clr [w0++]                                      ; clear next address of control history array
    clr [w0++]                                      ; clear next address of control history array
    clr [w0++]                                      ; clear next address of control history array
    clr [w0++]                                      ; clear next address of control history array
    clr [w0++]                                      ; clear next address of control history array
    clr [w0]                                        ; clear last address of control history array
    
;------------------------------------------------------------------------------
; Restore working registers in reverse order
    pop w1                                          ; restore shadowed working registers WREG1
    pop w0                                          ; restore shadowed working registers WREG0
    
;------------------------------------------------------------------------------
; End of routine
    return                                          ; end of function; return to caller
    
;------------------------------------------------------------------------------

    
;------------------------------------------------------------------------------
; Global function declaration comp_name_in_json_ResetErrorHistory
; This function clears the error history delay line array
;------------------------------------------------------------------------------

    .global _comp_name_in_json_ResetErrorHistory                ; provide global scope to routine
    _comp_name_in_json_ResetErrorHistory:                       ; local function label
    
;------------------------------------------------------------------------------
; Save working registers
    push w0                                         ; save shadowed working registers WREG0
    push w1                                         ; save shadowed working registers WREG1
    
;------------------------------------------------------------------------------
; Clear error history array
    mov [w0 + #ptrErrorHistory], w0                 ; set pointer to the base address of error history array
    clr [w0++]                                      ; clear next address of error history array
    clr [w0++]                                      ; clear next address of error history array
    clr [w0++]                                      ; clear next address of error history array
    clr [w0++]                                      ; clear next address of error history array
    clr [w0++]                                      ; clear next address of error history array
    clr [w0++]                                      ; clear next address of error history array
    clr [w0]                                        ; clear last address of error history array
    
;------------------------------------------------------------------------------
; Restore working registers in reverse order
    pop w1                                          ; restore shadowed working registers WREG1
    pop w0                                          ; restore shadowed working registers WREG0
    
;------------------------------------------------------------------------------
; End of routine
    return                                          ; end of function; return to caller
    
;------------------------------------------------------------------------------

    
;------------------------------------------------------------------------------
; Global function declaration comp_name_in_json_Precharge
; This function loads user-defined default values into control and error histories
;------------------------------------------------------------------------------

    .global _comp_name_in_json_Precharge                        ; provide global scope to routine
    _comp_name_in_json_Precharge:                               ; local function label
    
;------------------------------------------------------------------------------
; Save working registers
    push w0                                         ; save shadowed working registers WREG0
    push w1                                         ; save shadowed working registers WREG1
    
;------------------------------------------------------------------------------
; Charge control history array with defined value
    mov  [w0 + #ptrControlHistory], w0              ; set pointer to the base address of control history array
    mov w2, [w0++]                                  ; load user value into next address of control history array
    mov w2, [w0++]                                  ; load user value into next address of control history array
    mov w2, [w0++]                                  ; load user value into next address of control history array
    mov w2, [w0++]                                  ; load user value into next address of control history array
    mov w2, [w0++]                                  ; load user value into next address of control history array
    mov w2, [w0]                                    ; Load user value into last address of control history array
    mov w1, [w0++]                                  ; Load user value into next address of error history array
    mov w1, [w0++]                                  ; Load user value into next address of error history array
    mov w1, [w0++]                                  ; Load user value into next address of error history array
    mov w1, [w0++]                                  ; Load user value into next address of error history array
    mov w1, [w0++]                                  ; Load user value into next address of error history array
    mov w1, [w0++]                                  ; Load user value into next address of error history array
    mov w1, [w0]                                    ; load user value into last address of error history array
    
;------------------------------------------------------------------------------
; Restore working registers in reverse order
    pop w1                                          ; restore shadowed working registers WREG1
    pop w0                                          ; restore shadowed working registers WREG0
    
;------------------------------------------------------------------------------
; End of routine
    return                                          ; end of function; return to caller
    
;------------------------------------------------------------------------------

    
;------------------------------------------------------------------------------
; Global function declaration comp_name_in_json_PrechargeControlHistory
; This function loads user-defined default values into the control history delay line array
;------------------------------------------------------------------------------

    .global _comp_name_in_json_PrechargeControlHistory          ; provide global scope to routine
    _comp_name_in_json_PrechargeControlHistory:                 ; local function label
    
;------------------------------------------------------------------------------
; Save working registers
    push w0                                         ; save shadowed working registers WREG0
    push w1                                         ; save shadowed working registers WREG1
    
;------------------------------------------------------------------------------
; Charge control history array with defined value
    mov  [w0 + #ptrControlHistory], w0              ; set pointer to the base address of control history array
    mov w1, [w0++]                                  ; load user value into next address of control history array
    mov w1, [w0++]                                  ; load user value into next address of control history array
    mov w1, [w0++]                                  ; load user value into next address of control history array
    mov w1, [w0++]                                  ; load user value into next address of control history array
    mov w1, [w0++]                                  ; load user value into next address of control history array
    mov w1, [w0]                                    ; Load user value into last address of control history array
    
;------------------------------------------------------------------------------
; Restore working registers in reverse order
    pop w1                                          ; restore shadowed working registers WREG1
    pop w0                                          ; restore shadowed working registers WREG0
    
;------------------------------------------------------------------------------
; End of routine
    return                                          ; end of function; return to caller
    
;------------------------------------------------------------------------------

    
;------------------------------------------------------------------------------
; Global function declaration comp_name_in_json_PrechargeErrorHistory
; This function loads user-defined default values into the error history delay line array
;------------------------------------------------------------------------------

    .global _comp_name_in_json_PrechargeErrorHistory            ; provide global scope to routine
    _comp_name_in_json_PrechargeErrorHistory:                   ; local function label
    
;------------------------------------------------------------------------------
; Save working registers
    push w0                                         ; save shadowed working registers (WREG0, WREG1, WREG2, WREG3)
    push w1                                         ; save shadowed working registers (WREG0, WREG1, WREG2, WREG3)
    
;------------------------------------------------------------------------------
; Charge error history array with defined value
    mov  [w0 + #ptrErrorHistory], w0                ; set pointer to the base address of error history array
    mov w1, [w0++]                                  ; load user value into next address of error history array
    mov w1, [w0++]                                  ; load user value into next address of error history array
    mov w1, [w0++]                                  ; load user value into next address of error history array
    mov w1, [w0++]                                  ; load user value into next address of error history array
    mov w1, [w0++]                                  ; load user value into next address of error history array
    mov w1, [w0++]                                  ; load user value into next address of error history array
    mov w1, [w0]                                    ; Load user value into last address of error history array
    
;------------------------------------------------------------------------------
; Restore working registers in reverse order
    pop w1                                          ; restore shadowed working registers (WREG3, WREG2, WREG1, WREG0)
    pop w0                                          ; restore shadowed working registers (WREG3, WREG2, WREG1, WREG0)
    
;------------------------------------------------------------------------------
; End of routine
    return                                          ; end of function; return to caller
    
;------------------------------------------------------------------------------
    
;------------------------------------------------------------------------------
; Global function declaration comp_name_in_json_PTermUpdate
; This function executes a P-Term based control loop used for plant measurements only.
; THIS LOOP IS NOT SUITED FOR STABLE OPERATION
;------------------------------------------------------------------------------

    .global _comp_name_in_json_PTermUpdate              ; provide global scope to routine
    _comp_name_in_json_PTermUpdate:                     ; local function label
    
;------------------------------------------------------------------------------
; Check status word for Enable/Disable flag and bypass computation when disabled
    btst.lz [w0], #NPNZ32_STATUS_ENABLED            ; Check if bit #15 is set, skip next instruction if it is
    bra z, COMP_NAME_IN_JSON_PTERM_LOOP_BYPASS
    
;------------------------------------------------------------------------------
; Read data from input source
    mov.l [w0 + #ptrSourceRegister], w2       ; load pointer to input source register
    mov.l [w2], w1                            ; move value from input source into working register
    
;------------------------------------------------------------------------------
; Load reference and calculate error input to transfer function
    mov.l [w0 + #ptrControlReference], w2           ; move pointer to control reference into working register
    mov.l [w2], w3                                  ; move pointer to control reference into working register
    subr.l w1, w3, w1                               ; calculate error (=reference - input)
    mov.l [w0 + #normPreShift], w2                  ; move error input scaler into working register
    sl.l w1, w2, w1                                 ; normalize error result to fractional number format   
    
;------------------------------------------------------------------------------
; Load P-gain factor from data structure
    mov.l [w0 + #PTermFactor], w6             ; move P-coefficient fractional into working register
    mov.l [w0 + #PTermScaler], w2             ; move P-coefficient scaler into working register
    mov.l w1, w4                              ; move error to MPY working register
    ; calculate P-control result
    mpy.l w4, w6, a                            ; multiply most recent error with P-coefficient
    sftac.l a, w2                             ; shift accumulator to post-scale floating number
    sacr.l a, w4                              ; store accumulator result to working register
    
;------------------------------------------------------------------------------
; Controller Anti-Windup (control output value clamping)
; Check for lower limit violation
    mov.l [w0 + #MaxOutput], w5                     ; load lower limit value
    mov.l [w0 + #MinOutput], w6                     ; load lower limit value
    flim.l w5, w4                                   ; compare values and skip next instruction if control output is within operating range (control output > lower limit)
    
;------------------------------------------------------------------------------
; Write control output value to target
    mov.l [w0 + #ptrTargetRegister], w8             ; capture pointer to target in working register
    mov.l w4, [w8]                                  ; move control output to target address
 
COMP_NAME_IN_JSON_PTERM_LOOP_BYPASS:    
    mov.l [w0 + #ptrSourceRegister], w2             ; load pointer to input source register
    mov.l [w2], w1                                  ; move value from input source into working register
    
COMP_NAME_IN_JSON_PTERM_LOOP_EXIT:    
;------------------------------------------------------------------------------
; End of routine
    return                                  ; end of function; return to caller
    
;------------------------------------------------------------------------------

    
;------------------------------------------------------------------------------
; End of file
    .end                                            ; end of file comp_name_in_json_asm.s
    
;------------------------------------------------------------------------------
