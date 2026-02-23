#!/bin/bash
# Shell Script para obtener información selecta sobre los cpus de la
# computadora.


arch=`csplit /proc/cpuinfo /processor/ {*}`
`rm xx00`
listado=`ls xx*`

for i in $listado
do
	cat $i | /bin/egrep 'processor|vendor_id|core_id|cpucores|cache size|address sizes'
	echo "\n----\n"
	`rm $i`
done

