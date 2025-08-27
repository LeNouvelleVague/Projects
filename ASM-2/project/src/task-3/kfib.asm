section .text
global kfib

kfib:
    push ebp ; inceputul functiei
    mov ebp, esp
    


    mov eax, [ebp+8]; n
    mov ebx, [ebp+12]; K
    cmp eax, ebx
    jl caz_zero
    

    je caz_unu
    
    
    push esi
    push edi
    xor esi, esi


    mov edi, 1


fib:
    
    
    cmp edi, ebx; i < k
    jg fin
    


    mov eax, [ebp+8]
    sub eax, edi
    
    push ebx
    push eax
    
    
    
    call kfib; apelul recursiv

    
    add esp, 8
    add esi, eax
    
    
    inc edi; i++
    

    jmp fib

fin:
    mov eax, esi
    

    pop edi
    pop esi
    
    jmp return_end

caz_zero: ; return 0
    xor eax, eax
    jmp return_end

caz_unu: ; eturn 1
    mov eax, 1

return_end:
    pop ebp
    ret