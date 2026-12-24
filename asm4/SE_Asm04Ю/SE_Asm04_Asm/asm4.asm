.586P
.MODEL FLAT, STDCALL
includelib kernel32.lib

ExitProcess PROTO : DWORD

.STACK 4096

.DATA
; план памяти с метаинформацией: <тип><значение>
boolType  BYTE  03h          ; тип: bool
boolVal   BYTE  1            ; значение bool
int16Type BYTE  04h          ; тип: целочисленный литерал, 2 байта
int16Val  SWORD 1234          ; значение литерала

.CODE

main PROC
START:
    movzx EAX, boolType     ; EAX = тип bool
    movzx EBX, boolVal      ; EBX = значение bool
    movzx ECX, int16Type    ; ECX = тип литерала
    movsx EDX, int16Val     ; EDX = значение литерала (со знаком)

    push 0
    call ExitProcess
main ENDP

END main
