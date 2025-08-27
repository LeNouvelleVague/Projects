section .text
global sort
global get_words
extern qsort
extern strlen
extern strcpy
extern malloc

comp:
    push ebp

    mov ebp, esp
    push ebx


    push esi
    push edi
    

;//////////

    mov esi, [ebp+8]; ptr 1
    mov edi, [ebp+12];ptr2
    mov esi, [esi]; string 1
    mov edi, [edi] ; string 2
    

    
    push esi

    call strlen
    add esp, 4
    mov ebx, eax; strlen(string1)
    push edi
    
    call strlen
    add esp, 4
    
    cmp ebx, eax; compar lungimile
    jl mai_scurt
    jg mai_lung
    


    push edi
    push esi
    call proto_strcmp


    add esp, 8
    jmp fin
    
mai_scurt:
    mov eax, -1
    jmp fin
    
mai_lung:
    mov eax, 1
    jmp fin
    

    
fin:
    pop edi
    pop esi
    pop ebx
    pop ebp
    ret


;strcmp ->
proto_strcmp:
    push ebp
    mov ebp, esp
    push esi
    push edi
    
    mov esi, [ebp+8]; string 1
    mov edi, [ebp+12] ; string 2
    

loop:
    mov al, [esi]
    mov bl, [edi]
    
    cmp al, bl
    jl mmic
    jg mmare
    
    test al, al
    jz egale
    
    inc esi
    inc edi
    jmp loop
    
mmic:
    mov eax, -1
    jmp fin_strcmp
    
mmare:
    mov eax, 1
    jmp fin_strcmp
    
egale:
    xor eax, eax
    jmp fin_strcmp
    


    
fin_strcmp:
    pop edi
    pop esi
    pop ebp
    ret


; < - se termina strcmp

sort:
    push ebp
    mov ebp, esp
    
    mov eax, [ebp+8]; words
    test eax, eax
    jz fin2
    
    mov eax, [ebp+12] ; nr wprds
    test eax, eax
    jle fin2
    
    push comp
    push dword 4
    push dword [ebp+12]
    push dword [ebp+8]
    call qsort



    add esp, 16
    
fin2:
    pop ebp
    ret

;; get_words(char *s, char **words, int number_of_words)
get_words:
    push ebp
    mov ebp, esp

    push ebx
    
    push esi
    push edi
    
    mov esi, [ebp+8];s


    test esi, esi
    jz fin_get_words
    
    mov edi, [ebp+12]; words
    test edi, edi

    jz fin_get_words
    
    mov edx, [ebp+16];nr words
    test edx, edx


    jle fin_get_words
    
    xor ebx, ebx
    
    sub esp, 104
    mov ecx, esp
    
loop_get_words:
    cmp ebx, edx
    jge end_buf
    

skip_del:
    mov al, [esi]

    test al, al

    jz end_buf
    
    cmp al, ' '
    je next

    cmp al, ','
    je next

    cmp al, '.'
    je next

    cmp al, 10;\n
    je next
    
    jmp read
    
next:
    inc esi

    jmp skip_del
    
read:


    push ecx
    push 0
    
read_chr:
    mov al, [esi]
    test al, al


    jz fin_word
    
    cmp al, ' '
    je fin_word

    cmp al, ','
    je fin_word

    cmp al, '.'
    je fin_word

    cmp al, 10
    je fin_word
    

    cmp dword [esp], 99
    jge fin_word
    
    mov [ecx], al
    inc ecx

    inc dword [esp]
    inc esi

    jmp read_chr
    


;///////////////


fin_word:



    mov byte [ecx], 0
    

    mov eax, [esp]
    test eax, eax
    jz skip_agn
    
    push edx
    push edi

    push esi
    push ebx
    
    inc eax ; null

    push eax

    call malloc

    add esp, 4
    
    pop ebx
    pop esi
    pop edi
    pop edx
    
    

    push edx
    push edi
    push esi
    push ebx
    
    mov ecx, [esp+16+4]
    push ecx
    push eax

    call strcpy

    add esp, 8
    
    pop ebx
    pop esi
    pop edi
    pop edx
    
    mov [edi + ebx * 4], eax
    inc ebx
    
skip_agn:
    pop eax
    pop ecx
    jmp skip_del
    
end_buf:
    add esp, 104
    
fin_get_words:
    pop edi
    pop esi
    pop ebx
    pop ebp
    ret