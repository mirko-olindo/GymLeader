@ IL MENU DI PROVA (src/prova.c). Scritto a mano, non generato.
@ Si apre dalla voce PROVA del menu Start, che c'e' solo con MODO_PROVA.

Prova_EventScript_Menu::
	lockall
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, Prova_Text_Rivale, Prova_Text_Fama, Prova_Text_Tipi, Prova_Text_Livelli, Prova_Text_Elite, Prova_Text_Sorpresa, Prova_Text_Voce, Prova_Text_Interr, Prova_Text_Passanti, Prova_Text_Esci
	switch VAR_RESULT
	case 0, Prova_EventScript_Rivale
	case 1, Prova_EventScript_Fama
	case 2, Prova_EventScript_Tipi
	case 3, Prova_EventScript_Livelli
	case 4, Prova_EventScript_Elite
	case 5, Prova_EventScript_Sorpresa
	case 6, Prova_EventScript_Voce
	case 7, Prova_EventScript_Interr
	case 8, Prova_EventScript_Passanti
Prova_EventScript_Fine::
	releaseall
	end

Prova_EventScript_Rivale::
	special ProvaRivale
	msgbox Prova_Text_Siediti, MSGBOX_DEFAULT
	goto Prova_EventScript_Fine

Prova_EventScript_Fama::
	special ProvaFama
	msgbox Prova_Text_Fatto, MSGBOX_DEFAULT
	goto Prova_EventScript_Fine

Prova_EventScript_Tipi::
	special ProvaTipi
	msgbox Prova_Text_Fatto, MSGBOX_DEFAULT
	goto Prova_EventScript_Fine

Prova_EventScript_Livelli::
	special AllenaSquadra
	special AllenaSquadra
	special AllenaSquadra
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox Prova_Text_Fatto, MSGBOX_DEFAULT
	goto Prova_EventScript_Fine

Prova_EventScript_Elite::
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, Prova_Text_E0, Prova_Text_E1, Prova_Text_E2, Prova_Text_E3, Prova_Text_E4, Prova_Text_E5, Prova_Text_E6, Prova_Text_E7, Prova_Text_E8, Prova_Text_E9, Prova_Text_E10, Prova_Text_E11
	goto_if_ge VAR_RESULT, 12, Prova_EventScript_Fine
	copyvar VAR_0x8004, VAR_RESULT
	special ProvaElite
	msgbox Prova_Text_Domani, MSGBOX_DEFAULT
	goto Prova_EventScript_Fine

Prova_EventScript_Sorpresa::
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, Prova_Text_S1, Prova_Text_S2, Prova_Text_S3, Prova_Text_S4, Prova_Text_S5, Prova_Text_S6, Prova_Text_S7
	goto_if_ge VAR_RESULT, 7, Prova_EventScript_Fine
	copyvar VAR_0x8004, VAR_RESULT
	addvar VAR_0x8004, 1
	special ProvaSorpresa
	msgbox Prova_Text_Siediti, MSGBOX_DEFAULT
	goto Prova_EventScript_Fine

Prova_EventScript_Interr::
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, Prova_Text_I1, Prova_Text_I2, Prova_Text_I3
	goto_if_ge VAR_RESULT, 3, Prova_EventScript_Fine
	copyvar VAR_0x8004, VAR_RESULT
	addvar VAR_0x8004, 1
	special ProvaInterruzione
	msgbox Prova_Text_DopoLotta, MSGBOX_DEFAULT
	goto Prova_EventScript_Fine

Prova_EventScript_Passanti::
	special ProvaPassanti
	msgbox Prova_Text_Domani, MSGBOX_DEFAULT
	goto Prova_EventScript_Fine

Prova_EventScript_Voce::
	releaseall
	lockall
	goto Palestra_EventScript_CartaVoce

Prova_Text_Rivale:
	.string "Rivale oggi$"
Prova_Text_Fama:
	.string "Fama 250, rispetto 120$"
Prova_Text_Tipi:
	.string "Tutti i tipi aperti$"
Prova_Text_Livelli:
	.string "Squadra +9 livelli$"
Prova_Text_Elite:
	.string "Elite a scelta$"
Prova_Text_Sorpresa:
	.string "Sorpresa a scelta$"
Prova_Text_Voce:
	.string "Spedizione subito$"
Prova_Text_Interr:
	.string "Interruzione a scelta$"
Prova_Text_I1:
	.string "Avvistamento$"
Prova_Text_I2:
	.string "Giornalista$"
Prova_Text_I3:
	.string "Autografo$"
Prova_Text_DopoLotta:
	.string "Fatto. Arriva dopo la prossima\n"
	.string "lotta.$"
Prova_Text_Passanti:
	.string "Domani fila di passanti$"
Prova_Text_Esci:
	.string "Esci$"
Prova_Text_E0:
	.string "MIRMO, Erba$"
Prova_Text_E1:
	.string "ODILLA, Psico$"
Prova_Text_E2:
	.string "JUSTINA, Buio$"
Prova_Text_E3:
	.string "DRAGO, Drago$"
Prova_Text_E4:
	.string "TITO, Lotta$"
Prova_Text_E5:
	.string "ALDA, Volante$"
Prova_Text_E6:
	.string "GERO, Terra$"
Prova_Text_E7:
	.string "PIETRO, Roccia$"
Prova_Text_E8:
	.string "NINO, Coleottero$"
Prova_Text_E9:
	.string "TOFFI, Veleno$"
Prova_Text_E10:
	.string "GELA, Ghiaccio$"
Prova_Text_E11:
	.string "PEPO, Normale$"
Prova_Text_S1:
	.string "Natale$"
Prova_Text_S2:
	.string "Capodanno$"
Prova_Text_S3:
	.string "Halloween$"
Prova_Text_S4:
	.string "Venerdi' 17$"
Prova_Text_S5:
	.string "Giorno luccicante$"
Prova_Text_S6:
	.string "Lo specchio$"
Prova_Text_S7:
	.string "Lettera dell'autore$"
Prova_Text_Fatto:
	.string "Fatto.$"
Prova_Text_Siediti:
	.string "Fatto. Siediti alla postazione:\n"
	.string "succede all'inizio della giornata.$"
Prova_Text_Domani:
	.string "Fatto. Arriva dalla prossima\n"
	.string "giornata.$"
