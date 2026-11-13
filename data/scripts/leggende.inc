@ GENERATO da assets/tools/monta_leggende.py — le modifiche vanno li'.
@ Le leggende: ogni luogo ha due oggetti, il leggendario (VAR_E) e il
@ compagno (VAR_F). Il copione e' uno solo; cambia chi e' chi.

Leggende_EventScript_SkyPillar_Top::
	lock
	setvar VAR_0x8009, 3
	setvar VAR_0x800A, 4
	goto Leggende_EventScript_Incontro

Leggende_EventScript_SouthernIsland_Interior::
	lock
	setvar VAR_0x8009, 3
	setvar VAR_0x800A, 4
	goto Leggende_EventScript_Incontro

Leggende_EventScript_IslandCave::
	lock
	setvar VAR_0x8009, 2
	setvar VAR_0x800A, 3
	goto Leggende_EventScript_Incontro

Leggende_EventScript_DesertRuins::
	lock
	setvar VAR_0x8009, 2
	setvar VAR_0x800A, 3
	goto Leggende_EventScript_Incontro

Leggende_EventScript_AncientTomb::
	lock
	setvar VAR_0x8009, 2
	setvar VAR_0x800A, 3
	goto Leggende_EventScript_Incontro

Leggende_EventScript_CaveOfOrigin_B1F::
	lock
	setvar VAR_0x8009, 2
	setvar VAR_0x800A, 3
	goto Leggende_EventScript_Incontro

Leggende_EventScript_MarineCave_End::
	lock
	setvar VAR_0x8009, 2
	setvar VAR_0x800A, 3
	goto Leggende_EventScript_Incontro

Leggende_EventScript_TerraCave_End::
	lock
	setvar VAR_0x8009, 2
	setvar VAR_0x800A, 3
	goto Leggende_EventScript_Incontro

Leggende_EventScript_FarawayIsland_Interior::
	lock
	setvar VAR_0x8009, 2
	setvar VAR_0x800A, 3
	goto Leggende_EventScript_Incontro

Leggende_EventScript_BirthIsland_Exterior::
	lock
	setvar VAR_0x8009, 3
	setvar VAR_0x800A, 4
	goto Leggende_EventScript_Incontro

Leggende_EventScript_NavelRock_Top::
	lock
	setvar VAR_0x8009, 2
	setvar VAR_0x800A, 3
	goto Leggende_EventScript_Incontro

Leggende_EventScript_NavelRock_Bottom::
	lock
	setvar VAR_0x8009, 2
	setvar VAR_0x800A, 3
	goto Leggende_EventScript_Incontro

Leggende_EventScript_MtPyre_Summit::
	lock
	setvar VAR_0x8009, 9
	setvar VAR_0x800A, 10
	goto Leggende_EventScript_Incontro

Leggende_EventScript_MtChimney::
	lock
	setvar VAR_0x8009, 31
	setvar VAR_0x800A, 32
	goto Leggende_EventScript_Incontro

Leggende_EventScript_MeteorFalls_1F_1R::
	lock
	setvar VAR_0x8009, 11
	setvar VAR_0x800A, 12
	goto Leggende_EventScript_Incontro

Leggende_EventScript_NewMauville_Inside::
	lock
	setvar VAR_0x8009, 9
	setvar VAR_0x800A, 10
	goto Leggende_EventScript_Incontro

Leggende_EventScript_PetalburgWoods::
	lock
	setvar VAR_0x8009, 14
	setvar VAR_0x800A, 15
	goto Leggende_EventScript_Incontro

Leggende_EventScript_MirageTower_4F::
	lock
	setvar VAR_0x8009, 4
	setvar VAR_0x800A, 5
	goto Leggende_EventScript_Incontro

Leggende_EventScript_GraniteCave_StevensRoom::
	lock
	setvar VAR_0x8009, 2
	setvar VAR_0x800A, 3
	goto Leggende_EventScript_Incontro

@ --- IL COPIONE COMUNE: lo copia monta_leggende.py in fondo a leggende.inc ---
@ Entrando qui: VAR_0x8009 = il leggendario, VAR_0x800A = il compagno.

@ QualeProva: 0 scontro, 1 guardiani, 2 inseguimento, 3 coppia, 0xFF altrove
Leggende_EventScript_Incontro::
	specialvar VAR_RESULT, QualeProva
	goto_if_eq VAR_RESULT, 0xFF, Leggende_EventScript_Ombra
	goto_if_eq VAR_RESULT, 2, Leggende_EventScript_Fuga
	goto_if_eq VAR_RESULT, 1, Leggende_EventScript_Guardiani
	goto Leggende_EventScript_Lotta

