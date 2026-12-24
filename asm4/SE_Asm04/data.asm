.586P
.MODEL FLAT, STDCALL
includelib kernel32.lib

ExitProcess PROTO : DWORD

.STACK 4096

.CONST

.DATA
BOOL_T      BYTE    03h
BOOL_V      BYTE    0
SHORT_T     BYTE    04h
SHORT_V     SWORD   4231

.CODE

main PROC
START:
        push 0
        call ExitProcess
main ENDP

end main
