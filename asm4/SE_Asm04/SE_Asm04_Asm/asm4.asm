.586P
.MODEL FLAT, STDCALL
includelib kernel32.lib

ExitProcess PROTO : DWORD

.STACK 4096

.DATA
boolType  BYTE  03h
boolVal   BYTE  1
int16Type BYTE  04h
int16Val  SWORD 1234

.CODE

main PROC
START:
    movzx EAX, boolType
    movzx EBX, boolVal
    movzx ECX, int16Type
    movsx EDX, int16Val

    push 0
    call ExitProcess
main ENDP

END main