SalaTorneo_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SalaTorneo_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SalaTorneo_OnFrame
	.byte 0

SalaTorneo_OnFrame:
	map_script_2 VAR_TORNEO_TURNO, 0, SalaTorneo_EventScript_Turno
	map_script_2 VAR_TORNEO_TURNO, 1, SalaTorneo_EventScript_Turno
	map_script_2 VAR_TORNEO_TURNO, 2, SalaTorneo_EventScript_Turno
	.2byte 0

SalaTorneo_OnTransition:
@ La rete di protezione RESTA. Senza, perdere fa svenire il
@ giocatore e il gioco se lo porta via da solo, prima che lo
@ script possa dire che la corsa e' finita. La sconfitta la
@ gestiamo noi, subito sotto.
	setflag FLAG_NON_SVIENI
	special AvversarioDelTurno
	call SalaTorneo_EventScript_MettoFaccia
	end

SalaTorneo_EventScript_Avversario::
	lock
	faceplayer
	msgbox Torneo_Text_Aspetta, MSGBOX_DEFAULT
	release
	end

@ --- un turno del tabellone ---
SalaTorneo_EventScript_Turno::
	lockall
	special AvversarioDelTurno
	buffernumberstring 1, VAR_TORNEO_TURNO
	goto_if_eq VAR_TORNEO_TURNO, 0, SalaTorneo_EventScript_DiciQuarti
	goto_if_eq VAR_TORNEO_TURNO, 1, SalaTorneo_EventScript_DiciSemi
	msgbox Torneo_Text_Finale, MSGBOX_DEFAULT
	goto SalaTorneo_EventScript_Combatti

SalaTorneo_EventScript_DiciQuarti::
	msgbox Torneo_Text_Quarti, MSGBOX_DEFAULT
	goto SalaTorneo_EventScript_Combatti

SalaTorneo_EventScript_DiciSemi::
	msgbox Torneo_Text_Semi, MSGBOX_DEFAULT
SalaTorneo_EventScript_Combatti::
	closemessage
	call SalaTorneo_EventScript_Duello
	special GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, SalaTorneo_EventScript_Perso
@ vinto il turno: si cura e si va avanti
	msgbox Torneo_Text_TurnoVinto, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	addvar VAR_TORNEO_TURNO, 1
	goto_if_lt VAR_TORNEO_TURNO, 3, SalaTorneo_EventScript_Prossimo
	goto SalaTorneo_EventScript_Vinto

SalaTorneo_EventScript_Prossimo::
	special AvversarioDelTurno
	call SalaTorneo_EventScript_MettoFaccia
	removeobject 1
	clearflag FLAG_SFIDANTE_0
	addobject 1
	msgbox Torneo_Text_Prossimo, MSGBOX_DEFAULT
	releaseall
	end

@ --- hai vinto tutto ---
SalaTorneo_EventScript_Vinto::
	msgbox Torneo_Text_Vinto, MSGBOX_DEFAULT
	closemessage
	special PremioPromozione
	playfanfare MUS_OBTAIN_TMHM
	goto_if_eq VAR_RESULT, 0, SalaTorneo_EventScript_SenzaLeggendario
	msgbox Torneo_Text_Leggendario, MSGBOX_DEFAULT
SalaTorneo_EventScript_SenzaLeggendario::
	waitfanfare
	msgbox Torneo_Text_Promosso, MSGBOX_DEFAULT
	closemessage
@ e un passivo in regalo, per cominciare il secondo atto
	specialvar VAR_RESULT, TempoDelPassivo
	goto_if_eq VAR_RESULT, 0, SalaTorneo_EventScript_TornaACasa
	special ApriSchermataPassivo
	waitstate
	msgbox Palestra_Text_PassivoPreso, MSGBOX_DEFAULT
	closemessage
SalaTorneo_EventScript_TornaACasa::
	setvar VAR_TORNEO_TURNO, 9
	special SalvaLaPartita
	special TornaInPalestra
	waitstate
	end

@ --- hai perso: la corsa finisce qui ---
SalaTorneo_EventScript_Perso::
	msgbox Torneo_Text_Perso, MSGBOX_DEFAULT
	buffernumberstring 0, VAR_GIORNO
	buffernumberstring 1, VAR_VITTORIE
	msgbox Torneo_Text_Bilancio, MSGBOX_DEFAULT
	closemessage
	special SalvaLaPartita
	special FineDellaCorsa
	end

