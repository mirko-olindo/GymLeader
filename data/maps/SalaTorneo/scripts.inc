@ GENERATO DA assets/tools/monta_torneo.py. NON SI MODIFICA A MANO:
@ il prossimo che lancia lo strumento cancella tutto senza dirlo.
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
@ PRIMA lo si vede salire sul ring. Partiva la lotta e basta, con
@ l'avversario fermo al bordo dello schermo: non si capiva nemmeno
@ chi fosse arrivato.
	call SalaTorneo_EventScript_EntraAvversario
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
@ vinto il turno: l'avversario se ne va, Gioi arriva e ti rimette
@ in sesto. La cura c'era gia', ma avveniva nel vuoto: adesso c'e'
@ qualcuno che attraversa la sala per farla.
	msgbox Torneo_Text_TurnoVinto, MSGBOX_DEFAULT
	closemessage
@ Un turno del torneo vale una vittoria come le altre: premio.
@ E chi hai battuto va segnato: e' cosi' che poi lo ritrovi al bar.
	special SegnaChiHaiBattuto
	addvar VAR_VITTORIE, 1
	call Palestra_EventScript_Premio
	call SalaTorneo_EventScript_GioiCura
	addvar VAR_TORNEO_TURNO, 1
	goto_if_lt VAR_TORNEO_TURNO, 3, SalaTorneo_EventScript_Prossimo
	goto SalaTorneo_EventScript_Vinto

SalaTorneo_EventScript_Prossimo::
@ Se ne va SOLO se ne arriva un altro: dopo l'ultima lotta resta sul
@ ring, perche' e' l'unico che ti ha visto vincere tutte e tre.
	call SalaTorneo_EventScript_EsceAvversario
	special AvversarioDelTurno
	call SalaTorneo_EventScript_MettoFaccia
@ Rinasce FUORI DALLO SCHERMO, al fondo della sala: lo sprite si
@ legge solo alla nascita, quindi il cambio di faccia va fatto
@ mentre nessuno guarda. Poi rientrera' camminando.
	removeobject 1
	clearflag FLAG_SFIDANTE_0
	addobject 1
	msgbox Torneo_Text_Prossimo, MSGBOX_DEFAULT
	releaseall
	end

@ --- la scena: chi entra, chi esce, chi cura -----------------

@ L'avversario sale sul ring. Entra dal fondo, si ferma a tre
@ caselle e ti guarda: e' il momento in cui capisci chi hai davanti.
SalaTorneo_EventScript_EntraAvversario::
	applymovement 1, SalaTorneo_Mov_SaliSulRing
	waitmovement 0
	applymovement LOCALID_PLAYER, SalaTorneo_Mov_GuardaDestra
	waitmovement 0
	return

@ Battuto, se ne torna da dove e' venuto.
SalaTorneo_EventScript_EsceAvversario::
	applymovement 1, SalaTorneo_Mov_ScendiDalRing
	waitmovement 0
	return

@ GIOI. Attraversa la sala, ti rimette in sesto, torna al suo posto.
SalaTorneo_EventScript_GioiCura::
	applymovement 2, SalaTorneo_Mov_GioiArriva
	waitmovement 0
	applymovement LOCALID_PLAYER, SalaTorneo_Mov_GuardaSinistra
	waitmovement 0
	msgbox Torneo_Text_Gioi, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	applymovement 2, SalaTorneo_Mov_GioiTorna
	waitmovement 0
	return

@ Le si puo' parlare anche fra un turno e l'altro.
SalaTorneo_EventScript_Funzionario::
	lock
	faceplayer
	msgbox Torneo_Text_Funzionario, MSGBOX_DEFAULT
	release
	end

SalaTorneo_EventScript_Gioi::
	lock
	faceplayer
	msgbox Torneo_Text_GioiFerma, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	release
	end

@ --- hai vinto tutto: la premiazione ---
@
@ Prima non succedeva niente: una riga di testo e via a casa. Tre
@ lotte per arrivarci meritano che qualcuno te lo dica in faccia.
SalaTorneo_EventScript_Vinto::
	fadedefaultbgm
	playbgm MUS_VICTORY_LEAGUE, 0
	msgbox Torneo_Text_Vinto, MSGBOX_DEFAULT
	closemessage
@ l'ultimo battuto resta li' e ti guarda, invece di sparire
	applymovement 1, SalaTorneo_Mov_Applaude
	waitmovement 0