@ Non e' il posto della voce: chi l'ha visto, l'ha visto altrove.
Leggende_EventScript_Ombra::
	msgbox Leggende_Text_Ombra, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_LEGGENDA_VIA
	setflag FLAG_COMPAGNO_VIA
	removeobject VAR_0x8009
	removeobject VAR_0x800A
	release
	end

@ INSEGUIMENTO: due volte scappa, la terza resta.
Leggende_EventScript_Fuga::
	specialvar VAR_RESULT, ProssimoNascondiglio
	goto_if_eq VAR_RESULT, FALSE, Leggende_EventScript_Lotta
	playmoncry VAR_0x8004, CRY_MODE_NORMAL
	applymovement VAR_0x8009, Leggende_Mov_Sobbalza
	waitmovement 0
	waitmoncry
	msgbox Leggende_Text_Scappa, MSGBOX_DEFAULT
	closemessage
	playse SE_FLEE
	removeobject VAR_0x8009
	setobjectxyperm VAR_0x8009, VAR_0x8005, VAR_0x8006
	clearflag FLAG_LEGGENDA_VIA
	addobject VAR_0x8009
	release
	end

@ GUARDIANI: prima loro, in doppio.
Leggende_EventScript_Guardiani::
	msgbox Leggende_Text_Guardiani, MSGBOX_DEFAULT
	closemessage
	special LottaGuardiani
	waitstate
	specialvar VAR_RESULT, GuardianiBattuti
	goto_if_eq VAR_RESULT, FALSE, Leggende_EventScript_Fallita
	msgbox Leggende_Text_GuardianiVia, MSGBOX_DEFAULT
	closemessage
	goto Leggende_EventScript_Lotta

Leggende_EventScript_Lotta::
	playmoncry VAR_0x8004, CRY_MODE_ENCOUNTER
	msgbox Leggende_Text_Eccolo, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	special LottaLeggenda
	waitstate
	specialvar VAR_RESULT, EsitoLeggenda
	goto_if_eq VAR_RESULT, 0, Leggende_EventScript_Fallita
	setflag FLAG_LEGGENDA_VIA
	setflag FLAG_COMPAGNO_VIA
	removeobject VAR_0x8009
	removeobject VAR_0x800A
	goto_if_eq VAR_RESULT, 2, Leggende_EventScript_Catturato
	playfanfare MUS_OBTAIN_ITEM
	msgbox Leggende_Text_Viene, MSGBOX_DEFAULT
	call Palestra_EventScript_ForseSquadraPiena
	goto Leggende_EventScript_ACasa

Leggende_EventScript_Catturato::
	msgbox Leggende_Text_Registrato, MSGBOX_DEFAULT
	goto Leggende_EventScript_ACasa

Leggende_EventScript_Fallita::
	setflag FLAG_LEGGENDA_VIA
	setflag FLAG_COMPAGNO_VIA
	removeobject VAR_0x8009
	removeobject VAR_0x800A
	msgbox Leggende_Text_Andato, MSGBOX_DEFAULT
Leggende_EventScript_ACasa::
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox Leggende_Text_ACasa, MSGBOX_DEFAULT
	closemessage
	special TornaInPalestra
	waitstate
	end

Leggende_Mov_Sobbalza:
	emote_exclamation_mark
	jump_in_place_down
	step_end

Leggende_Text_Ombra:
	.string "Un'ombra si allontana.\n"
	.string "La voce parlava di un altro posto.$"

Leggende_Text_Scappa:
	.string "{STR_VAR_1} ti ha visto!\n"
	.string "E' scappato via...$"

Leggende_Text_Guardiani:
	.string "Due Pokemon sbarrano la strada.\n"
	.string "Stanno proteggendo {STR_VAR_1}!$"

Leggende_Text_GuardianiVia:
	.string "I guardiani si fanno da parte.$"

Leggende_Text_Eccolo:
	.string "{STR_VAR_1} ti fissa.\n"
	.string "Vuole vedere quanto vali.$"

Leggende_Text_Viene:
	.string "{STR_VAR_1} ha deciso:\n"
	.string "viene con te!\p"
	.string "E' scritto nel registro delle\n"
	.string "leggende.$"

Leggende_Text_Registrato:
	.string "E' scritto nel registro delle\n"
	.string "leggende.$"

Leggende_Text_Andato:
	.string "{STR_VAR_1} se n'e' andato.\n"
	.string "Forse non eri ancora pronto.$"

Leggende_Text_ACasa:
	.string "Si torna in palestra.\n"
	.string "Domani si riapre.$"
