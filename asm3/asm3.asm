.586P
.MODEL FLAT, STDCALL
includelib kernel32.lib

ExitProcess PROTO : DWORD

.STACK 4096

.DATA
myBytes   BYTE  10h, 20h, 30h, 40h
myWords   WORD  8Ah, 3Bh, 44h, 5Fh, 99h
myDoubles DWORD 1, 2, 3, 4, 5, 6
myPointer DWORD myDoubles

arr    SDWORD 5, -3, 8, 0, 2, 10, -1

.CODE

main PROC
START:
   
    mov  EBX, myPointer      
    mov  EAX, [EBX + 8]      
    mov  EDX, [EBX]          

    mov  EAX, 0
    mov  EBX, 1
    mov  ESI, OFFSET arr
    mov  ECX, 7

CYCLE:
    add  EAX, [ESI]
    cmp  DWORD PTR [ESI], 0
    jne  NEXT
    mov  EBX, 0
NEXT:
    add  ESI, 4
    loop CYCLE

    push 0
    call ExitProcess
main ENDP

END main