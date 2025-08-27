%include "../include/io.mac"

extern printf
global base64

section .data
	alphabet db 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/'
	fmt db "%d", 10, 0

section .text

base64:
	;; DO NOT MODIFY

    push ebp
    mov ebp, esp
	pusha

	mov esi, [ebp + 8] ; source array
	mov ebx, [ebp + 12] ; n
	mov edi, [ebp + 16] ; dest array
	mov edx, [ebp + 20] ; pointer to dest length

	;; DO NOT MODIFY


	; -- Your code starts here --
	; lungimea vectorului destinatie e n/3 * 4
	mov eax, ebx
	add eax, 2
	mov ecx, 3
	xor edx, edx
	div ecx ; n/3 momentan
	mov ecx, 4
	mul ecx ; in eax avem lungimea
	
	mov ecx, [ebp + 20]
	mov [ecx], eax ; punem in edx/ebp + 20 lungimea finala
	
	mov ecx, 0 ; contor input
	
loop:
	cmp ecx, ebx
	jge pad_final     ; calculez paddingul necesair
	
	xor edx, edx  ; bufferul
	
	; atac primul octet
	cmp ecx, ebx
	jge encodare
	
	movzx eax, byte [esi + ecx]  ; load la primul octet
	shl eax, 16 ; shift la pozitie fin
	or edx, eax ; pun in buffeer
	inc ecx
	
	; octetul 2
	cmp ecx, ebx
	jge encodare ; verific adaca nu am ajuns la finele vitilor
	
	movzx eax, byte [esi + ecx]
	shl eax, 8
	or edx, eax
	inc ecx
	
	; octetul 3
	cmp ecx, ebx
	jge encodare
	
	movzx eax, byte [esi + ecx]
	or edx, eax
	inc ecx
	
encodare:
	push ecx ; salvez in stiva
	
	; primii biti
	mov eax, edx
	shr eax, 18
	and eax, 0x3F ; pastrez doar 6 biti
	mov al, [alphabet + eax]  ; convertesc in 64
	mov [edi], al
	inc edi
	
	; -//- urmatorii
	mov eax, edx

	shr eax, 12
	and eax, 0x3F
	mov al, [alphabet + eax]
	mov [edi], al
	inc edi
	
	; a treia
	mov eax, edx
	shr eax, 6
	and eax, 0x3F 
	mov al, [alphabet + eax]
	mov [edi], al
	inc edi
	
	; ultimii
	mov eax, edx
	and eax, 0x3F

	mov al, [alphabet + eax] 
	mov [edi], al
	inc edi
	
	pop ecx ;scot din stibva
	jmp loop
	
pad_final:
	mov eax, ebx
	xor edx, edx
	 mov ecx, 3
	div ecx
	;mov eax, edx
	
	; dac a e div cu 3 nu pun padd
	cmp edx, 0
	je final
	
	cmp edx, 1
	je un_octet_ramas
	
	mov byte [edi - 1], '='
	jmp final
	
un_octet_ramas:
	mov byte [edi - 1], '='
	mov byte [edi - 2], '='
	
final:
	; -- Your code ends here --


	;; DO NOT MODIFY

	popa
	leave
	ret

	;; DO NOT MODIFY