@ il funzionario della Lega scende dal bordo campo
	applymovement 3, SalaTorneo_Mov_FunzionarioPremia
	waitmovement 0
	applymovement LOCALID_PLAYER, SalaTorneo_Mov_GuardaSu
	waitmovement 0
	buffernumberstring 0, VAR_GIORNO
	buffernumberstring 1, VAR_VITTORIE
	msgbox Torneo_Text_Cerimonia, MSGBOX_DEFAULT
	closemessage
@ Gioi si avvicina anche lei
	applymovement 2, SalaTorneo_Mov_GioiArriva
	waitmovement 0
	msgbox Torneo_Text_GioiComplimenti, MSGBOX_DEFAULT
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
	goto_if_eq VAR_TORNEO_1, 8, SalaTorneo_EventScript_Faccia8
	goto_if_eq VAR_TORNEO_1, 9, SalaTorneo_EventScript_Faccia9
	goto_if_eq VAR_TORNEO_1, 10, SalaTorneo_EventScript_Faccia10
	goto_if_eq VAR_TORNEO_1, 11, SalaTorneo_EventScript_Faccia11
	goto_if_eq VAR_TORNEO_1, 12, SalaTorneo_EventScript_Faccia12
	goto_if_eq VAR_TORNEO_1, 13, SalaTorneo_EventScript_Faccia13
	goto_if_eq VAR_TORNEO_1, 14, SalaTorneo_EventScript_Faccia14
	goto_if_eq VAR_TORNEO_1, 15, SalaTorneo_EventScript_Faccia15
	goto_if_eq VAR_TORNEO_1, 16, SalaTorneo_EventScript_Faccia16
	goto_if_eq VAR_TORNEO_1, 17, SalaTorneo_EventScript_Faccia17
	goto_if_eq VAR_TORNEO_1, 18, SalaTorneo_EventScript_Faccia18
	goto_if_eq VAR_TORNEO_1, 19, SalaTorneo_EventScript_Faccia19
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
SalaTorneo_EventScript_Faccia8::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_CACCIATORE
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia9::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_MAESTRA
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia10::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_JUSTINA
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia11::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_SCAVATORE
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia12::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_VECCHIO
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia13::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_UOMODEICORVI
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia14::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_SCAVATORE
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia15::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_SCAVATORE
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia16::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_CACCIATORE
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia17::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_STREGA
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia18::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_PITTRICE
	goto SalaTorneo_EventScript_FattaFaccia
SalaTorneo_EventScript_Faccia19::
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_MAESTRA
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
	goto_if_eq VAR_TORNEO_1, 8, SalaTorneo_EventScript_Duello8
	goto_if_eq VAR_TORNEO_1, 9, SalaTorneo_EventScript_Duello9
	goto_if_eq VAR_TORNEO_1, 10, SalaTorneo_EventScript_Duello10
	goto_if_eq VAR_TORNEO_1, 11, SalaTorneo_EventScript_Duello11
	goto_if_eq VAR_TORNEO_1, 12, SalaTorneo_EventScript_Duello12
	goto_if_eq VAR_TORNEO_1, 13, SalaTorneo_EventScript_Duello13
	goto_if_eq VAR_TORNEO_1, 14, SalaTorneo_EventScript_Duello14
	goto_if_eq VAR_TORNEO_1, 15, SalaTorneo_EventScript_Duello15
	goto_if_eq VAR_TORNEO_1, 16, SalaTorneo_EventScript_Duello16
	goto_if_eq VAR_TORNEO_1, 17, SalaTorneo_EventScript_Duello17
	goto_if_eq VAR_TORNEO_1, 18, SalaTorneo_EventScript_Duello18
	goto_if_eq VAR_TORNEO_1, 19, SalaTorneo_EventScript_Duello19
	return

