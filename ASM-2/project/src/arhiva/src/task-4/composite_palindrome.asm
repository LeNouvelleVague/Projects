section .text
global check_palindrome
global composite_palindrome

check_palindrome:
    ; create a new stack frame
    enter 0, 0
    xor eax, eax

    push ebx
    push edi
    push esi


    mov edx, [ebp + 8]; pointer
    mov eax, [ebp + 12]; n

    xor ecx, ecx
    dec eax ; 0 -> n-1
    loop:
        cmp ecx, eax
        jge return_1

        mov bl, [edx + ecx]
        cmp bl, [edx + eax]
        jne return_0

        dec eax
        inc ecx
        jmp loop



return_0: 
    xor eax, eax
    jmp fin


return_1:
    mov eax, 1
    jmp fin
fin:


    pop esi
    pop edi
    pop ebx

    leave
    ret

composite_palindrome:
    ; create a new stack frame
    enter 0, 0
    xor eax, eax
    leave
    ret

