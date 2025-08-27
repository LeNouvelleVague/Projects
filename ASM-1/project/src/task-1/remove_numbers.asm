%include "../include/io.mac"

extern printf
global remove_numbers

section .data
	fmt db "%d", 10, 0

section .text

; function signature: 
; void remove_numbers(int *a, int n, int *target, int *ptr_len);

remove_numbers:
	;; DO NOT MODIFY
	push    ebp
	mov     ebp, esp
	pusha

	mov     esi, [ebp + 8] ; source array
	mov     ebx, [ebp + 12] ; n
	mov     edi, [ebp + 16] ; dest array
	mov     edx, [ebp + 20] ; pointer to dest length

	;; DO NOT MODIFY
   

	;; Your code starts here
	xor ecx, ecx;
	xor eax, eax;

	loop:
		cmp ecx, ebx
    	jge final
		mov esi, [ebp + 8]; copiem iar pentru ca suprascriem esi
    	mov edx, [esi + ecx*4]; ma uit in array la pozitia ecx
		test edx, 1; e impar
		jnz next; sar pest

		mov esi, edx; suprascriu esi pentru a obtine anteriorul
		dec esi
		test edx, esi; este putere de 2
		jz next

		mov [edi + eax*4], edx; daca e par, mut, in noul array elementul par
		inc eax; ma duc la urmatorul

		next:
		inc ecx
		jmp loop

	final:
	mov edx, [ebp + 20]
	mov [edx], eax
	;; Your code ends here
	

	;; DO NOT MODIFY
		popa
		leave
		ret
	
	;; DO NOT MODIFY