SalaTorneo_EventScript_Duello0::
	trainerbattle_no_intro TRAINER_CAPO_1, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello1::
	trainerbattle_no_intro TRAINER_CAPO_2, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello2::
	trainerbattle_no_intro TRAINER_CAPO_3, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello3::
	trainerbattle_no_intro TRAINER_CAPO_4, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello4::
	trainerbattle_no_intro TRAINER_CAPO_5, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello5::
	trainerbattle_no_intro TRAINER_CAPO_6, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello6::
	trainerbattle_no_intro TRAINER_CAPO_7, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello7::
	trainerbattle_no_intro TRAINER_CAPO_8, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello8::
	trainerbattle_no_intro TRAINER_SFIDANTE_14, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello9::
	trainerbattle_no_intro TRAINER_SFIDANTE_15, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello10::
	trainerbattle_no_intro TRAINER_SFIDANTE_16, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello11::
	trainerbattle_no_intro TRAINER_SFIDANTE_17, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello12::
	trainerbattle_no_intro TRAINER_SFIDANTE_18, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello13::
	trainerbattle_no_intro TRAINER_SFIDANTE_19, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello14::
	trainerbattle_no_intro TRAINER_SFIDANTE_20, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello15::
	trainerbattle_no_intro TRAINER_SFIDANTE_21, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello16::
	trainerbattle_no_intro TRAINER_SFIDANTE_22, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello17::
	trainerbattle_no_intro TRAINER_SFIDANTE_23, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello18::
	trainerbattle_no_intro TRAINER_SFIDANTE_24, Torneo_Text_Sconfitto
	return

SalaTorneo_EventScript_Duello19::
	trainerbattle_no_intro TRAINER_SFIDANTE_25, Torneo_Text_Sconfitto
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
	.string "Passi il turno.$"

Torneo_Text_Gioi:
	.string "Fermo li', ci penso io.\p"
	.string "La squadra non puoi cambiarla,\nma almeno te la rimetto in piedi.$"

Torneo_Text_GioiFerma:
	.string "Vuoi che dia un'occhiata?\p"
	.string "Ecco fatto. Torna quando vuoi.$"

Torneo_Text_Prossimo:
	.string "Il prossimo e' {STR_VAR_1}.$"

Torneo_Text_Aspetta:
	.string "Quando sei pronto.$"

Torneo_Text_Sconfitto:
	.string "Non me l'aspettavo.$"

Torneo_Text_Cerimonia:
	.string "A nome della Lega.\p"
	.string "{PLAYER}, capopalestra da {STR_VAR_1} giorni,\n"
	.string "{STR_VAR_2} incontri vinti.\p"
	.string "Nessuno qui dentro ci era mai\narrivato al primo tentativo.$"

Torneo_Text_GioiComplimenti:
	.string "Te li ho rimessi in piedi tre volte\noggi.\p"
	.string "La quarta te la risparmio:\nhai vinto.$"

Torneo_Text_Funzionario:
	.string "Tre turni. Chi perde torna a casa.$"

Torneo_Text_Vinto:
	.string "HAI VINTO IL TORNEO.\p"
	.string "Otto capipalestra, e in piedi\nsei rimasto tu.$"

Torneo_Text_Leggendario:
	.string "La Lega ti affida {STR_VAR_1}.$"

@ --- i movimenti della scena ---

SalaTorneo_Mov_SaliSulRing:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_left
	step_end

SalaTorneo_Mov_ScendiDalRing:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

SalaTorneo_Mov_GioiArriva:
	walk_right
	walk_right
	face_right
	step_end

SalaTorneo_Mov_GioiTorna:
	walk_left
	walk_left
	face_right
	step_end

SalaTorneo_Mov_GuardaDestra:
	face_right
	step_end

SalaTorneo_Mov_GuardaSinistra:
	face_left
	step_end

SalaTorneo_Mov_GuardaSu:
	face_up
	step_end

SalaTorneo_Mov_Applaude:
	face_left
	delay_16
	emote_exclamation_mark
	step_end

SalaTorneo_Mov_FunzionarioPremia:
	walk_down
	walk_down
	walk_down
	walk_down
	face_down
	step_end

Torneo_Text_Promosso:
	.string "Da domani non ricevi piu' sfidanti\ne basta.\p"
	.string "Gli altri otto capipalestra hanno\nvisto cosa hai fatto qui.\p"
	.string "Verranno da te, uno per giornata,\na prendersi il posto.\p"
	.string "Se uno di loro ti batte in casa tua,\n"
	.string "la palestra passa di mano. Lo sanno\ntutti come funziona.$"

Torneo_Text_Perso:
	.string "Sei fuori dal torneo.\p"
	.string "E fuori dal torneo vuol dire fuori.\nLa Lega ti revoca la palestra.$"

Torneo_Text_Bilancio:
	.string "Sei durato {STR_VAR_1} giornate,\n"
	.string "e hai vinto {STR_VAR_2} sfide.\p"
	.string "I tipi che hai aperto restano tuoi.\nRicominciamo.$"

