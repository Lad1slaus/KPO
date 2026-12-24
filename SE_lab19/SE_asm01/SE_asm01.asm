
.586
.model flat, stdcall
option casemap:none

includelib kernel32.lib

ExitProcess PROTO :DWORD

.STACK 4096

.DATA
    massiv  SDWORD 15, -3, 42, 7, -20, 0, 99, 8, -17, 56
    nCount  DWORD  LENGTHOF massiv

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

main PROC
    INVOKE getmin, OFFSET massiv, nCount    

    INVOKE ExitProcess, 0
main ENDP

END main
