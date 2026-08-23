PalestraElettro_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalestraElettro_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PalestraElettro_OnFrame
	.byte 0

PalestraElettro_OnFrame:
	map_script_2 VAR_GIORNO, 0, PalestraElettro_EventScript_Apertura
	.2byte 0

PalestraElettro_OnTransition:
	setflag FLAG_NON_SVIENI
@ le facce PRIMA che gli oggetti nascano: se no per un istante
@ la fila e' fatta di gente sbagliata
	call Coda_EventScript_MettoFacce
	setdynamicwarp MAP_PALESTRA_ELETTRO, 11, 15
	end

@ Il funzionario: il rapporto e la chiusura della giornata.
PalestraElettro_EventScript_Funzionario::
	goto Palestra_EventScript_Funzionario

@ --- LA GIORNATA: generato, i percorsi dipendono dalla pianta ---

@ Il primo giorno: il funzionario viene alla postazione e spiega.
PalestraElettro_EventScript_Apertura::
	lockall
	call Inizio_EventScript_ApreBottega
	setvar VAR_FASE, 1
	delay 12
	applymovement 6, PalestraElettro_Mov_FunzionarioVieni
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraElettro_Mov_GuardaFunzionario
	waitmovement 0
	call Inizio_EventScript_Discorso
	call PalestraElettro_EventScript_Fila
	applymovement 6, PalestraElettro_Mov_FunzionarioTorna
	waitmovement 0
	msgbox Inizio_Text_Aperta, MSGBOX_DEFAULT
	goto_if_ne VAR_FASE, 1, PalestraElettro_EventScript_AperturaInPausa
	call Palestra_EventScript_ChiudeDaSola
PalestraElettro_EventScript_AperturaInPausa::
	releaseall
	end

@ I giorni dopo: basta prendere posto e la fila comincia.
PalestraElettro_EventScript_Ricevi::
	lockall
@ 1 = giornata in corso. La pausa lo rimette a 0, e la fila si
@ ferma da sola invece di scorrere fino in fondo.
	setvar VAR_FASE, 1
	msgbox Palestra_Text_ApriPorta, MSGBOX_DEFAULT
	call PalestraElettro_EventScript_Fila
	goto_if_ne VAR_FASE, 1, PalestraElettro_EventScript_InPausa
	call Palestra_EventScript_ChiudeDaSola
PalestraElettro_EventScript_InPausa::
	releaseall
	end

PalestraElettro_EventScript_Fila::
	call PalestraElettro_EventScript_Fila0
	call PalestraElettro_EventScript_Fila1
	call PalestraElettro_EventScript_Fila2
	call PalestraElettro_EventScript_Fila3
	call PalestraElettro_EventScript_Fila4
	return

PalestraElettro_EventScript_Fila0::
	goto_if_ne VAR_FASE, 1, PalestraElettro_EventScript_Fila0Fine
	goto_if_set FLAG_SFIDANTE_0, PalestraElettro_EventScript_Fila0Fine
	addobject 1
	applymovement 1, PalestraElettro_Mov_Sfidante0Sale
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraElettro_Mov_GuardaSfidante
	waitmovement 0
	call Coda_EventScript_Sfida0
	applymovement 1, PalestraElettro_Mov_Sfidante0Scende
	waitmovement 0
	removeobject 1
	setflag FLAG_SFIDANTE_0
	call Palestra_EventScript_Infermiera
@ e ora: si continua o ci si ferma un attimo?
	call Palestra_EventScript_Pausa
PalestraElettro_EventScript_Fila0Fine::
	return

PalestraElettro_EventScript_Fila1::
	goto_if_ne VAR_FASE, 1, PalestraElettro_EventScript_Fila1Fine
	goto_if_set FLAG_SFIDANTE_1, PalestraElettro_EventScript_Fila1Fine
	addobject 2
	applymovement 2, PalestraElettro_Mov_Sfidante1Sale
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraElettro_Mov_GuardaSfidante
	waitmovement 0
	call Coda_EventScript_Sfida1
	applymovement 2, PalestraElettro_Mov_Sfidante1Scende
	waitmovement 0
	removeobject 2
	setflag FLAG_SFIDANTE_1
	call Palestra_EventScript_Infermiera
