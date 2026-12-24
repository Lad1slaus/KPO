.586P ;процессор
.MODEL FLAT, STDCALL ;модель памяти и вызовы
includelib kernel32.lib

ExitProcess PROTO : DWORD
MessageBoxA PROTO : DWORD, : DWORD, : DWORD, : DWORD

.STACK 4096 ;стек

.CONST ;константы

.DATA ;данные
MB_OK EQU 0
STR1 DB "Моя первая программа", 0
STR2 DB "Привет всем!", 0
HW DD ?

.CODE ;код

main PROC
START: ;метка
    INVOKE MessageBoxA, HW, OFFSET STR2, OFFSET STR1, MB_OK

    push -1 ;код возврата
    call ExitProcess
main ENDP

end main
