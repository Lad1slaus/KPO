.586P
.MODEL FLAT, STDCALL
includelib kernel32.lib
includelib user32.lib

ExitProcess PROTO :DWORD
MessageBoxA PROTO :DWORD, :DWORD, :DWORD, :DWORD

.STACK 4096

.DATA
a        DWORD 3                          ; числа без знака
b        DWORD 4
msgTitle BYTE  "asm02", 0
msg      BYTE  "Результат сложения = "
digit    BYTE  ?, 0                     

.CODE
main PROC
    mov  eax, a            
    add  eax, b            
    add  al, '0'           
    mov  digit, al         

    push 0                 
    push OFFSET msgTitle   
    push OFFSET msg        
    push 0                 
    call MessageBoxA

    push 0
    call ExitProcess
main ENDP
END main