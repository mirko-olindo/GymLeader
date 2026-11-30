PalestraSpettro_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalestraSpettro_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PalestraSpettro_OnFrame
	.byte 0

PalestraSpettro_OnFrame:
	map_script_2 VAR_GIORNO, 0, PalestraSpettro_EventScript_Apertura
	map_script_2 VAR_TEMP_4, 0, PalestraSpettro_EventScript_Benvenuto
	.2byte 0

PalestraSpettro_OnTransition:
	setflag FLAG_NON_SVIENI
@ in palestra niente Pokemon al seguito: starebbe proprio davanti
@ alla postazione, sulla casella degli sfidanti
	setflag FLAG_SEGUACE_VIA
	special PreparaStaff
	setflag FLAG_CAMPIONE_VIA
@ le facce PRIMA che gli oggetti nascano: se no per un istante
@ la fila e' fatta di gente sbagliata
	call Coda_EventScript_MettoFacce
	call PalestraSpettro_EventScript_RimettiFila
@ il pubblico: quanto sei famoso, tanta gente
	setflag FLAG_PUBBLICO_0
	setflag FLAG_PUBBLICO_1
	setflag FLAG_PUBBLICO_2
	goto_if_lt VAR_FAMA, 40, PalestraSpettro_OnTransitionPubblico
	clearflag FLAG_PUBBLICO_0
	goto_if_lt VAR_FAMA, 120, PalestraSpettro_OnTransitionPubblico
	clearflag FLAG_PUBBLICO_1
	goto_if_lt VAR_FAMA, 250, PalestraSpettro_OnTransitionPubblico
	clearflag FLAG_PUBBLICO_2
PalestraSpettro_OnTransitionPubblico:
	setdynamicwarp MAP_PALESTRA_SPETTRO, 8, 14
	end

@ Il funzionario: il rapporto e la chiusura della giornata.
PalestraSpettro_EventScript_Funzionario::
	goto Palestra_EventScript_Funzionario

@ --- LA GIORNATA: generato, i percorsi dipendono dalla pianta ---

@ Il primo giorno: il funzionario viene alla postazione e spiega.
PalestraSpettro_EventScript_Apertura::
	lockall
	call Inizio_EventScript_ApreBottega
	setvar VAR_FASE, 1
@ il primo giorno niente bacheca: si impara il mestiere
	setflag FLAG_BACHECA_FATTA
	delay 12
	applymovement 6, PalestraSpettro_Mov_FunzionarioVieni
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraSpettro_Mov_GuardaFunzionario
	waitmovement 0
	call Inizio_EventScript_Discorso
	call PalestraSpettro_EventScript_Fila
	applymovement 6, PalestraSpettro_Mov_FunzionarioTorna
	waitmovement 0
	msgbox Inizio_Text_Aperta, MSGBOX_DEFAULT
	goto_if_ne VAR_FASE, 1, PalestraSpettro_EventScript_AperturaInPausa
	call Palestra_EventScript_ChiudeDaSola
	goto_if_eq VAR_0x800B, 1, PalestraSpettro_EventScript_Ricevi
PalestraSpettro_EventScript_AperturaInPausa::
	releaseall
	end

@ I giorni dopo: basta prendere posto e la fila comincia.
PalestraSpettro_EventScript_Ricevi::
	lockall
@ 1 = giornata in corso. La pausa lo rimette a 0, e la fila si
@ ferma da sola invece di scorrere fino in fondo.
	setvar VAR_FASE, 1
@ LA MATTINA: traguardi, torneo, obiettivo (src/traguardi.c)
	call Palestra_EventScript_Mattina
@ LA BACHECA: la mattina, prima del primo. Se la carta chiude la
@ giornata (allenamento, spedizione, voce) la fila oggi non c'e'.
	call Palestra_EventScript_Bacheca
	goto_if_eq VAR_RESULT, 1, PalestraSpettro_EventScript_ChiusaDallaBacheca
@ IL RIVALE: certi giorni entra prima della fila
	call Palestra_EventScript_Rivale
