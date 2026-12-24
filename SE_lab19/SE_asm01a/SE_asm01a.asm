.586
.model flat, stdcall
option casemap:none

.CODE
getmin PROC USES ebx ecx esi, pArray:DWORD, count:DWORD
    mov  esi, pArray
    mov  ecx, count
    mov  eax, [esi]
    dec  ecx
    jz   gm_done
gm_loop:
    add  esi, 4
    mov  ebx, [esi]
    cmp  ebx, eax
    jge  gm_next
    mov  eax, ebx
gm_next:
    dec  ecx
    jnz  gm_loop
gm_done:
    ret
getmin ENDP

getmax PROC USES ebx ecx esi, pArray:DWORD, count:DWORD
    mov  esi, pArray
    mov  ecx, count
    mov  eax, [esi]
    dec  ecx
    jz   gx_done
gx_loop:
    add  esi, 4
    mov  ebx, [esi]
    cmp  ebx, eax
    jle  gx_next
    mov  eax, ebx
gx_next:
    dec  ecx
    jnz  gx_loop
gx_done:
    ret
getmax ENDP

END
