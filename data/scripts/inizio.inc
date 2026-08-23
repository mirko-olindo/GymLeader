@ IL PRIMO GIORNO — le scelte le ha gia' fatte la schermata di creazione.
@
@ Qui comincia il mestiere, e comincia da solo: il funzionario ti viene
@ incontro, spiega, e il primo sfidante entra senza che tu debba cercarlo.
@ La scena vera e' nella palestra (ogni pianta ha percorsi suoi): questo file
@ tiene i pezzi che sono uguali per tutte e sei.

@ --- aprire bottega: giorno uno, porta, coda ---
Inizio_EventScript_ApreBottega::
	setvar VAR_GIORNO, 1
	call Inizio_EventScript_ApriPorta
	call Palestra_EventScript_PreparaCoda
	call Coda_EventScript_Prepara
	@ il primo sfidante e' sempre lo stesso, il piu' facile: la prima volta
	@ si impara come si fa, non si perde
	setvar VAR_SFIDA_0, 0
	@ banco di prova: con PROVA_ELITE_SUBITO spento questo non fa niente
	special ProvaEliteInTesta
	call Coda_EventScript_MettoFacce
	@ le facce erano gia' state assegnate quando la mappa e' entrata, con le
	@ variabili ancora a zero: senza rinascere resterebbero quelle sbagliate
	call Coda_EventScript_RifaiFacce
	setflag FLAG_PALESTRA_APERTA
	setflag FLAG_TUTORIAL_FATTO
	return

@ --- il discorso del funzionario ---
Inizio_EventScript_Discorso::
	msgbox Palestra_Text_Tutorial1, MSGBOX_DEFAULT
	msgbox Palestra_Text_Tutorial2, MSGBOX_DEFAULT
	msgbox Palestra_Text_Tutorial3, MSGBOX_DEFAULT
	msgbox Palestra_Text_Tutorial4, MSGBOX_DEFAULT
	msgbox Inizio_Text_EccoIlPrimo, MSGBOX_DEFAULT
	closemessage
	return

@ La porta: MAP_DYNAMIC la fa tornare nella citta' che hai scelto.
Inizio_EventScript_ApriPorta::
	goto_if_eq VAR_CITTA, 0, Inizio_EventScript_Porta0
	goto_if_eq VAR_CITTA, 1, Inizio_EventScript_Porta1
	goto_if_eq VAR_CITTA, 2, Inizio_EventScript_Porta2
	goto_if_eq VAR_CITTA, 3, Inizio_EventScript_Porta3
	goto_if_eq VAR_CITTA, 4, Inizio_EventScript_Porta4
	return

Inizio_EventScript_Porta0::
	setdynamicwarp MAP_SLATEPORT_CITY, 10, 13
	return

Inizio_EventScript_Porta1::
	setdynamicwarp MAP_LILYCOVE_CITY, 39, 15
	return

Inizio_EventScript_Porta2::
	setdynamicwarp MAP_VERDANTURF_TOWN, 3, 8
	return

Inizio_EventScript_Porta3::
	setdynamicwarp MAP_FALLARBOR_TOWN, 8, 8
	return

Inizio_EventScript_Porta4::
	setdynamicwarp MAP_PACIFIDLOG_TOWN, 16, 14
	return

Inizio_Text_EccoIlPrimo:
	.string "E non ti faccio aspettare.\p"
	.string "Il primo e' gia' in fila.\n"
	.string "Resta al tuo posto: viene lui.$"

Inizio_Text_Aperta:
	.string "Cosi' funziona, tutti i giorni.\p"
	.string "Quando ne hai abbastanza chiamami,\n"
	.string "chiudiamo, e domattina torni al tuo\nposto: la fila si rifa' da sola.$"
