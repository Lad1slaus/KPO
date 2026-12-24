; MASM generates the EBP frame and RET 8 for the two STDCALL arguments.
getmin PROC arrayPtr:PTR SDWORD, elementCount:DWORD
    mov edx, arrayPtr
    mov ecx, elementCount
    mov eax, [edx]
    dec ecx
    jz min_done

min_loop:
    add edx, TYPE SDWORD
    cmp eax, [edx]
    jle min_next
    mov eax, [edx]
min_next:
    dec ecx
    jnz min_loop

min_done:
    ret
getmin ENDP
