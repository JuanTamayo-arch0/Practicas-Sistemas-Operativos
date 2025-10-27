.text

.global main

main:	li $t0, 12 #Registro para calcular la cantidad de iteraciones o en otras palabras el factorial que se desea (ej. $t0 = 10, es lo mismo que: 10!).
	li $t1, 1 #Registro reservado para acumular el valor de las operaciones.
	li $t2, 1 #Registro que representa el "I" de nuestro loop
	
	addi $t0,$t0,1
	
loop:	beq $t2,$t0,end
	mul $t1, $t1, $t2
	addi $t2, $t2, 1
	j loop


end: move $t7,$t1 #Guardamos el resultado en $t7