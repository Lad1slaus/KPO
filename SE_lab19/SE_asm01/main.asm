.586
.model flat, stdcall
includelib kernel32.lib

ExitProcess PROTO :DWORD

.stack 4096

.data
numbers SDWORD 12, -23456, 7, 12345, -4, 0, 19, 3, -5, 27
minimum SDWORD ?

.code
OPTION PROC:PRIVATE
include getmin.inc

main PROC PUBLIC
    push LENGTHOF numbers
    push OFFSET numbers
    call getmin
    mov minimum, eax

    push 0
    call ExitProcess
main ENDP
END main
