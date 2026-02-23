#!/bin/sh
# Este comando ejecutará wish sin importar su ubicación \
exec wish "$0" "$@" -f

#############################################################
# Establecer la interfaz gráfica de usuario.                #
# ----------------------------------------------------------#
# Primero se declaran los componentes necesarios y se       #
# establecen los valores iniciales de sus respectivas       #
# opciones.                                                 #
#############################################################
frame .botones -relief sunken
frame .f_lista -relief flat
frame .scrolls -relief flat
label .procs -text "Procesos activos"
label .sep -text "           "
button .info -text "CPUINFO" -command "proc_info" -width 10
button .matar -text "Matar" -command "proc_kill" -width 10
button .inter -text "Interrumpir" -command "proc_int" -width 10
button .suspn -text "Suspender" -command "proc_susp" -width 10
button .resum -text "Reanudar" -command "proc_res" -width 10
button .refrs -text "Refrescar" -command "proc_rfs" -width 10
button .lsarc -text "Listar Archivos" -command "proc_listar" -width 10
button .evaluar -text "Evaluar" -command "proc_evaluar" -width 10
button .salir -text "Salir" -command { exit } -width 10
font create fuente -family helvetica -weight bold
entry .usr_l -text "" -relief flat -font fuente -justify center \
    -disabledforeground black
scrollbar .v_scroll -command ".lista yview"
listbox .lista -yscroll ".v_scroll set" -relief \
	sunken -setgrid yes -selectmode browse -width 42
#############################################################
# Segundo, se insertan los contenedores dentro de sus       #
# marcos respectivos. Los contenedores se agregan de arriba #
# hacia abajo dentro de los marcos.                         #
# --------------------------------------------------------- #
# Esto siempre tiene la forma:                              #
#    pack .<componente> -in .<marco>                        #
#############################################################
pack .refrs -in .botones
pack .matar -in .botones
pack .inter -in .botones
pack .suspn -in .botones
pack .resum -in .botones
pack .lsarc -in .botones
pack .evaluar -in .botones
pack .sep -in .botones
pack .salir -in .botones
pack .usr_l -in .f_lista
pack .procs -in .f_lista    
# Un caso especial es el caso de la lista de procesos, que debe
# ser empaquetada junto a su barra de desplazamiento de izquierda
# a derecha.
pack .lista .v_scroll -in .scrolls -side left -fill both -expand yes -anchor w
#############################################################
# Tercero, se insertan los contenedores en la ventana       #
# principal. Esto se hace utilizando el modo rejilla del    #
# manejador de ventanas.                                    #
# --------------------------------------------------------- #
# En este script estamos utilizando una rejilla de 2x2. Las #
# posiciones de los marcos de la rejilla se especifican     #
# de manera explícita utilizando los comandos -row y        #
# -column.                                                  #
#############################################################
grid .info -row 1 -column 1
grid .botones -row 2 -column 1
grid .f_lista -row 1 -column 2
grid .scrolls -row 2 -column 2

#############################################################
# Definición de procedimientos.                             #
#############################################################
proc send_sig signal {
    # Envía la señal "signal" al proceso seleccionado
    # en la lista, si es que este existe.
    if { [.lista curselection] != ""} {
	    foreach i [split [.lista get [.lista curselection]] " "] {
		if [ string is integer -strict $i ] {
			#======================SU CÓDIGO VA AQUI======================
			# Escriba aqui el comando de shell correcto con sus correspondientes
			# parámetros. El comando debe enviarle la señal "signal" recibida como
			# parámetro al proceso escogido en la lista de procesos.
			
			exec kill $signal $i
			
			#=============================================================
		    }
	    }
	    proc_rfs
	} else {
	    tk_messageBox -message "No ha seleccionado ningún proceso de la lista." \
		-icon warning -title "No hay proceso" -type ok
	}
}

proc proc_kill {} { 
    set signal "-9"
    send_sig $signal
}

proc proc_int {} {
    #======================SU CÓDIGO VA AQUI======================
    # Establezca en la variable "signal" el código correspondiente a la
    # señal de interrupción.

    set signal "-int"
    #=============================================================
    send_sig $signal
}

proc proc_susp {} {
    #======================SU CÓDIGO VA AQUI======================
    # Establezca en la variable "signal" el código correspondiente a la
    # señal de suspensión.

    set signal "-stop"
    #=============================================================
    send_sig $signal
}

proc proc_res {} {
    #======================SU CÓDIGO VA AQUI======================
    # Establezca en la variable "signal" el código correspondiente a la
    # señal de reinicio.

    set signal "-cont"
    #=============================================================
    send_sig $signal
}

proc proc_rfs {} {
    # Vacía la lista de procesos activos y ejecuta
    # el procedimiento para rellenarla otra vez.
    .lista delete 0 end
    init_lista
}

proc init_lista {} {
    # Inicializa la lista de procesos activos.
    set j 1
    set proceso ""
    set procesos [exec ps -o pid,comm,state -U [exec whoami] -u [exec whoami] --no-headers]
    #======================SU CÓDIGO VA AQUI======================
    # Guarde en la variable "procesos" una lista con los PID, nombres
    # y estados de todos los procesos activos en el sistema en la 
    # sesión actual.

    #=============================================================
    if { $procesos!="" } {
	foreach i  $procesos  {
	if { $i == "<defunct>" } {
		# Ignorar este caso.
		# Solo sucede con los procesos zombie
		# que tienen estado "<defunct> Z".
	    } else {
		append proceso $i " "
		incr j
	    }
	if { $j>3 } {
		.lista insert end $proceso
		set proceso ""
		set j 1
	    }
	}
    }
}

proc proc_info {} {
    # Obtiene información sobre el sistema
    # y la muestra en una ventana de diálogo.
    set cpuinfo [exec sh tci.sh]
    tk_messageBox -message "$cpuinfo" -type ok -title "Procesadores" -parent .
}

proc proc_evaluar {} { 
    #======================SU CÓDIGO VA AQUI======================
    # Agregue a la ventana .top los componentes indicados en el enunciado.
    # Deberá crear un procedimiento adicional para que ejecute los comandos
    # del botón Mandar pedido en el enunciado.
    toplevel .top
    wm resizable .top 0 0
    entry .top.e -width 50
    button .top.m -text "Mandar" -command "proc_mandar"
    pack .top.e .top.m
    #=============================================================	
}

proc proc_listar {} {
    set lista [exec ls "."]
    tk_messageBox -message "$lista" -type ok -title "Archivos" -parent .
}
proc proc_mandar {} {
	set e [ .top.e get ]
	split e " "
	set p [ lindex $e 0 ]
	set s [ lindex $e 1 ]
    set evaluacion [exec sh mrtn.sh $p $s]
    tk_messageBox -message "$evaluacion" -type ok -title "Resultado" -parent .
}

#############################################################
# Inicializacion de las variables e interfaces.             #
#############################################################
wm resizable . false false
wm title . "Gestor de procesos -- SO II-2011 v1.0"
set nombre_usr [exec whoami]
.usr_l insert end "Usuario: $nombre_usr"
.usr_l configure -state disabled
init_lista
