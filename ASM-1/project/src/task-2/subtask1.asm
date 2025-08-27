%include "../include/io.mac"

; declare your structs here

section .data

section .text
    global check_events
    extern printf

check_events:
    ;; DO NOT MODIFY
    enter 0,0
    pusha

    mov ebx, [ebp + 8]      ; events
    mov ecx, [ebp + 12]     ; length
    ;; DO NOT MODIFY

    ;; Your code starts here


    xor edi, edi
    
loop:
    cmp edi, ecx
    jge final

    mov eax, 36 ;pentru adresarea elementelor din array
    mul edi

    movzx edx, word [ebx + eax + 34]  ;an
    cmp edx, 1990
    jl gresit
    cmp edx, 2030
    jg gresit

    movzx edx, byte [ebx + eax + 33]  ; luna
    cmp edx, 1
    jl gresit
    cmp edx , 12

    jg gresit

    movzx esi, byte [ebx + eax + 32]  ; zi
    cmp esi, 1
    jl gresit

    cmp edx, 2
    jne nu_e_feb
     cmp esi, 28
    jg gresit
    jmp corect

nu_e_feb: ;daca luna e para, trebuie sa aiba 30 de zile
    cmp edx, 4
    je luna_30
    cmp edx, 6
    je luna_30
    cmp edx, 9
    
    je luna_30
    cmp edx, 11
    je luna_30
    
    cmp esi, 31; are 31 de zile
    jg gresit
    jmp corect

luna_30:
    cmp esi, 30
    jg gresit

corect:
    ; este o data valida
    mov byte [ebx + eax + 31], 1
    jmp next

gresit:
    ; Date is invalid, set valid flag to 0
    mov byte [ebx + eax + 31],  0

next:
    inc edi
    jmp loop

final:
    ;; Your code ends here

    ;; DO NOT MODIFY
    popa
    leave
    ret
    ;; DO NOT MODIFY