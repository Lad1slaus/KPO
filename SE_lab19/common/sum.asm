; Entry point for SE_asm01b and SE_asm01e. The project reference selects the library.
.586
.model flat, stdcall
includelib kernel32.lib

ExitProcess PROTO :DWORD
GetStdHandle PROTO :DWORD
WriteFile PROTO :DWORD, :PTR BYTE, :DWORD, :PTR DWORD, :DWORD
getmin PROTO :PTR SDWORD, :DWORD
getmax PROTO :PTR SDWORD, :DWORD

.stack 4096

STD_OUTPUT_HANDLE EQU -11

.data
numbers SDWORD 12, -23456, 7, 12345, -4, 0, 19, 3, -5, 27
minimum SDWORD ?
bytesWritten DWORD ?
message BYTE "getmax + getmin = "
numberText BYTE 13 DUP (?)  ; sign, up to 10 digits, CR and LF

.code
main PROC
    push LENGTHOF numbers
    push OFFSET numbers
    call getmin
    mov minimum, eax

    push LENGTHOF numbers
    push OFFSET numbers
    call getmax

    ; Sign-extend both extrema before summing into EDX:EAX.
    cdq
    mov ecx, eax
    mov ebx, edx
    mov eax, minimum
    cdq
    add eax, ecx
    adc edx, ebx

    ; The sign and decimal digits have the same bytes in ASCII and Windows-1251.
    mov edi, OFFSET numberText
    test edx, edx
    jns magnitude_ready
    mov BYTE PTR [edi], '-'
    inc edi
    neg eax
    adc edx, 0
    neg edx

magnitude_ready:
    xor ecx, ecx
    mov ebx, 10
extract_digit:
    div ebx
    push edx
    inc ecx
    xor edx, edx
    test eax, eax
    jnz extract_digit

write_digit:
    pop eax
    add al, '0'
    mov [edi], al
    inc edi
    loop write_digit

    mov BYTE PTR [edi], 13
    mov BYTE PTR [edi + 1], 10
    add edi, 2
    sub edi, OFFSET message

    push STD_OUTPUT_HANDLE
    call GetStdHandle
    push 0
    push OFFSET bytesWritten
    push edi
    push OFFSET message
    push eax
    call WriteFile

    xor ecx, ecx
    test eax, eax
    setz cl
    push ecx
    call ExitProcess
main ENDP
END main
