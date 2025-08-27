%include "../include/io.mac"
extern printf
global check_row
global check_column
global check_box

section .data
    cifre_verif times 10 db 0

section .text

anul:
    push ecx
    push edi
    
    mov ecx, 10 ; cifrele 0-9
    mov edi, cifre_verif
    xor eax, eax
    rep stosb
    pop edi
    pop ecx
    ret

check_row:
    ;; DO NOT MODIFY
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi

    mov esi, [ebp + 8]  ; char* sudoku, pointer to 81-long char array
    mov edx, [ebp + 12] ; int row
    ;; DO NOT MODIFY

    ;; Freestyle starts here
    
    ;arrayul este initializat
    call anul
    mov eax, edx
    imul eax, 9
    mov ebx, eax
    mov ecx, 9
    
vf_row:
    movzx edi, byte [esi + ebx]
    cmp edi, 1 ; este mai mare decat 1
    jl invalid_row
    cmp edi, 9 ; mai mic deca t 9 deci cifra
     jg invalid_row
    
    cmp byte [cifre_verif + edi], 0 ; dublura?
    jne invalid_row
    
    mov byte [cifre_verif + edi], 1 ; mem pt dublura
    inc ebx
    loop vf_row
    
    ;row valiada 
    mov eax, 1
    jmp fin_row
    
invalid_row:
    mov eax, 2
    
    ;; Freestyle ends here
fin_row:
    ;; DO NOT MODIFY
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    leave
    ret
    ;; DO NOT MODIFY

check_column:
    ;; DO NOT MODIFY
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi

    mov esi, [ebp + 8]  ; char* sudoku, pointer to 81-long char array
    mov edx, [ebp + 12] ; int column
    ;; DO NOT MODIFY

    ;; Freestyle starts here

    call anul
    ; push ebx
    mov ebx, edx
    mov ecx, 9
    ;pop
    
verif_col:
    movzx edi, byte [esi + ebx]
    cmp edi, 1
    jl invalid_col
    cmp edi, 9
    jg invalid_col



    cmp byte [cifre_verif + edi], 0
    jne invalid_col

    mov byte [cifre_verif + edi], 1

    add ebx, 9
    loop verif_col
    

    mov eax, 1
    jmp fin_col
    
invalid_col:
    mov eax, 2
    
    ;; Freestyle ends here
fin_col:
    ;; DO NOT MODIFY
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    leave
    ret
    ;; DO NOT MODIFY

check_box:
    ;; DO NOT MODIFY
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi

    mov esi, [ebp + 8]  ; char* sudoku, pointer to 81-long char array
    mov edx, [ebp + 12] ; int box
    ;; DO NOT MODIFY

    ;; Freestyle starts here
    
    ;eax
    call anul

    mov eax, edx ; i patrat
    mov ecx, 3
    xor edx, edx
    ;push
     div ecx
    imul eax, 27
    
    mov ebx, edx
    imul ebx, 3
    add eax, ebx
    


    mov ebx, eax
    
    mov edi, 3
    
loop1: ; linie
    mov ecx, 3
    



loop2:
    movzx edx, byte [esi + ebx]
    cmp edx, 1
    jl patr_invalid
    cmp edx, 9
    jg patr_invalid
    
    cmp byte [cifre_verif + edx], 0
    jne patr_invalid
    
    mov byte [cifre_verif + edx], 1
    
    inc ebx
    dec ecx
    jnz loop2
    
    add ebx, 6
    dec edi
    jnz loop1
    mov eax, 1
    jmp final_patr
    
patr_invalid:
    mov eax, 2
    
    ;; Freestyle ends here
final_patr:
    ;; DO NOT MODIFY
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    leave
    ret
    ;; DO NOT MODIFY