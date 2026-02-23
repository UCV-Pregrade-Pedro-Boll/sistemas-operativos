#!/bin/bash
# Shellscript que simula el comportamiento de un juez de maratónes 
# de programación.


########################################################################
#                                                                      #
#                            Juez de Maraton                           #
#                                                                      #
########################################################################
equipo=$1
problema=$2
if((grep $equipo equipos.txt > /dev/null));then
	if((grep $problema problemas.txt > /dev/null));then
		gcc $problema.c -o $problema.bin
		if((find $problema.bin > /dev/null));then
			if((./$problema.bin < $problema.in > $problema\_salida.out));then
				cmp -s $problema\_salida.out $problema.out >/dev/null
				if [ $? -eq 1 ]; then
					echo "$equipo: $problema: WRONG ANSWER" > temp.txt
				else
					echo "$equipo: $problema: ACEPTED" > temp.txt
				fi 
			else
				echo "RUN TIME ERROR" > temp.txt
			fi
		else
			echo "COMPILATION ERROR" > temp.txt
		fi
	else
		echo "INVALID PROBLEM" > temp.txt
	fi
else
	echo "INVALID TEAM" > temp.txt
fi
echo $(cat temp.txt)
