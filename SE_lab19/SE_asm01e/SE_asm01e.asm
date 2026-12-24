
.586
.model flat, stdcall
option casemap:none

includelib kernel32.lib
includelib libucrt.lib

getmin PROTO STDCALL :DWORD, :DWORD
getmax PROTO STDCALL :DWORD, :DWORD

GetStdHandle  PROTO :DWORD
WriteConsoleA PROTO :DWORD, :DWORD, :DWORD, :DWORD, :DWORD
ExitProcess   PROTO :DWORD

STD_OUTPUT_HANDLE EQU -11

.STACK 4096

.DATA
    massiv  SDWORD 15, -3, 42, 7, -20, 0, 99, 8, -17, 56
    nCount  DWORD  LENGTHOF massiv

    szMsg   DB "getmax + getmin = ", 0
    crlf    DB 13, 10
    hOut    DWORD  ?
    written DWORD  ?
    numbuf  DB 16 DUP (0)

.CODE

WriteStr PROC
    push 0                   
    push OFFSET written    
    push ecx                  
    push esi                 
    push hOut                 
    call WriteConsoleA
    ret
WriteStr ENDP

WriteCrlf PROC
    mov  esi, OFFSET crlf
    mov  ecx, 2
    call WriteStr
    ret
WriteCrlf ENDP

PrintInt PROC USES eax ebx ecx edx esi edi
    lea  edi, numbuf + 15
    mov  byte ptr [edi], 0
    mov  ebx, 10
    xor  ecx, ecx
    test eax, eax
    jns  pi_convert
    neg  eax
    mov  ecx, 1
pi_convert:
pi_loop:
    xor  edx, edx
    div  ebx
    add  dl, 30h
    dec  edi
    mov  [edi], dl
    test eax, eax
    jnz  pi_loop
    test ecx, ecx
    jz   pi_output
    dec  edi
    mov  byte ptr [edi], "-"
pi_output:
    mov  esi, edi
    lea  ecx, numbuf + 15
    sub  ecx, edi
    call WriteStr
    ret
PrintInt ENDP


main PROC
    INVOKE GetStdHandle, STD_OUTPUT_HANDLE
    mov  hOut, eax
    INVOKE getmin, OFFSET massiv, nCount
    mov  ebx, eax          
    INVOKE getmax, OFFSET massiv, nCount
    add  ebx, eax         

    mov  esi, OFFSET szMsg
    mov  ecx, SIZEOF szMsg - 1
    call WriteStr

    mov  eax, ebx
    call PrintInt
    call WriteCrlf

    INVOKE ExitProcess, 0
main ENDP

END main
