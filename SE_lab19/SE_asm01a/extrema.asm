.586
.model flat, stdcall

PUBLIC getmin
PUBLIC getmax

.code
include getmin.inc

getmax PROC arrayPtr:PTR SDWORD, elementCount:DWORD
    mov edx, arrayPtr
    mov ecx, elementCount
    mov eax, [edx]
    dec ecx
    jz max_done

max_loop:
    add edx, TYPE SDWORD
    cmp eax, [edx]
    jge max_next
    mov eax, [edx]
max_next:
    dec ecx
    jnz max_loop

max_done:
    ret
getmax ENDP
END
