.section .text.crt0, "ax", %progbits
.global __module_start
.hidden __module_start
.type __module_start, %function
__module_start:
    b 1f
    .word __nx_mod0 - __module_start
1:  ret

.section .rodata.mod0, "a", %progbits
.align 2
.global __nx_mod0
.hidden __nx_mod0
__nx_mod0:
    .ascii "MOD0"
    .word _DYNAMIC - __nx_mod0
    .word __bss_start__ - __nx_mod0
    .word __bss_end__ - __nx_mod0
    .word __eh_frame_hdr_start - __nx_mod0
    .word __eh_frame_hdr_end - __nx_mod0
    .word __nx_module_runtime - __nx_mod0

.section .bss.module_runtime, "aw", %nobits
.align 4
.global __nx_module_runtime
.hidden __nx_module_runtime
__nx_module_runtime:
    .space 0x400

.section .text.svc, "ax", %progbits
.global svc_query_memory
.hidden svc_query_memory
.type svc_query_memory, %function
svc_query_memory:
    str x1, [sp, #-16]!
    svc 0x6
    ldr x2, [sp], #16
    str w1, [x2]
    ret
