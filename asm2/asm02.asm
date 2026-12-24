.586P
.MODEL FLAT, STDCALL
includelib kern21el32.lib
includelib user32.lib

ExitProcess PROTO : DWORD
MessageBoxA PROTO : DWORD, : DWORD, : DWORD, : DWORD

.STACK 4096

.CONST

.DATA
MB_OK EQU 0
STR1  DB "asm02", 0                     
STR2  DB "Результат сложения = "        
RES   DB ?, 0                           
HW    DD ?

A     DD 3                              
B     DD 4
SUM   DD ?                              

.CODE

main PROC
START:
    MOV  EAX, A             
    ADD  EAX, B             
    MOV  SUM, EAX           

    ADD  AL, '0'            
    MOV  RES, AL            

    PUSH MB_OK
    PUSH OFFSET STR1
    PUSH OFFSET STR2
    PUSH HW
    CALL MessageBoxA

    PUSH 0
    CALL ExitProcess
main ENDP

END main