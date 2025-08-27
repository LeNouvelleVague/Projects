section .text
global sort

;   struct node {
;    int val;
;    struct node* next;
;   };

;; struct node* sort(int n, struct node* node);
;   The function will link the nodes in the array
;   in ascending order and will return the address
;   of the new found head of the list
; @params:
;   n -> the number of nodes in the array
;   node -> a pointer to the beginning in the array
;   @returns:
;   the address of the head of the sorted list
sort:
    ; create a new stack frame
    enter 0, 0
    xor eax, eax

    push ebx
    push esi
    push edi



    mov ecx, [ebp + 8]; n
    mov edx, [ebp + 12]; pointerul

    xor ebx, ebx
    mov esi, 1; e clar ca prima valoare e 1

loop:
    xor edi, edi; de la elem0

loop_nod:
    push eax
    mov eax, edi; nod
    imul eax, 8
    add eax, edx; pointer la nod curent

    cmp dword[eax], esi; val vs curent (1)
    pop eax
    je next
    inc edi
    cmp edi, ecx

    jl loop_nod
    jmp skip

next:
    push eax; pointer spre 1
    mov eax, edi
    imul eax, 8
    ;je f

    add eax, edx
    mov edi, eax
    pop eax

    cmp esi, 1
    jne dif; nu e primul
    mov eax, edi
    mov ebx, edi

    jmp apres
dif:
    mov[ebx + 4], edi ; next
    mov ebx, edi

apres:
    inc esi
    cmp esi, ecx
    jle loop
    mov dword [ebx + 4], 0; punem null

end:

    pop ebx
    pop esi
    pop edi
    leave
    ret

skip:
    inc esi

    cmp esi, ecx
    jle loop
    jmp end