@ e ogni tanto qualcosa che non ti aspetti (src/sorprese.c)
	call Palestra_EventScript_Sorpresa
	msgbox Palestra_Text_ApriPorta, MSGBOX_DEFAULT
	call PalestraSpettro_EventScript_Fila
	goto_if_ne VAR_FASE, 1, PalestraSpettro_EventScript_InPausa
	call Palestra_EventScript_ChiudeDaSola
PalestraSpettro_EventScript_ChiusaDallaBacheca::
	goto_if_eq VAR_0x800B, 1, PalestraSpettro_EventScript_Ricevi
PalestraSpettro_EventScript_InPausa::
	releaseall
	end

PalestraSpettro_EventScript_Fila::
	call PalestraSpettro_EventScript_Fila0
	call PalestraSpettro_EventScript_Fila1
	call PalestraSpettro_EventScript_Fila2
	call PalestraSpettro_EventScript_Fila3
	call PalestraSpettro_EventScript_Fila4
	return

PalestraSpettro_EventScript_Fila0::
	goto_if_ne VAR_FASE, 1, PalestraSpettro_EventScript_Fila0Fine
	goto_if_set FLAG_SFIDANTE_0, PalestraSpettro_EventScript_Fila0Fine
	setvar VAR_0x8004, 0
	call Palestra_EventScript_Spie
	addobject 1
@ tutti salgono dal primo posto: la fila e' avanzata
@ un passante (49) entra come uno qualunque
	goto_if_eq VAR_SFIDA_0, 49, PalestraSpettro_EventScript_Fila0Normale
	goto_if_ge VAR_SFIDA_0, 29, PalestraSpettro_EventScript_Fila0Grande
PalestraSpettro_EventScript_Fila0Normale::
	applymovement 1, PalestraSpettro_Mov_Sale
	goto PalestraSpettro_EventScript_Fila0Salito
PalestraSpettro_EventScript_Fila0Grande::
@ gli Elite e i capipalestra entrano col doppio punto esclamativo
	applymovement 1, PalestraSpettro_Mov_SaleGrande
PalestraSpettro_EventScript_Fila0Salito::
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraSpettro_Mov_GuardaSfidante
	waitmovement 0
	call Coda_EventScript_Sfida0
@ e se ne va dalla porta: contento se ha vinto, a testa bassa se no
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, PalestraSpettro_EventScript_Fila0Perso
	applymovement 1, PalestraSpettro_Mov_EsceContento
	waitmovement 0
	goto PalestraSpettro_EventScript_Fila0Uscito
PalestraSpettro_EventScript_Fila0Perso::
	call PalestraSpettro_EventScript_Esulta
	applymovement 1, PalestraSpettro_Mov_EsceBattuto
	waitmovement 0
PalestraSpettro_EventScript_Fila0Uscito::
	removeobject 1
	setflag FLAG_SFIDANTE_0
	call PalestraSpettro_EventScript_Avanza0
	call Palestra_EventScript_Infermiera
