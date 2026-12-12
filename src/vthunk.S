.section .text.vthunk, "ax", %progbits

.macro DK_THUNK slot
.global dk_vt_thunk_\slot
.hidden dk_vt_thunk_\slot
.type dk_vt_thunk_\slot, %function
dk_vt_thunk_\slot:
    adrp x16, g_dk_seen
    str  x0, [x16, :lo12:g_dk_seen]
    adrp x16, g_dk_calls
    ldr  x17, [x16, :lo12:g_dk_calls]
    add  x17, x17, #1
    str  x17, [x16, :lo12:g_dk_calls]
    adrp x16, g_dk_orig_\slot
    ldr  x16, [x16, :lo12:g_dk_orig_\slot]
    br   x16
.endm

DK_THUNK 58
DK_THUNK 60