@ e ora: si continua o ci si ferma un attimo?
	call Palestra_EventScript_Pausa
PalestraElettro_EventScript_Fila1Fine::
	return

PalestraElettro_EventScript_Fila2::
	goto_if_ne VAR_FASE, 1, PalestraElettro_EventScript_Fila2Fine
	goto_if_set FLAG_SFIDANTE_2, PalestraElettro_EventScript_Fila2Fine
	addobject 3
	applymovement 3, PalestraElettro_Mov_Sfidante2Sale
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraElettro_Mov_GuardaSfidante
	waitmovement 0
	call Coda_EventScript_Sfida2
	applymovement 3, PalestraElettro_Mov_Sfidante2Scende
	waitmovement 0
	removeobject 3
	setflag FLAG_SFIDANTE_2
	call Palestra_EventScript_Infermiera
@ e ora: si continua o ci si ferma un attimo?
	call Palestra_EventScript_Pausa
PalestraElettro_EventScript_Fila2Fine::
	return

PalestraElettro_EventScript_Fila3::
	goto_if_ne VAR_FASE, 1, PalestraElettro_EventScript_Fila3Fine
	goto_if_set FLAG_SFIDANTE_3, PalestraElettro_EventScript_Fila3Fine
	addobject 4
	applymovement 4, PalestraElettro_Mov_Sfidante3Sale
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraElettro_Mov_GuardaSfidante
	waitmovement 0
	call Coda_EventScript_Sfida3
	applymovement 4, PalestraElettro_Mov_Sfidante3Scende
	waitmovement 0
	removeobject 4
	setflag FLAG_SFIDANTE_3
	call Palestra_EventScript_Infermiera
@ e ora: si continua o ci si ferma un attimo?
	call Palestra_EventScript_Pausa
PalestraElettro_EventScript_Fila3Fine::
	return

PalestraElettro_EventScript_Fila4::
	goto_if_ne VAR_FASE, 1, PalestraElettro_EventScript_Fila4Fine
	goto_if_set FLAG_SFIDANTE_4, PalestraElettro_EventScript_Fila4Fine
	addobject 5
	applymovement 5, PalestraElettro_Mov_Sfidante4Sale
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraElettro_Mov_GuardaSfidante
	waitmovement 0
	call Coda_EventScript_Sfida4
	applymovement 5, PalestraElettro_Mov_Sfidante4Scende
	waitmovement 0
	removeobject 5
	setflag FLAG_SFIDANTE_4
	call Palestra_EventScript_Infermiera
@ e ora: si continua o ci si ferma un attimo?
	call Palestra_EventScript_Pausa
PalestraElettro_EventScript_Fila4Fine::
	return

PalestraElettro_Mov_FunzionarioVieni:
	walk_down
	walk_left
	walk_left
	walk_left
	face_up
	step_end

PalestraElettro_Mov_FunzionarioTorna:
	walk_right
	walk_right
	walk_right
	walk_up
	face_down
	step_end

PalestraElettro_Mov_GuardaFunzionario:
	face_down
	step_end

PalestraElettro_Mov_GuardaSfidante:
	face_up
	step_end

PalestraElettro_Mov_Sfidante0Sale:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	face_down
	step_end

PalestraElettro_Mov_Sfidante0Scende:
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_down
	step_end

PalestraElettro_Mov_Sfidante1Sale:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	face_down
	step_end

PalestraElettro_Mov_Sfidante1Scende:
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_down
	step_end

PalestraElettro_Mov_Sfidante2Sale:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	face_down
	step_end

PalestraElettro_Mov_Sfidante2Scende:
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_down
	step_end

PalestraElettro_Mov_Sfidante3Sale:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	face_down
	step_end

PalestraElettro_Mov_Sfidante3Scende:
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_down
	step_end

PalestraElettro_Mov_Sfidante4Sale:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	face_down
	step_end

PalestraElettro_Mov_Sfidante4Scende:
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_down
	step_end