@ ogni tanto qualcuno interrompe (mai dopo l'ultimo)
	call PalestraSpettro_EventScript_Interruzione
@ e ora: si continua o ci si ferma un attimo?
	call Palestra_EventScript_Pausa
PalestraSpettro_EventScript_Fila0Fine::
	return

PalestraSpettro_EventScript_Fila1::
	goto_if_ne VAR_FASE, 1, PalestraSpettro_EventScript_Fila1Fine
	goto_if_set FLAG_SFIDANTE_1, PalestraSpettro_EventScript_Fila1Fine
	setvar VAR_0x8004, 1
	call Palestra_EventScript_Spie
	addobject 2
@ tutti salgono dal primo posto: la fila e' avanzata
@ un passante (49) entra come uno qualunque
	goto_if_eq VAR_SFIDA_1, 49, PalestraSpettro_EventScript_Fila1Normale
	goto_if_ge VAR_SFIDA_1, 29, PalestraSpettro_EventScript_Fila1Grande
PalestraSpettro_EventScript_Fila1Normale::
	applymovement 2, PalestraSpettro_Mov_Sale
	goto PalestraSpettro_EventScript_Fila1Salito
PalestraSpettro_EventScript_Fila1Grande::
@ gli Elite e i capipalestra entrano col doppio punto esclamativo
	applymovement 2, PalestraSpettro_Mov_SaleGrande
PalestraSpettro_EventScript_Fila1Salito::
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraSpettro_Mov_GuardaSfidante
	waitmovement 0
	call Coda_EventScript_Sfida1
@ e se ne va dalla porta: contento se ha vinto, a testa bassa se no
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, PalestraSpettro_EventScript_Fila1Perso
	applymovement 2, PalestraSpettro_Mov_EsceContento
	waitmovement 0
	goto PalestraSpettro_EventScript_Fila1Uscito
PalestraSpettro_EventScript_Fila1Perso::
	call PalestraSpettro_EventScript_Esulta
	applymovement 2, PalestraSpettro_Mov_EsceBattuto
	waitmovement 0
PalestraSpettro_EventScript_Fila1Uscito::
	removeobject 2
	setflag FLAG_SFIDANTE_1
	call PalestraSpettro_EventScript_Avanza1
	call Palestra_EventScript_Infermiera
@ ogni tanto qualcuno interrompe (mai dopo l'ultimo)
	call PalestraSpettro_EventScript_Interruzione
@ e ora: si continua o ci si ferma un attimo?
	call Palestra_EventScript_Pausa
PalestraSpettro_EventScript_Fila1Fine::
	return

PalestraSpettro_EventScript_Fila2::
	goto_if_ne VAR_FASE, 1, PalestraSpettro_EventScript_Fila2Fine
	goto_if_set FLAG_SFIDANTE_2, PalestraSpettro_EventScript_Fila2Fine
	setvar VAR_0x8004, 2
	call Palestra_EventScript_Spie
	addobject 3
@ tutti salgono dal primo posto: la fila e' avanzata
@ un passante (49) entra come uno qualunque
	goto_if_eq VAR_SFIDA_2, 49, PalestraSpettro_EventScript_Fila2Normale
	goto_if_ge VAR_SFIDA_2, 29, PalestraSpettro_EventScript_Fila2Grande
PalestraSpettro_EventScript_Fila2Normale::
	applymovement 3, PalestraSpettro_Mov_Sale
	goto PalestraSpettro_EventScript_Fila2Salito
PalestraSpettro_EventScript_Fila2Grande::
@ gli Elite e i capipalestra entrano col doppio punto esclamativo
	applymovement 3, PalestraSpettro_Mov_SaleGrande
PalestraSpettro_EventScript_Fila2Salito::
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraSpettro_Mov_GuardaSfidante
	waitmovement 0
	call Coda_EventScript_Sfida2
@ e se ne va dalla porta: contento se ha vinto, a testa bassa se no
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, PalestraSpettro_EventScript_Fila2Perso
	applymovement 3, PalestraSpettro_Mov_EsceContento
	waitmovement 0
	goto PalestraSpettro_EventScript_Fila2Uscito
PalestraSpettro_EventScript_Fila2Perso::
	call PalestraSpettro_EventScript_Esulta
	applymovement 3, PalestraSpettro_Mov_EsceBattuto
	waitmovement 0
PalestraSpettro_EventScript_Fila2Uscito::
	removeobject 3
	setflag FLAG_SFIDANTE_2
	call PalestraSpettro_EventScript_Avanza2
	call Palestra_EventScript_Infermiera
@ ogni tanto qualcuno interrompe (mai dopo l'ultimo)
	call PalestraSpettro_EventScript_Interruzione
@ e ora: si continua o ci si ferma un attimo?
	call Palestra_EventScript_Pausa
PalestraSpettro_EventScript_Fila2Fine::
	return

PalestraSpettro_EventScript_Fila3::
	goto_if_ne VAR_FASE, 1, PalestraSpettro_EventScript_Fila3Fine
	goto_if_set FLAG_SFIDANTE_3, PalestraSpettro_EventScript_Fila3Fine
	setvar VAR_0x8004, 3
	call Palestra_EventScript_Spie
	addobject 4
@ tutti salgono dal primo posto: la fila e' avanzata
@ un passante (49) entra come uno qualunque
	goto_if_eq VAR_SFIDA_3, 49, PalestraSpettro_EventScript_Fila3Normale
	goto_if_ge VAR_SFIDA_3, 29, PalestraSpettro_EventScript_Fila3Grande
PalestraSpettro_EventScript_Fila3Normale::
	applymovement 4, PalestraSpettro_Mov_Sale
	goto PalestraSpettro_EventScript_Fila3Salito
PalestraSpettro_EventScript_Fila3Grande::
@ gli Elite e i capipalestra entrano col doppio punto esclamativo
	applymovement 4, PalestraSpettro_Mov_SaleGrande
PalestraSpettro_EventScript_Fila3Salito::
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraSpettro_Mov_GuardaSfidante
	waitmovement 0
	call Coda_EventScript_Sfida3
@ e se ne va dalla porta: contento se ha vinto, a testa bassa se no
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, PalestraSpettro_EventScript_Fila3Perso
	applymovement 4, PalestraSpettro_Mov_EsceContento
	waitmovement 0
	goto PalestraSpettro_EventScript_Fila3Uscito
PalestraSpettro_EventScript_Fila3Perso::
	call PalestraSpettro_EventScript_Esulta
	applymovement 4, PalestraSpettro_Mov_EsceBattuto
	waitmovement 0
PalestraSpettro_EventScript_Fila3Uscito::
	removeobject 4
	setflag FLAG_SFIDANTE_3
	call PalestraSpettro_EventScript_Avanza3
	call Palestra_EventScript_Infermiera
@ ogni tanto qualcuno interrompe (mai dopo l'ultimo)
	call PalestraSpettro_EventScript_Interruzione
@ e ora: si continua o ci si ferma un attimo?
	call Palestra_EventScript_Pausa
PalestraSpettro_EventScript_Fila3Fine::
	return

PalestraSpettro_EventScript_Fila4::
	goto_if_ne VAR_FASE, 1, PalestraSpettro_EventScript_Fila4Fine
	goto_if_set FLAG_SFIDANTE_4, PalestraSpettro_EventScript_Fila4Fine
	setvar VAR_0x8004, 4
	call Palestra_EventScript_Spie
	addobject 5
@ tutti salgono dal primo posto: la fila e' avanzata
@ un passante (49) entra come uno qualunque
	goto_if_eq VAR_SFIDA_4, 49, PalestraSpettro_EventScript_Fila4Normale
	goto_if_ge VAR_SFIDA_4, 29, PalestraSpettro_EventScript_Fila4Grande
PalestraSpettro_EventScript_Fila4Normale::
	applymovement 5, PalestraSpettro_Mov_Sale
	goto PalestraSpettro_EventScript_Fila4Salito
PalestraSpettro_EventScript_Fila4Grande::
@ gli Elite e i capipalestra entrano col doppio punto esclamativo
	applymovement 5, PalestraSpettro_Mov_SaleGrande
PalestraSpettro_EventScript_Fila4Salito::
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraSpettro_Mov_GuardaSfidante
	waitmovement 0
	call Coda_EventScript_Sfida4
@ e se ne va dalla porta: contento se ha vinto, a testa bassa se no
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, PalestraSpettro_EventScript_Fila4Perso
	applymovement 5, PalestraSpettro_Mov_EsceContento
	waitmovement 0
	goto PalestraSpettro_EventScript_Fila4Uscito
PalestraSpettro_EventScript_Fila4Perso::
	call PalestraSpettro_EventScript_Esulta
	applymovement 5, PalestraSpettro_Mov_EsceBattuto
	waitmovement 0
PalestraSpettro_EventScript_Fila4Uscito::
	removeobject 5
	setflag FLAG_SFIDANTE_4
	call PalestraSpettro_EventScript_Avanza4
	call Palestra_EventScript_Infermiera
@ ogni tanto qualcuno interrompe (mai dopo l'ultimo)
@ e ora: si continua o ci si ferma un attimo?
	call Palestra_EventScript_Pausa
PalestraSpettro_EventScript_Fila4Fine::
	return

PalestraSpettro_EventScript_Interruzione:
	specialvar VAR_0x8008, QualeInterruzione
	goto_if_eq VAR_0x8008, 0, PalestraSpettro_EventScript_InterruzioneNo
	applymovement 6, PalestraSpettro_Mov_FunzionarioCorre
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraSpettro_Mov_GuardaFunzionario
	waitmovement 0
	call Palestra_EventScript_Interruzione
	applymovement 6, PalestraSpettro_Mov_FunzionarioTorna
	waitmovement 0
	applymovement LOCALID_PLAYER, PalestraSpettro_Mov_GuardaSfidante
	waitmovement 0
PalestraSpettro_EventScript_InterruzioneNo:
	return

PalestraSpettro_Mov_FunzionarioCorre:
	emote_exclamation_mark
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	face_right
	step_end

PalestraSpettro_Mov_FunzionarioVieni:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	face_right
	step_end

PalestraSpettro_Mov_FunzionarioTorna:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	face_down
	step_end

PalestraSpettro_Mov_GuardaFunzionario:
	face_left
	step_end

PalestraSpettro_Mov_GuardaSfidante:
	face_down
	step_end

PalestraSpettro_Mov_Sale:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	face_up
	emote_exclamation_mark
	step_end

PalestraSpettro_Mov_SaleGrande:
	emote_double_exclamation_mark
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	face_up
	step_end

PalestraSpettro_Mov_EsceContento:
	jump_in_place_up
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

PalestraSpettro_Mov_EsceBattuto:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

PalestraSpettro_EventScript_Avanza0:
	applymovement 2, PalestraSpettro_Mov_Passo1
	applymovement 3, PalestraSpettro_Mov_Passo2
	applymovement 4, PalestraSpettro_Mov_Passo3
	applymovement 5, PalestraSpettro_Mov_Passo4
	waitmovement 0
	setobjectxyperm 2, 11, 11
	setobjectxyperm 3, 12, 11
	setobjectxyperm 4, 13, 11
	setobjectxyperm 5, 14, 11
	return

PalestraSpettro_EventScript_Avanza1:
	applymovement 3, PalestraSpettro_Mov_Passo1
	applymovement 4, PalestraSpettro_Mov_Passo2
	applymovement 5, PalestraSpettro_Mov_Passo3
	waitmovement 0
	setobjectxyperm 3, 11, 11
	setobjectxyperm 4, 12, 11
	setobjectxyperm 5, 13, 11
	return

PalestraSpettro_EventScript_Avanza2:
	applymovement 4, PalestraSpettro_Mov_Passo1
	applymovement 5, PalestraSpettro_Mov_Passo2
	waitmovement 0
	setobjectxyperm 4, 11, 11
	setobjectxyperm 5, 12, 11
	return

PalestraSpettro_EventScript_Avanza3:
	applymovement 5, PalestraSpettro_Mov_Passo1
	waitmovement 0
	setobjectxyperm 5, 11, 11
	return

PalestraSpettro_EventScript_Avanza4:
	return

PalestraSpettro_Mov_Passo1:
	walk_left
	step_end

PalestraSpettro_Mov_Passo2:
	walk_left
	step_end

PalestraSpettro_Mov_Passo3:
	walk_left
	step_end

PalestraSpettro_Mov_Passo4:
	walk_left
	step_end

PalestraSpettro_EventScript_RimettiFila:
	goto_if_unset FLAG_SFIDANTE_0, PalestraSpettro_EventScript_RimettiFila0
	goto_if_unset FLAG_SFIDANTE_1, PalestraSpettro_EventScript_RimettiFila1
	goto_if_unset FLAG_SFIDANTE_2, PalestraSpettro_EventScript_RimettiFila2
	goto_if_unset FLAG_SFIDANTE_3, PalestraSpettro_EventScript_RimettiFila3
	goto PalestraSpettro_EventScript_RimettiFila4
PalestraSpettro_EventScript_RimettiFila0:
	setobjectxyperm 1, 11, 11
	setobjectxyperm 2, 12, 11
	setobjectxyperm 3, 13, 11
	setobjectxyperm 4, 14, 11
	setobjectxyperm 5, 15, 11
	return

PalestraSpettro_EventScript_RimettiFila1:
	setobjectxyperm 2, 11, 11
	setobjectxyperm 3, 12, 11
	setobjectxyperm 4, 13, 11
	setobjectxyperm 5, 14, 11
	return

PalestraSpettro_EventScript_RimettiFila2:
	setobjectxyperm 3, 11, 11
	setobjectxyperm 4, 12, 11
	setobjectxyperm 5, 13, 11
	return

PalestraSpettro_EventScript_RimettiFila3:
	setobjectxyperm 4, 11, 11
	setobjectxyperm 5, 12, 11
	return

PalestraSpettro_EventScript_RimettiFila4:
	setobjectxyperm 5, 11, 11
	return

PalestraSpettro_EventScript_Esulta:
	applymovement 15, PalestraSpettro_Mov_Esulta0
	applymovement 16, PalestraSpettro_Mov_Esulta1
	applymovement 17, PalestraSpettro_Mov_Esulta2
	waitmovement 0
	return

PalestraSpettro_Mov_Esulta0:
	jump_in_place_right
	jump_in_place_right
	step_end

PalestraSpettro_Mov_GuardaPorta0:
	face_down
	step_end

PalestraSpettro_Mov_Esulta1:
	jump_in_place_left
	jump_in_place_left
	step_end

PalestraSpettro_Mov_GuardaPorta1:
	face_down
	step_end

PalestraSpettro_Mov_Esulta2:
	jump_in_place_right
	jump_in_place_right
	step_end

PalestraSpettro_Mov_GuardaPorta2:
	face_down
	step_end

PalestraSpettro_EventScript_Benvenuto:
	setvar VAR_TEMP_4, 1
	goto_if_ne VAR_FASE, 0, PalestraSpettro_EventScript_BenvenutoNo
@ gia' sulla postazione (salvataggio caricato, ritorno da una
@ spedizione): li' il trigger non scatta, perche' non ci si SALE
	setvar VAR_0x8004, 8
	setvar VAR_0x8005, 3
	specialvar VAR_RESULT, GiocatoreQui
	goto_if_eq VAR_RESULT, TRUE, PalestraSpettro_EventScript_BenvenutoSulPosto
	setvar VAR_0x8004, 8
	setvar VAR_0x8005, 14
	specialvar VAR_RESULT, GiocatoreQui
	goto_if_eq VAR_RESULT, FALSE, PalestraSpettro_EventScript_BenvenutoNo
	lockall
	msgbox Palestra_Text_Apriamo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalestraSpettro_EventScript_BenvenutoDopo
	closemessage
	applymovement LOCALID_PLAYER, PalestraSpettro_Mov_AllaPostazione
	waitmovement 0
	releaseall
	goto PalestraSpettro_EventScript_Ricevi
PalestraSpettro_EventScript_BenvenutoSulPosto::
	lockall
	msgbox Palestra_Text_ApriamoQui, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalestraSpettro_EventScript_BenvenutoDopo
	closemessage
	releaseall
	goto PalestraSpettro_EventScript_Ricevi
PalestraSpettro_EventScript_BenvenutoDopo::
	msgbox Palestra_Text_ApriDopo, MSGBOX_DEFAULT
	releaseall
PalestraSpettro_EventScript_BenvenutoNo::
	end

PalestraSpettro_Mov_AllaPostazione:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_down
	step_end