SalaTorneo_EventScript_MettoFaccia::
	goto_if_eq VAR_TORNEO_1, 0, SalaTorneo_EventScript_Faccia0
	goto_if_eq VAR_TORNEO_1, 1, SalaTorneo_EventScript_Faccia1
	goto_if_eq VAR_TORNEO_1, 2, SalaTorneo_EventScript_Faccia2
	goto_if_eq VAR_TORNEO_1, 3, SalaTorneo_EventScript_Faccia3
	goto_if_eq VAR_TORNEO_1, 4, SalaTorneo_EventScript_Faccia4
	goto_if_eq VAR_TORNEO_1, 5, SalaTorneo_EventScript_Faccia5
	goto_if_eq VAR_TORNEO_1, 6, SalaTorneo_EventScript_Faccia6
	goto_if_eq VAR_TORNEO_1, 7, SalaTorneo_EventScript_Faccia7
	return

SalaTorneo_EventScript_Faccia0::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_ROXANNE
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia1::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_BRAWLY
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia2::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_WATTSON
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia3::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_FLANNERY
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia4::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_NORMAN
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia5::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_WINONA
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia6::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_LIZA
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia7::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_JUAN
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_FattaFaccia::
	return

SalaTorneo_EventScript_Duello::
	goto_if_eq VAR_TORNEO_1, 0, SalaTorneo_EventScript_Duello0
	goto_if_eq VAR_TORNEO_1, 1, SalaTorneo_EventScript_Duello1
	goto_if_eq VAR_TORNEO_1, 2, SalaTorneo_EventScript_Duello2
	goto_if_eq VAR_TORNEO_1, 3, SalaTorneo_EventScript_Duello3
	goto_if_eq VAR_TORNEO_1, 4, SalaTorneo_EventScript_Duello4
	goto_if_eq VAR_TORNEO_1, 5, SalaTorneo_EventScript_Duello5
	goto_if_eq VAR_TORNEO_1, 6, SalaTorneo_EventScript_Duello6
	goto_if_eq VAR_TORNEO_1, 7, SalaTorneo_EventScript_Duello7
	return

SalaTorneo_EventScript_Duello0::
	trainerbattle_no_intro TRAINER_ROXANNE_5, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello1::
	trainerbattle_no_intro TRAINER_BRAWLY_5, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello2::
	trainerbattle_no_intro TRAINER_WATTSON_5, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello3::
	trainerbattle_no_intro TRAINER_FLANNERY_5, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello4::
	trainerbattle_no_intro TRAINER_NORMAN_5, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello5::
	trainerbattle_no_intro TRAINER_WINONA_5, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello6::
	trainerbattle_no_intro TRAINER_TATE_AND_LIZA_5, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello7::
	trainerbattle_no_intro TRAINER_JUAN_5, Torneo_Text_Sconfitto
	return

Torneo_Text_Quarti:
	.string "QUARTI DI FINALE.\p"
	.string "Dall'altra parte del campo c'e'\n{STR_VAR_1}.$"

Torneo_Text_Semi:
	.string "SEMIFINALE.\p"
	.string "{STR_VAR_1} ti aspetta.\nDa qui in giu' non si torna.$"

Torneo_Text_Finale:
	.string "FINALE.\p"
	.string "Sei arrivato fin qui. Manca\n{STR_VAR_1}.$"

Torneo_Text_TurnoVinto:
	.string "Passi il turno.\p"
	.string "Ti rimettono in sesto la squadra.\nNon puoi cambiarla: e' quella.$"

Torneo_Text_Prossimo:
	.string "Il prossimo e' {STR_VAR_1}.$"

Torneo_Text_Aspetta:
	.string "Quando sei pronto.$"

Torneo_Text_Sconfitto:
	.string "Non me l'aspettavo.$"

Torneo_Text_Vinto:
	.string "HAI VINTO IL TORNEO.\p"
	.string "Otto capipalestra, e in piedi\nsei rimasto tu.$"

Torneo_Text_Leggendario:
	.string "La Lega ti affida {STR_VAR_1}.$"

Torneo_Text_Promosso:
	.string "La tua palestra sale di grado.\p"
	.string "Da domani arriva gente piu' forte,\n"
	.string "e chi vince porta via di piu'.$"

Torneo_Text_Perso:
	.string "Sei fuori dal torneo.\p"
	.string "E fuori dal torneo vuol dire fuori.\nLa Lega ti revoca la palestra.$"

Torneo_Text_Bilancio:
	.string "Sei durato {STR_VAR_1} giornate,\n"
	.string "e hai vinto {STR_VAR_2} sfide.\p"
	.string "I tipi che hai aperto restano tuoi.\nRicominciamo.$"

