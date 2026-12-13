.section .text.vthunk, "ax", %progbits

.global dk_vt_thunk_58
.hidden dk_vt_thunk_58
.type dk_vt_thunk_58, %function
dk_vt_thunk_58:
    adrp x16, g_dk_seen
    str  x0, [x16, :lo12:g_dk_seen]
    adrp x16, g_dk_calls
    ldr  x17, [x16, :lo12:g_dk_calls]
    add  x17, x17, #1
    str  x17, [x16, :lo12:g_dk_calls]
    b    dk_movement_hook

.global dk_vt_thunk_60
.hidden dk_vt_thunk_60
.type dk_vt_thunk_60, %function
dk_vt_thunk_60:
    adrp x16, g_dk_seen
    str  x0, [x16, :lo12:g_dk_seen]
    adrp x16, g_dk_calls
    ldr  x17, [x16, :lo12:g_dk_calls]
    add  x17, x17, #1
    str  x17, [x16, :lo12:g_dk_calls]
    b    dk_calcanim_hook

.global model_vt_thunk_60
.hidden model_vt_thunk_60
.type model_vt_thunk_60, %function
model_vt_thunk_60:
    b    model_calcanim_hook
