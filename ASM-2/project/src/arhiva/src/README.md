tak 1)

iau pointer la nod, merg din nod in nod accesand adresa cu []
 -> merge la urmatorui
 ->apeleaza [adresa curenta + 4] (pentru a apela din structura
 
daca e necesar, schimb la ce pointeaza

task 2)

	a) get words
		scoate stringul, parcurge caracter cu caracter
		gaseste delimitator -> considera cuvantul incheiat, trece ;a urmatorul
		+ sare daca exista riscul de buffer overflow
		
	b) sort
		apeleaza qsort pentru arrayul de stringuri, cu functia comp ca 
		criteriu de sortare
		comp compara lungimile cu strlen resectiv valoarea lexicografica cu strcmp
		returneaza 1/-1
	
task 3)

	fac recursiv fibonaci
		->pun pe stiva parametrii n, k
		-> call kfib
		->daca ajung la 0/1 -> adun 0 respectiv 1 ( caz de baza )
		
task 4)
	a) index final/inceput, merg in paralel, unul creste, unul scade, compar