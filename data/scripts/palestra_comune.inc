@ GENERATO DA assets/tools/monta_palestre.py. NON SI MODIFICA A MANO:
@ il prossimo che lancia lo strumento cancella tutto senza dirlo.

@ Quello che c'e' in ogni palestra, di qualunque tipo sia.

@ --- il funzionario della Lega: e' lui a spiegarti il mestiere ---
Palestra_EventScript_Funzionario::
	lock
	faceplayer
@ prima di tutto: e' arrivato l'invito al torneo?
	goto_if_eq VAR_TORNEO, 1, Palestra_EventScript_OffriTorneo
	specialvar VAR_RESULT, TempoDelTorneo
	goto_if_ne VAR_RESULT, 0, Palestra_EventScript_Invito
	msgbox Palestra_Text_ChiudereOggi, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Palestra_EventScript_ChiudiGiornata
	buffernumberstring 0, VAR_GIORNO
	buffernumberstring 1, VAR_FAMA
	buffernumberstring 2, VAR_RISPETTO
	msgbox Palestra_Text_Rapporto, MSGBOX_DEFAULT
	release
	end

@ --- IL TORNEO: l'invito, e la partenza ---
Palestra_EventScript_Invito::
	setvar VAR_TORNEO, 1
	msgbox Palestra_Text_Invito, MSGBOX_DEFAULT
	release
	end

Palestra_EventScript_OffriTorneo::
	msgbox Palestra_Text_Andiamo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Palestra_EventScript_ForseDopo
	closemessage
	special SorteggiaTorneo
	special AvversarioDelTurno
	warp MAP_SALA_TORNEO, 4, 6
	waitstate
	end

Palestra_EventScript_ForseDopo::
	msgbox Palestra_Text_ForseDopo, MSGBOX_DEFAULT
	release
	end

@ --- il maestro: si rifanno le mosse ---
Palestra_EventScript_Maestro::
	lock
	faceplayer
	msgbox Palestra_Text_Maestro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Palestra_EventScript_Basta
Palestra_EventScript_ScegliMon::
	msgbox Palestra_Text_QualeMon, MSGBOX_DEFAULT
	special ChooseMonForMoveRelearner
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, Palestra_EventScript_Basta
	goto_if_eq VAR_0x8005, 0, Palestra_EventScript_NienteMosse
	msgbox Palestra_Text_QualeMossa, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	waitstate
	goto_if_eq VAR_0x8004, 0, Palestra_EventScript_ScegliMon
	release
	end

Palestra_EventScript_NienteMosse::
	msgbox Palestra_Text_NienteMosse, MSGBOX_DEFAULT
	release
	end

Palestra_EventScript_Basta::
	release
	end

@ --- IL PREMIO: a ogni vittoria si sceglie ---
@ La scelta si GUARDA, non si legge: ci pensa una schermata sua
@ (src/premio.c). Qui restano solo le parole prima e dopo.
Palestra_EventScript_Premio::
	special ApriSchermataPremio
	waitstate
	playfanfare MUS_OBTAIN_ITEM
	goto_if_eq VAR_RESULT, 1, Palestra_EventScript_PresoStrumento
	goto_if_eq VAR_0x8005, TRUE, Palestra_EventScript_PremioCromatico
	msgbox Palestra_Text_PresoMon, MSGBOX_DEFAULT
	goto Palestra_EventScript_ForseSquadraPiena

Palestra_EventScript_PremioCromatico::
	msgbox Palestra_Text_PresoCromatico, MSGBOX_DEFAULT

@ SQUADRA PIENA: si sceglie chi lasciare andare.
@ Il settimo veniva scritto sopra al primo della squadra, senza
@ chiedere e senza dirlo: te ne accorgevi molto dopo, cercando
@ qualcuno che non c'era piu'.
Palestra_EventScript_ForseSquadraPiena::
	goto_if_eq VAR_0x8007, 0, Palestra_EventScript_PremioFine
	waitfanfare
	closemessage
	msgbox Palestra_Text_SquadraPiena, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Palestra_EventScript_LoLasci
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, Palestra_EventScript_LoLasci
	special SostituisciConPremio
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_LoLasci
	msgbox Palestra_Text_Scambiato, MSGBOX_DEFAULT
	goto Palestra_EventScript_PremioFine

Palestra_EventScript_LoLasci::
	msgbox Palestra_Text_LoLasci, MSGBOX_DEFAULT
	goto Palestra_EventScript_PremioFine

@ LO STRUMENTO SI DA' SUBITO, se vuoi. Uno strumento che finisce in
@ borsa e' uno strumento che ti dimentichi: dopo cinque lotte non
@ ricordi piu' di averlo vinto.
Palestra_EventScript_PresoStrumento::
	msgbox Palestra_Text_PresoStrumento, MSGBOX_DEFAULT
	waitfanfare
	closemessage
@ ChoosePartyMon riscrive VAR_0x8004 col posto scelto: l'oggetto va
@ messo al sicuro prima, o si perde per strada.
	copyvar VAR_0x8006, VAR_0x8004
	msgbox Palestra_Text_DarloSubito, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Palestra_EventScript_PremioFine
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, Palestra_EventScript_PremioFine
	special DaiStrumentoAlMon
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_PremioFine
	msgbox Palestra_Text_Consegnato, MSGBOX_DEFAULT
Palestra_EventScript_PremioFine::
	waitfanfare
	closemessage
	return

@ OGNI CINQUE VITTORIE si presenta qualcuno per lo staff. Solo
@ dopo una vittoria: il premio della spedizione non conta.
Palestra_EventScript_ForseStaff::
	specialvar VAR_RESULT, TempoDelPassivo
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_NientePassivo
	special ApriSchermataPassivo
	waitstate
	playfanfare MUS_OBTAIN_TMHM
	msgbox Palestra_Text_PassivoPreso, MSGBOX_DEFAULT
	waitfanfare
	closemessage
Palestra_EventScript_NientePassivo::
	return

@ --- come finisce una sfida ---
@ Si arriva qui da dentro una call (la fila), quindi si TORNA:
@ con release/end la giornata si fermerebbe al primo incontro.
Palestra_EventScript_HaiVinto::
	addvar VAR_RISPETTO, 2
@ anche vincendo se ne parla, ma meno che perdendo
	addvar VAR_FAMA, 2
	addvar VAR_VITTORIE, 1
	msgbox Palestra_Text_Vinto, MSGBOX_DEFAULT
	closemessage
@ era l'asso? allora il premio e' quello raro
	special ModoPremioDopoLotta
	call Palestra_EventScript_Premio
	call Palestra_EventScript_ForseStaff
	return

@ Perdere costa: la medaglia se la porta via e il rispetto scende.
@ La fama pero' SALE — e' cosi' che si sparge la voce.
Palestra_EventScript_HaiPerso::
	addvar VAR_FAMA, 15
	goto_if_lt VAR_RISPETTO, 10, Palestra_EventScript_RispettoAZero
	subvar VAR_RISPETTO, 10
	goto Palestra_EventScript_DaiMedaglia

Palestra_EventScript_RispettoAZero::
	setvar VAR_RISPETTO, 0

Palestra_EventScript_DaiMedaglia::
	playse SE_FAILURE
	msgbox Palestra_Text_Perso, MSGBOX_DEFAULT
	closemessage
	return

@ --- l'infermiera: fra un incontro e l'altro rimette in sesto ---
@ Si chiama da dentro la fila, quindi torna.
Palestra_EventScript_Infermiera::
	msgbox Palestra_Text_Cura, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
@ SALVATAGGIO AUTOMATICO, dopo ogni incontro.
@ L'infermiera gira una volta per lotta, vinta o persa: e' il punto
@ giusto. Su una console portatile si spegne senza pensarci, e una
@ giornata da cinque lotte persa per una batteria e' una giornata di
@ troppo.
	special SalvaLaPartita
	msgbox Palestra_Text_Segnato, MSGBOX_DEFAULT
	closemessage
	return

@ e ci si puo' anche parlare, fra una giornata e l'altra
Palestra_EventScript_InfermieraParla::
	lock
	faceplayer
	msgbox Palestra_Text_CuraChiesta, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Palestra_EventScript_Basta
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	release
	end

@ --- chi aspetta il proprio turno ---
Palestra_EventScript_InFila::
	lock
	faceplayer
	msgbox Palestra_Text_InFila, MSGBOX_DEFAULT
	release
	end

@ Quanti sfidanti domani: uno sempre, gli altri se sei famoso.
@ La fila e' sempre di cinque: cinque sfide e la giornata e' finita.
Palestra_EventScript_PreparaCoda::
	clearflag FLAG_BACHECA_FATTA
	clearflag FLAG_RIVALE_OGGI
	clearflag FLAG_SORPRESA_OGGI
	clearflag FLAG_INTERRUZIONE_OGGI
	clearflag FLAG_MATTINA_FATTA
	clearflag FLAG_SFIDANTE_0
	clearflag FLAG_SFIDANTE_1
	clearflag FLAG_SFIDANTE_2
	clearflag FLAG_SFIDANTE_3
	clearflag FLAG_SFIDANTE_4
@ e ognuno al suo posto: ieri la fila era avanzata
	setobjectxyperm 1, 11, 11
	setobjectxyperm 2, 12, 11
	setobjectxyperm 3, 13, 11
	setobjectxyperm 4, 14, 11
	setobjectxyperm 5, 15, 11
	return

Palestra_EventScript_Tifoso::
	lock
	faceplayer
	msgbox Palestra_Text_Tifoso, MSGBOX_DEFAULT
	release
	end

@ --- il registro: a che punto sei ---
Palestra_EventScript_Registro::
	lockall
@ chi insiste col registro trova una pagina in piu'
	addvar VAR_TEMP_7, 1
	goto_if_unset FLAG_REGISTRO_SEGRETO, Palestra_EventScript_RegistroForse
Palestra_EventScript_RegistroNormale::
	buffernumberstring 0, VAR_GIORNO
	buffernumberstring 1, VAR_FAMA
	buffernumberstring 2, VAR_RISPETTO
	msgbox Palestra_Text_Registro, MSGBOX_DEFAULT
	releaseall
	end

@ --- LA PAUSA fra un incontro e l'altro ---
@ Come alla Torre Lotta: si tira il fiato, si mette in ordine la
@ squadra, si salva. Restituisce 1 se vuoi continuare subito.
@ UN MENU SOLO, non due domande di fila a ogni lotta: avanti,
@ squadra (riordina, oggetti, mosse dal riassunto: EiAL97), o ci si
@ ferma, salvando o no. B vale 'avanti'.
Palestra_EventScript_Pausa::
	message Palestra_Text_Pausa
	waitmessage
	dynmultichoice 18, 6, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, Palestra_Text_OpzAvanti, Palestra_Text_OpzSquadra, Palestra_Text_OpzSalva, Palestra_Text_OpzFermati
	goto_if_eq VAR_RESULT, 1, Palestra_EventScript_PausaSquadra
	goto_if_eq VAR_RESULT, 2, Palestra_EventScript_PausaSalva
	goto_if_eq VAR_RESULT, 3, Palestra_EventScript_PausaSenzaSalvare
	goto Palestra_EventScript_PausaSubito
Palestra_EventScript_PausaSquadra::
	closemessage
	special SistemaLaSquadra
	waitstate
	goto Palestra_EventScript_PausaSubito
Palestra_EventScript_PausaSalva::
	call Common_EventScript_SaveGame
Palestra_EventScript_PausaSenzaSalvare::
	msgbox Palestra_Text_QuandoVuoi, MSGBOX_DEFAULT
	closemessage
@ ci si alza: tornando sulla postazione la fila riparte (il
@ trigger scatta quando ci si SALE, non restandoci sopra)
	applymovement LOCALID_PLAYER, Palestra_Mov_AlzatiDalPosto
	waitmovement 0
@ La fila resta dov'e': quando riprendi posto ricomincia da qui.
	setvar VAR_FASE, 0
	setvar VAR_RESULT, 0
	return

Palestra_EventScript_PausaSubito::
	closemessage
	setvar VAR_RESULT, 1
	return

@ --- la giornata si chiude da sola quando la fila e' finita ---
@ Cinque sfide e basta: non c'e' niente da decidere, e non ha senso
@ farti attraversare la sala per dirlo al funzionario.
Palestra_EventScript_ChiudeDaSola::
	msgbox Palestra_Text_FilaFinita, MSGBOX_DEFAULT
	closemessage
@ ALLA LEGA le giornate si contano: sette e la corsa e' vinta.
@ Si conta SOLO qui, non nella chiusura a mano: chiudere a meta'
@ vuol dire non aver affrontato nessuno.
	specialvar VAR_RESULT, GiornataDiLega
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_GiornataNormale
	goto_if_ge VAR_RESULT, 7, Palestra_EventScript_Campione
	msgbox Palestra_Text_GiornataDiLega, MSGBOX_DEFAULT
	closemessage
Palestra_EventScript_GiornataNormale::
	addvar VAR_GIORNO, 1
	addvar VAR_FAMA, 1
	call Palestra_EventScript_PreparaCoda
	call Coda_EventScript_Prepara
	call Coda_EventScript_RifaiFacce
	call Common_EventScript_OutOfCenterPartyHeal
	setvar VAR_FASE, 0
	call Palestra_EventScript_DomaniSubito
	return

@ FINE GIORNATA: si chiede se ricominciare subito. Prima ci si alzava
@ e basta, e la giornata dopo partiva solo risalendo sulla casella
@ della postazione (i trigger scattano quando ci si SALE): nessuno
@ lo capiva. VAR_0x800B = 1: si riparte subito.
Palestra_EventScript_DomaniSubito::
	msgbox Palestra_Text_Domani, MSGBOX_DEFAULT
	msgbox Palestra_Text_RicominciamoSubito, MSGBOX_YESNO
	closemessage
	setvar VAR_0x800B, 1
	goto_if_eq VAR_RESULT, YES, Palestra_EventScript_DomaniSubitoSi
	setvar VAR_0x800B, 0
	msgbox Palestra_Text_RicominciaDopo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Palestra_Mov_AlzatiDalPosto
	waitmovement 0
Palestra_EventScript_DomaniSubitoSi::
	return

Palestra_EventScript_RegistroForse::
	goto_if_lt VAR_TEMP_7, 10, Palestra_EventScript_RegistroNormale
	setflag FLAG_REGISTRO_SEGRETO
	msgbox Palestra_Text_RegistroSegreto, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 3
	releaseall
	end

@ --- LA MATTINA: traguardi e obiettivo (src/traguardi.c) ---
Palestra_EventScript_Mattina::
@ una volta al giorno: dopo una pausa non si ripete (e i premi non
@ si ritirano due volte)
	goto_if_set FLAG_MATTINA_FATTA, Palestra_EventScript_MattinaFine
	setflag FLAG_MATTINA_FATTA
@ il torneo: prima bisognava parlare col funzionario per saperlo
	specialvar VAR_RESULT, TempoDelTorneo
	goto_if_eq VAR_RESULT, FALSE, Palestra_EventScript_MattinaPremi
	setvar VAR_TORNEO, 1
	special NumeriDelTorneo
	playfanfare MUS_OBTAIN_BADGE
	msgbox Palestra_Text_TorneoPronto, MSGBOX_DEFAULT
	waitfanfare
Palestra_EventScript_MattinaPremi::
	specialvar VAR_0x8008, TraguardoDelGiorno
	goto_if_eq VAR_0x8008, 1, Palestra_EventScript_TraguardoFama1
	goto_if_eq VAR_0x8008, 2, Palestra_EventScript_TraguardoFama2
	goto_if_eq VAR_0x8008, 3, Palestra_EventScript_TraguardoLeggenda
	goto_if_eq VAR_0x8008, 4, Palestra_EventScript_TraguardoLeggenda
Palestra_EventScript_MattinaObiettivo::
	special ObiettivoDelGiorno
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
Palestra_EventScript_MattinaFine::
	return

Palestra_EventScript_TraguardoFama1::
	msgbox Palestra_Text_Fama1, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, Palestra_EventScript_Fama1Piena
	giveitem ITEM_RARE_CANDY, 3
	goto Palestra_EventScript_MattinaObiettivo
Palestra_EventScript_Fama1Piena::
	special TraguardoFama1NonRitirato
	goto Palestra_EventScript_MattinaObiettivo
Palestra_EventScript_TraguardoFama2::
	msgbox Palestra_Text_Fama2, MSGBOX_DEFAULT
	closemessage
	setvar VAR_PREMIO, 3
	call Palestra_EventScript_Premio
	goto Palestra_EventScript_MattinaObiettivo
Palestra_EventScript_TraguardoLeggenda::
	msgbox Palestra_Text_TraguardoLeggenda, MSGBOX_DEFAULT
@ un premio, non una domanda: si parte (e niente fila oggi)
	special PreparaAvvistamento
	msgbox Palestra_Text_AvvistamentoPremio, MSGBOX_DEFAULT
	closemessage
	addvar VAR_GIORNO, 1
	call Palestra_EventScript_PreparaCoda
	call Coda_EventScript_Prepara
	call Coda_EventScript_RifaiFacce
	setvar VAR_FASE, 0
	special PartiPerLaLeggenda
	waitstate
	end

@ --- LE INTERRUZIONI: il funzionario arriva con una notizia ---
@ VAR_0x8008: 1 avvistamento, 2 giornalista, 3 autografo
Palestra_EventScript_Interruzione::
	goto_if_eq VAR_0x8008, 1, Palestra_EventScript_Avvistamento
	goto_if_eq VAR_0x8008, 2, Palestra_EventScript_Giornalista
	msgbox Palestra_Text_Autografo, MSGBOX_DEFAULT
	addvar VAR_FAMA, 5
	closemessage
	return

Palestra_EventScript_Avvistamento::
	special PreparaAvvistamento
	msgbox Palestra_Text_Avvistamento, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Palestra_EventScript_AvvistamentoNo
	msgbox Palestra_Text_SiParteSubito, MSGBOX_DEFAULT
	closemessage
@ la giornata finisce qui: chi era in fila torna domani
	addvar VAR_GIORNO, 1
	call Palestra_EventScript_PreparaCoda
	call Coda_EventScript_Prepara
	call Coda_EventScript_RifaiFacce
	setvar VAR_FASE, 0
	special PartiPerLaLeggenda
	waitstate
	end
Palestra_EventScript_AvvistamentoNo::
	msgbox Palestra_Text_AvvistamentoNo, MSGBOX_DEFAULT
	closemessage
	return

Palestra_EventScript_Giornalista::
	msgbox Palestra_Text_Giornalista, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Palestra_EventScript_GiornalistaUmile
	addvar VAR_FAMA, 15
	goto_if_lt VAR_RISPETTO, 5, Palestra_EventScript_GiornalistaZero
	subvar VAR_RISPETTO, 5
	goto Palestra_EventScript_GiornalistaSpaccone
Palestra_EventScript_GiornalistaZero::
	setvar VAR_RISPETTO, 0
Palestra_EventScript_GiornalistaSpaccone::
	msgbox Palestra_Text_GiornalistaSi, MSGBOX_DEFAULT
	closemessage
	return
Palestra_EventScript_GiornalistaUmile::
	addvar VAR_RISPETTO, 5
	msgbox Palestra_Text_GiornalistaNo, MSGBOX_DEFAULT
	closemessage
	return

@ --- LE SORPRESE: cosa sono sta in design/segreti.md ---
Palestra_EventScript_Sorpresa::
	specialvar VAR_0x8008, SorpresaDelGiorno
	goto_if_eq VAR_0x8008, 1, Palestra_EventScript_SorpresaNatale
	goto_if_eq VAR_0x8008, 2, Palestra_EventScript_SorpresaCapodanno
	goto_if_eq VAR_0x8008, 3, Palestra_EventScript_SorpresaHalloween
	goto_if_eq VAR_0x8008, 4, Palestra_EventScript_SorpresaVenerdi
	goto_if_eq VAR_0x8008, 5, Palestra_EventScript_SorpresaLuccica
	goto_if_eq VAR_0x8008, 6, Palestra_EventScript_SorpresaSpecchio
	goto_if_eq VAR_0x8008, 7, Palestra_EventScript_SorpresaAutore
	return

Palestra_EventScript_SorpresaNatale::
	playfanfare MUS_OBTAIN_ITEM
	msgbox Palestra_Text_Natale, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	setvar VAR_PREMIO, 3
	call Palestra_EventScript_Premio
	return

Palestra_EventScript_SorpresaCapodanno::
	playfanfare MUS_LEVEL_UP
	msgbox Palestra_Text_Capodanno, MSGBOX_DEFAULT
	waitfanfare
	addvar VAR_FAMA, 25
	addvar VAR_RISPETTO, 5
	closemessage
	return

Palestra_EventScript_SorpresaHalloween::
	msgbox Palestra_Text_Halloween, MSGBOX_DEFAULT
	closemessage
	special RegaloDiHalloween
	playfanfare MUS_OBTAIN_ITEM
	msgbox Palestra_Text_PresoCromatico, MSGBOX_DEFAULT
	call Palestra_EventScript_ForseSquadraPiena
	return

Palestra_EventScript_SorpresaVenerdi::
	msgbox Palestra_Text_Venerdi17, MSGBOX_DEFAULT
	closemessage
	return

Palestra_EventScript_SorpresaLuccica::
	playse SE_SHINY
	msgbox Palestra_Text_Luccica, MSGBOX_DEFAULT
	closemessage
	return

Palestra_EventScript_SorpresaAutore::
	msgbox Palestra_Text_Autore, MSGBOX_DEFAULT
	closemessage
	special RegaloDellAutore
	playfanfare MUS_OBTAIN_ITEM
	msgbox Palestra_Text_PresoCromatico, MSGBOX_DEFAULT
	call Palestra_EventScript_ForseSquadraPiena
	return

@ LO SPECCHIO: entra qualcuno identico a te, con la tua squadra
Palestra_EventScript_SorpresaSpecchio::
	msgbox Palestra_Text_SpecchioBussa, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_CAMPIONE_VIA
	addobject 14
	applymovement 14, Palestra_Mov_CampioneSale
	waitmovement 0
	applymovement LOCALID_PLAYER, Palestra_Mov_GuardaCampione
	waitmovement 0
	msgbox Palestra_Text_Specchio1, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_0x8009, 2, Palestra_EventScript_SpecchioF
	cleartrainerflag TRAINER_SPECCHIO_M
	trainerbattle_no_intro TRAINER_SPECCHIO_M, Palestra_Text_SpecchioBattuto
	goto Palestra_EventScript_SpecchioDopo
Palestra_EventScript_SpecchioF::
	cleartrainerflag TRAINER_SPECCHIO_F
	trainerbattle_no_intro TRAINER_SPECCHIO_F, Palestra_Text_SpecchioBattuto
Palestra_EventScript_SpecchioDopo::
	specialvar VAR_RESULT, EsitoSpecchio
	goto_if_eq VAR_RESULT, 1, Palestra_EventScript_SpecchioVinto
	msgbox Palestra_Text_SpecchioPerso, MSGBOX_DEFAULT
	goto Palestra_EventScript_SpecchioVia
Palestra_EventScript_SpecchioVinto::
	call Palestra_EventScript_EsultaComune
	msgbox Palestra_Text_SpecchioVinto, MSGBOX_DEFAULT
Palestra_EventScript_SpecchioVia::
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	applymovement 14, Palestra_Mov_CampioneEsce
	waitmovement 0
	removeobject 14
	setflag FLAG_CAMPIONE_VIA
	return

@ --- IL RIVALE: entra dalla porta del Campione (mai insieme) ---
Palestra_EventScript_Rivale::
	specialvar VAR_0x8008, OggiRivale
	goto_if_eq VAR_0x8008, 0, Palestra_EventScript_RivaleNo
	msgbox Palestra_Text_RivaleBussa, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_CAMPIONE_VIA
	addobject 14
	applymovement 14, Palestra_Mov_CampioneSale
	waitmovement 0
	applymovement LOCALID_PLAYER, Palestra_Mov_GuardaCampione
	waitmovement 0
	msgbox Palestra_Text_Rivale1, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_0x8008, 2, Palestra_EventScript_RivaleF
	cleartrainerflag TRAINER_RIVALE_M
	trainerbattle_no_intro TRAINER_RIVALE_M, Palestra_Text_RivaleBattuto
	goto Palestra_EventScript_RivaleDopo
Palestra_EventScript_RivaleF::
	cleartrainerflag TRAINER_RIVALE_F
	trainerbattle_no_intro TRAINER_RIVALE_F, Palestra_Text_RivaleBattuto
Palestra_EventScript_RivaleDopo::
	specialvar VAR_RESULT, EsitoRivale
	goto_if_eq VAR_RESULT, 1, Palestra_EventScript_RivaleVinto
	msgbox Palestra_Text_RivalePerso, MSGBOX_DEFAULT
	goto Palestra_EventScript_RivaleVia
Palestra_EventScript_RivaleVinto::
	call Palestra_EventScript_EsultaComune
	msgbox Palestra_Text_RivaleVinto, MSGBOX_DEFAULT
Palestra_EventScript_RivaleVia::
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	applymovement 14, Palestra_Mov_CampioneEsce
	waitmovement 0
	removeobject 14
	setflag FLAG_CAMPIONE_VIA
Palestra_EventScript_RivaleNo::
	return

Palestra_EventScript_EsultaComune::
	applymovement 15, Palestra_Mov_EsultaComune
	applymovement 16, Palestra_Mov_EsultaComune
	applymovement 17, Palestra_Mov_EsultaComune
	waitmovement 0
	return

@ --- IL CAMPIONE: l'ultima porta della corsa ---
@ Sette giornate alla Lega senza cadere, e alla fine della settima
@ bussa lui. Batterlo vince la corsa; perdere la chiude, come ogni
@ sconfitta alla Lega.
Palestra_EventScript_Campione::
	msgbox Palestra_Text_CampioneArriva, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	playbgm MUS_ENCOUNTER_CHAMPION, FALSE
	clearflag FLAG_CAMPIONE_VIA
	setvar VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_WALLACE
@ la sala trema, e tutti si girano verso la porta
	applymovement 15, Palestra_Mov_GuardaPorta
	applymovement 16, Palestra_Mov_GuardaPorta
	applymovement 17, Palestra_Mov_GuardaPorta
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	addobject 14
	applymovement 14, Palestra_Mov_CampioneSale
	waitmovement 0
	applymovement LOCALID_PLAYER, Palestra_Mov_GuardaCampione
	waitmovement 0
	msgbox Palestra_Text_Campione1, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_WALLACE
	trainerbattle_no_intro TRAINER_WALLACE, Palestra_Text_CampioneBattuto
	special GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, Palestra_EventScript_CampionePerso
	msgbox Palestra_Text_Campione2, MSGBOX_DEFAULT
	closemessage
	goto Palestra_EventScript_CorsaVinta

Palestra_EventScript_CampionePerso::
	msgbox Palestra_Text_CampionePerso, MSGBOX_DEFAULT
	buffernumberstring 0, VAR_GIORNO
	buffernumberstring 1, VAR_VITTORIE
	msgbox Coda_Text_BilancioFinale, MSGBOX_DEFAULT
	closemessage
	special SalvaLaPartita
	special FineDellaCorsa
	end

@ --- SETTE GIORNATE ALLA LEGA: la corsa e' finita, e bene ---
Palestra_EventScript_CorsaVinta::
	fadedefaultbgm
	playbgm MUS_HALL_OF_FAME, 0
	msgbox Palestra_Text_VintaUno, MSGBOX_DEFAULT
	buffernumberstring 0, VAR_GIORNO
	buffernumberstring 1, VAR_VITTORIE
	msgbox Palestra_Text_VintaDue, MSGBOX_DEFAULT
	msgbox Palestra_Text_VintaTre, MSGBOX_DEFAULT
	closemessage
	special SalvaLaPartita
	special VittoriaDellaCorsa
	end

@ --- chiudere la giornata a mano, dal funzionario ---
Palestra_EventScript_ChiudiGiornata::
	lockall
	msgbox Palestra_Text_Chiudi, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Palestra_EventScript_BastaTutto
	closemessage
	addvar VAR_GIORNO, 1
	addvar VAR_FAMA, 1
	call Palestra_EventScript_PreparaCoda
	call Coda_EventScript_Prepara
	call Coda_EventScript_RifaiFacce
	call Common_EventScript_OutOfCenterPartyHeal
	setvar VAR_FASE, 0
	msgbox Palestra_Text_Domani, MSGBOX_DEFAULT
	closemessage
@ TI ALZI DALLA POSTAZIONE. La giornata dopo la fa partire il
@ trigger sulla casella della postazione, e i trigger scattano solo
@ quando ci si SALE: restandoci fermi sopra non succede niente.
	applymovement LOCALID_PLAYER, Palestra_Mov_AlzatiDalPosto
	waitmovement 0
Palestra_EventScript_BastaTutto::
	releaseall
	end

@ --- LA BACHECA ---
@ Restituisce in VAR_RESULT 1 se la carta ha chiuso la giornata.
Palestra_EventScript_Bacheca::
	goto_if_set FLAG_BACHECA_FATTA, Palestra_EventScript_BachecaNo
@ I PRIMI GIORNI SI IMPARA IL MESTIERE: la bacheca arriva il terzo,
@ e la prima volta il funzionario spiega a cosa serve.
	goto_if_lt VAR_GIORNO, 3, Palestra_EventScript_BachecaNo
@ a giornata cominciata non si cambia programma
	goto_if_set FLAG_SFIDANTE_0, Palestra_EventScript_BachecaNo
@ alla Lega (atto III) non si sceglie: bussano e basta
	specialvar VAR_RESULT, AttoCorrente
	goto_if_eq VAR_RESULT, 3, Palestra_EventScript_BachecaNo
	goto_if_set FLAG_BACHECA_SPIEGATA, Palestra_EventScript_BachecaGiaSpiegata
	setflag FLAG_BACHECA_SPIEGATA
	msgbox Palestra_Text_BachecaNovita, MSGBOX_DEFAULT
Palestra_EventScript_BachecaGiaSpiegata::
	msgbox Palestra_Text_Bacheca, MSGBOX_DEFAULT
	closemessage
	special ApriBacheca
	waitstate
	goto_if_eq VAR_RESULT, 1, Palestra_EventScript_CartaAsso
	goto_if_eq VAR_RESULT, 2, Palestra_EventScript_CartaAllenamento
	goto_if_eq VAR_RESULT, 3, Palestra_EventScript_CartaSpedizione
	goto_if_eq VAR_RESULT, 4, Palestra_EventScript_CartaVoce
Palestra_EventScript_BachecaNo::
	setvar VAR_RESULT, 0
	return

Palestra_EventScript_CartaAsso::
	special MettiAsso
	call Coda_EventScript_MettoFacce
	call Coda_EventScript_RifaiFacce
	msgbox Palestra_Text_CartaAsso, MSGBOX_DEFAULT
	closemessage
	setvar VAR_RESULT, 0
	return

Palestra_EventScript_CartaAllenamento::
	msgbox Palestra_Text_CartaAllenamento, MSGBOX_DEFAULT
	closemessage
	special AllenaSquadra
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox Palestra_Text_Allenati, MSGBOX_DEFAULT
	closemessage
	goto Palestra_EventScript_ChiusaPerOggi

Palestra_EventScript_CartaSpedizione::
	msgbox Palestra_Text_CartaSpedizione, MSGBOX_DEFAULT
	closemessage
	setvar VAR_PREMIO, 1
	call Palestra_EventScript_Premio
	goto Palestra_EventScript_ChiusaPerOggi

Palestra_EventScript_CartaVoce::
	msgbox Palestra_Text_CartaVoce, MSGBOX_DEFAULT
	closemessage
@ LA SPEDIZIONE: tre voci, se ne sceglie una e si parte. Il giorno
@ passa (come porte chiuse); al ritorno si rientra dalla porta.
	special ApriVoci
	waitstate
	msgbox Palestra_Text_SiParte, MSGBOX_DEFAULT
	closemessage
	addvar VAR_GIORNO, 1
	call Palestra_EventScript_PreparaCoda
	call Coda_EventScript_Prepara
	call Coda_EventScript_RifaiFacce
	setvar VAR_FASE, 0
	special PartiPerLaLeggenda
	waitstate
	end

@ La palestra oggi non apre: il giorno passa senza fila.
Palestra_EventScript_ChiusaPerOggi::
	addvar VAR_GIORNO, 1
	call Palestra_EventScript_PreparaCoda
	call Coda_EventScript_Prepara
	call Coda_EventScript_RifaiFacce
	call Common_EventScript_OutOfCenterPartyHeal
	setvar VAR_FASE, 0
	call Palestra_EventScript_DomaniSubito
	setvar VAR_RESULT, 1
	return

@ --- LE SPIE: lo staff racconta chi sta per salire ---
@ VAR_0x8004 = il posto in fila. Senza staff non si sa niente.
Palestra_EventScript_Spie::
	specialvar VAR_RESULT, InfoProssimo
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_SpieNo
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
Palestra_EventScript_SpieNo::
	return

Palestra_EventScript_Staff0::
	lock
	faceplayer
	msgbox Palestra_Text_Staff0, MSGBOX_DEFAULT
	release
	end

Palestra_EventScript_Staff1::
	lock
	faceplayer
	msgbox Palestra_Text_Staff1, MSGBOX_DEFAULT
	release
	end

Palestra_EventScript_Staff2::
	lock
	faceplayer
	msgbox Palestra_Text_Staff2, MSGBOX_DEFAULT
	release
	end

Palestra_EventScript_Staff3::
	lock
	faceplayer
	msgbox Palestra_Text_Staff3, MSGBOX_DEFAULT
	release
	end

Palestra_EventScript_Staff4::
	lock
	faceplayer
	msgbox Palestra_Text_Staff4, MSGBOX_DEFAULT
	release
	end

@ --- la soglia: si esce verso la citta' scelta ---
Palestra_EventScript_Esci::
	lockall
@ fuori il primo della squadra torna a seguirti
	clearflag FLAG_SEGUACE_VIA
@ Arma la porta in citta', se no da fuori non si rientra piu'.
	special ArmaLaPortaDiCasa
	goto_if_eq VAR_CITTA, 0, Palestra_EventScript_Verso0
	goto_if_eq VAR_CITTA, 1, Palestra_EventScript_Verso1
	goto_if_eq VAR_CITTA, 2, Palestra_EventScript_Verso2
	goto_if_eq VAR_CITTA, 3, Palestra_EventScript_Verso3
	goto_if_eq VAR_CITTA, 4, Palestra_EventScript_Verso4
	releaseall
	end

Palestra_EventScript_Verso0::
	warp MAP_SLATEPORT_CITY, 10, 13
	waitstate
	end

Palestra_EventScript_Verso1::
	warp MAP_LILYCOVE_CITY, 39, 15
	waitstate
	end

Palestra_EventScript_Verso2::
	warp MAP_VERDANTURF_TOWN, 3, 8
	waitstate
	end

Palestra_EventScript_Verso3::
	warp MAP_FALLARBOR_TOWN, 8, 8
	waitstate
	end

Palestra_EventScript_Verso4::
	warp MAP_PACIFIDLOG_TOWN, 16, 14
	waitstate
	end

Palestra_Text_Tutorial1:
	.string "Benvenuto. Sono il funzionario\nche la Lega ti ha assegnato.\p"
	.string "Qualche anno fa Hoenn ha visto il\n"
	.string "mare e la terra farsi la guerra.\p"
	.string "Ce la siamo cavata. E da allora la\n"
	.string "gente ha voglia di lottare.\p"
	.string "Cosi' la Lega apre palestre nuove,\n"
	.string "in citta' che non ne hanno mai\l"
	.string "avuta una. Questa e' la tua.\p"
	.string "Il mestiere e' semplice da dire\ne difficile da fare: la gente viene\l"
	.string "a sfidarti, e tu decidi chi merita\lla medaglia.$"

Palestra_Text_Tutorial2:
	.string "Ogni mattina c'e' la bacheca: decidi\n"
	.string "cosa fare della giornata.\p"
	.string "Chiudere, uscire, allenarsi costa\n"
	.string "FAMA. E la fama, mi dispiace dirtelo,\p"
	.string "sale soprattutto quando PERDI.$"

Palestra_Text_Tutorial3:
	.string "Il RISPETTO e' l'altra faccia.\p"
	.string "Sale quando non dai la medaglia.\n"
	.string "Con piu' rispetto i premi migliorano,\p"
	.string "e certe voci arrivano solo a chi\n"
	.string "se l'e' guadagnato.$"

Palestra_Text_Tutorial4:
	.string "Quindi ricordati questo.\p"
	.string "Ti servono sfidanti per crescere,\n"
	.string "e per averne devi perdere ogni tanto.\p"
	.string "Un capopalestra imbattuto\nnon ha nessuno con cui allenarsi.$"

Palestra_Text_Rapporto:
	.string "Giorno {STR_VAR_1}.\p"
	.string "Fama {STR_VAR_2}, rispetto {STR_VAR_3}.\n"
	.string "Tenga duro.$"

Palestra_Text_Maestro:
	.string "Insegno le mosse dimenticate,\ne quelle mai imparate.\p"
	.string "Ti serve?$"

Palestra_Text_QualeMon:
	.string "A quale?$"

Palestra_Text_QualeMossa:
	.string "Quale mossa?$"

Palestra_Text_NienteMosse:
	.string "Questo non ha niente\nda ricordare.$"

Palestra_Text_Vinto:
	.string "Non passa.\p"
	.string "La medaglia resta tua, e in giro\nlo verranno a sapere.$"

Palestra_Text_Perso:
	.string "Ti tocca dargliela.\p"
	.string "Se ne va con la tua medaglia, e stasera\n"
	.string "meta' citta' sapra' che si puo' fare.$"

Palestra_Text_Registro:
	.string "REGISTRO DELLA PALESTRA\p"
	.string "Giorno {STR_VAR_1}.\n"
	.string "Fama {STR_VAR_2} · Rispetto {STR_VAR_3}$"

Palestra_Text_Chiudi:
	.string "La giornata e' finita.\p"
	.string "Chiudi e vai a dormire?$"

Palestra_Text_Domani:
	.string "Domani e' un altro giorno,\ne un'altra coda.$"

Palestra_Text_PremioMon:
	.string "Un Pokemon$"

Palestra_Text_PremioItem:
	.string "Uno strumento$"

Palestra_Text_PresoMon:
	.string "E' arrivato {STR_VAR_1}.$"

Palestra_Text_PresoCromatico:
	.string "E' arrivato {STR_VAR_1}.\p"
	.string "Ha i colori sbagliati... o giusti.\n"
	.string "Questo qui e' nato perfetto.$"

Palestra_Text_PassivoPreso:
	.string "{STR_VAR_1}\nentra nello staff.\p"
	.string "Da domani lo trovi a bordo campo, e\n"
	.string "ti dice chi c'e' in fila.$"

Palestra_Text_Bacheca:
	.string "Prima di aprire, la bacheca.\n"
	.string "Cosa si fa oggi?$"

Palestra_Text_CartaAsso:
	.string "C'e' uno fuori scala, in fila.\p"
	.string "Non si sa quale. Si sa che e' forte.$"

Palestra_Text_CartaAllenamento:
	.string "Porte chiuse. Oggi ci si allena\n"
	.string "fra di noi, e basta.$"

Palestra_Text_Allenati:
	.string "Tutta la squadra e' salita\n"
	.string "di tre livelli.$"

Palestra_Text_CartaSpedizione:
	.string "La palestra resta chiusa.\p"
	.string "Fuori, nell'erba alta di Hoenn,\n"
	.string "c'e' chi aspetta un capopalestra.$"

Palestra_Text_CartaVoce:
	.string "Se ne parla da giorni, in citta'.\p"
	.string "Lo raccontano solo a chi si e'\n"
	.string "fatto rispettare. Tu, per esempio.$"

Palestra_Text_SiParte:
	.string "{STR_VAR_1}, dicono.\n"
	.string "Il posto: {STR_VAR_2}.\p"
	.string "{STR_VAR_3}\p"
	.string "Se perdi o scappi, torni qui\n"
	.string "curato. Oggi palestra chiusa: si parte!$"

Palestra_Text_Staff0:
	.string "Colpisci per primo e colpisci forte.\nIl resto e' chiacchiera.$"

Palestra_Text_Staff1:
	.string "Ne ho viste tante. Questa palestra\nregge. Tu reggi?$"

Palestra_Text_Staff2:
	.string "Ogni colpo che dai ti torna un po'.\nNon chiedermi come.$"

Palestra_Text_Staff3:
	.string "Guardo. Li guardo tutti, in fila.\nE poi ti dico.$"

Palestra_Text_Staff4:
	.string "Prima dell'alba, giro del porto.\nI tuoi Pokemon me lo chiedono.$"

Palestra_Text_GiornataDiLega:
	.string "Giornata {STR_VAR_1} di {STR_VAR_2}\nalla Lega.\p"
	.string "Sei ancora in piedi.$"

Palestra_Text_VintaUno:
	.string "Sette giornate.\p"
	.string "Sette volte cinque avversari che\navevano tutti un nome.\p"
	.string "E nessuno che ti abbia buttato giu'.$"

Palestra_Text_VintaDue:
	.string "{STR_VAR_1} giorni dietro quel banco.\n{STR_VAR_2} incontri vinti.\p"
	.string "Sei arrivato qui che non ti\nconosceva nessuno.$"

Palestra_Text_VintaTre:
	.string "La palestra resta tua.\p"
	.string "Domani ne apre un altra, da un altra\nparte, con un altro tipo.\p"
	.string "Quello che hai aperto tu, pero',\nresta aperto.$"

Palestra_Text_CampioneArriva:
	.string "Aspetta. Non chiudere.\p"
	.string "C'e' ancora qualcuno alla porta,\n"
	.string "e non e' uno qualunque.$"

Palestra_Text_Campione1:
	.string "Sono Adriano. Il Campione, dicono.\p"
	.string "Sette giornate alla Lega senza\n"
	.string "cadere. In Hoenn se ne parla.\p"
	.string "Non sono venuto a toglierti niente.\n"
	.string "Sono venuto a vedere se e' vero.$"

Palestra_Text_CampioneBattuto:
	.string "Allora e' vero.$"

Palestra_Text_Campione2:
	.string "Ho cominciato anch'io dietro un\n"
	.string "banco come il tuo, a Ceneride.\p"
	.string "Il titolo adesso e' tuo. Difenderlo\n"
	.string "e' un altro mestiere. Buona fortuna.$"

Palestra_Text_CampionePerso:
	.string "Sette giornate, e l'ottava era la mia.\p"
	.string "Torna quando vuoi. Il Parco Lotta\n"
	.string "si ricordera' di te.$"

Palestra_Text_Segnato:
	.string "La Lega ha segnato l'incontro.$"

Palestra_Text_SquadraPiena:
	.string "Ma la tua squadra e' al completo.\p"
	.string "Vuoi far posto a {STR_VAR_1}?$"

Palestra_Text_Scambiato:
	.string "{STR_VAR_2} saluta,\ne {STR_VAR_1} prende il suo posto.$"

Palestra_Text_LoLasci:
	.string "{STR_VAR_1} se ne va per la sua strada.\p"
	.string "Capita. La squadra e' quella.$"

Palestra_Text_DarloSubito:
	.string "Lo dai subito a qualcuno?$"

Palestra_Text_Consegnato:
	.string "{STR_VAR_1} adesso tiene\n{STR_VAR_2}.$"

Palestra_Text_PresoStrumento:
	.string "Hai preso {STR_VAR_1}.$"

Palestra_Text_Invito:
	.string "Fermo. E' arrivata una cosa.\p"
	.string "La Lega organizza un torneo fra\n"
	.string "capipalestra, e ci vuole anche te.\p"
	.string "Otto partecipanti, tre turni.\n"
	.string "Chi perde e' fuori. Fuori davvero.$"

Palestra_Text_Andiamo:
	.string "Il torneo aspetta te.\p"
	.string "Ti avverto: se perdi un turno,\n"
	.string "la Lega ti revoca la palestra.\pAndiamo?$"

Palestra_Text_ForseDopo:
	.string "Fai con calma. Allenati.\n"
	.string "Quando sei pronto, sono qui.$"

Palestra_Text_ChiudereOggi:
	.string "Vuole che chiuda per oggi?$"

Palestra_Text_ApriPorta:
	.string "Al tuo posto.\p"
	.string "Fuori c'e' gente che aspetta:\napro la porta.$"

Palestra_Text_FilaFinita:
	.string "Non c'e' piu' nessuno in fila.\p"
	.string "Per oggi hai finito.$"

Palestra_Text_CambiSquadra:
	.string "Hai un attimo prima del prossimo.\p"
	.string "Vuoi sistemare la squadra?$"

Palestra_Text_Pausa:
	.string "Un altro sta gia' salendo.\n"
	.string "Che fai?$"

Palestra_Text_TiFermi:
	.string "Vuoi salvare?$"

Palestra_Text_QuandoVuoi:
	.string "Prenditi il tempo che ti serve.\p"
	.string "Quando torni al tuo posto,\nfaccio salire il prossimo.$"

Palestra_Text_Cura:
	.string "Un attimo, che li rimetto in sesto.$"

Palestra_Text_CuraChiesta:
	.string "Sono qui per la tua squadra.\p"
	.string "Te li curo?$"

Palestra_Text_InFila:
	.string "Aspetto il mio turno.$"

Palestra_Text_RivaleBussa:
	.string "Qualcuno entra senza fare la fila.$"

Palestra_Text_Rivale1:
	.string "Sono {STR_VAR_1}, capopalestra\n"
	.string "{STR_VAR_2}. Abbiamo aperto insieme.\p"
	.string "La mia fama e' {STR_VAR_3}.\n"
	.string "Vediamo chi vale di piu'!$"

Palestra_Text_RivaleBattuto:
	.string "Stavolta hai vinto tu.$"

Palestra_Text_RivaleVinto:
	.string "{STR_VAR_1} se ne va a testa bassa.\n"
	.string "La sua fama scende a {STR_VAR_3}.$"

Palestra_Text_RivalePerso:
	.string "{STR_VAR_1}: Te l'avevo detto.\n"
	.string "La mia fama sale a {STR_VAR_3}!$"

Palestra_Text_RegistroSegreto:
	.string "In fondo al registro c'e' una pagina\n"
	.string "scritta a mano.\p"
	.string "Se stai leggendo questo, hai\n"
	.string "insistito parecchio. Bravo.\p"
	.string "Ecco un regalo da chi ha fatto\n"
	.string "questa palestra. - M.$"

Palestra_Text_Natale:
	.string "Sulla postazione c'e' un pacco con\n"
	.string "un fiocco rosso. Buon Natale!$"

Palestra_Text_Capodanno:
	.string "Fuori fanno festa per l'anno nuovo.\n"
	.string "Tutta la citta' parla di te!$"

Palestra_Text_Halloween:
	.string "Una zucca e' apparsa davanti alla\n"
	.string "porta. Dentro si muove qualcosa...$"

Palestra_Text_Venerdi17:
	.string "Venerdi' 17. Si e' rotto lo specchio\n"
	.string "del bagno e piove dal soffitto.\p"
	.string "Oggi gli sfidanti sono piu' forti,\n"
	.string "ma i premi valgono di piu'.$"

Palestra_Text_Luccica:
	.string "C'e' una luce strana, stamattina.\n"
	.string "Tutto sembra brillare...$"

Palestra_Text_Autore:
	.string "Una lettera senza francobollo:\p"
	.string "Lo sapevo che saresti stato tu.\n"
	.string "Tienilo, ha le corna come me.$"

Palestra_Text_SpecchioBussa:
	.string "Qualcuno entra. Ha la tua faccia.$"

Palestra_Text_Specchio1:
	.string "Io sono te, da un'altra palestra.\n"
	.string "Stessa squadra. Vediamo chi vince.$"

Palestra_Text_SpecchioBattuto:
	.string "Allora sei tu quello vero.$"

Palestra_Text_SpecchioVinto:
	.string "Il tuo doppio svanisce. La notizia\n"
	.string "fa il giro della citta'!$"

Palestra_Text_SpecchioPerso:
	.string "Il tuo doppio sorride e se ne va.\n"
	.string "Forse il vero era lui...$"

Palestra_Text_Apriamo:
	.string "La palestra e' chiusa. Apriamo?\n"
	.string "(Ti porto alla tua postazione)$"

Palestra_Text_ApriamoQui:
	.string "Sei alla postazione. Apriamo\n"
	.string "la palestra?$"

Palestra_Text_ApriDopo:
	.string "Quando vuoi aprire, vai alla\n"
	.string "postazione davanti al registro.$"

Palestra_Text_TorneoPronto:
	.string "Traguardo raggiunto!\n"
	.string "{STR_VAR_1} vittorie e {STR_VAR_2} Elite.\p"
	.string "La Lega ti invita al TORNEO.\n"
	.string "Parla col funzionario per partire.$"

Palestra_Text_Fama1:
	.string "Traguardo! Fama 50: il tuo nome\n"
	.string "gira. Un tifoso ti manda dei regali.$"

Palestra_Text_Fama2:
	.string "Traguardo! Fama 150: la Lega ti\n"
	.string "manda un Pokemon raro da scegliere.$"

Palestra_Text_TraguardoLeggenda:
	.string "Traguardo! Hai battuto 2 Elite,\n"
	.string "o sei famosissimo: si muove una\l"
	.string "leggenda.$"

Palestra_Text_AvvistamentoPremio:
	.string "L'hanno visto: {STR_VAR_1}.\n"
	.string "Il posto: {STR_VAR_2}.\p"
	.string "{STR_VAR_3}\p"
	.string "Oggi la palestra resta chiusa.\n"
	.string "Si parte subito!$"

Palestra_Text_OpzAvanti:
	.string "Avanti$"

Palestra_Text_OpzSquadra:
	.string "Squadra$"

Palestra_Text_OpzSalva:
	.string "Salva e fermati$"

Palestra_Text_OpzFermati:
	.string "Fermati$"

Palestra_Text_RicominciamoSubito:
	.string "Apriamo subito la giornata dopo?$"

Palestra_Text_RicominciaDopo:
	.string "Quando vuoi ricominciare, torna\n"
	.string "alla postazione davanti al registro.$"

Palestra_Text_BachecaNovita:
	.string "Da oggi c'e' la BACHECA.\p"
	.string "Ogni mattina scegli che giornata\n"
	.string "fare: piena, porte chiuse, una\l"
	.string "spedizione...\p"
	.string "Alcune costano fama. Quella piena\n"
	.string "e' gratis: nel dubbio, quella.$"

Palestra_Text_Autografo:
	.string "C'e' un bambino alla porta: vuole\n"
	.string "il tuo autografo! La fama sale.$"

Palestra_Text_Avvistamento:
	.string "Notizia urgente! Hanno visto\n"
	.string "{STR_VAR_1}. Il posto: {STR_VAR_2}.\p"
	.string "Se parte adesso lo trova ancora.\n"
	.string "Chiudiamo la palestra e andiamo?$"

Palestra_Text_SiParteSubito:
	.string "{STR_VAR_3}\p"
	.string "Gli sfidanti torneranno domani.\n"
	.string "Si parte subito!$"

Palestra_Text_AvvistamentoNo:
	.string "Come vuole. Il lavoro prima di\n"
	.string "tutto. Avanti il prossimo!$"

Palestra_Text_Giornalista:
	.string "C'e' un giornalista. Chiede: e'\n"
	.string "lei il migliore capopalestra di Hoenn?$"

Palestra_Text_GiornalistaSi:
	.string "Domani sei in prima pagina. La\n"
	.string "fama sale, ma i colleghi storcono il naso.$"

Palestra_Text_GiornalistaNo:
	.string "Una risposta umile. La Lega apprezza:\n"
	.string "il rispetto sale.$"

Palestra_Text_Tifoso:
	.string "Sono venuto apposta per vederti\n"
	.string "lottare. Non deludermi!$"


@ il Campione: dalla porta al posto degli sfidanti
Palestra_Mov_CampioneSale:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	face_up
	step_end

Palestra_Mov_GuardaCampione:
	face_down
	step_end

Palestra_Mov_GuardaPorta:
	face_down
	step_end

Palestra_Mov_CampioneEsce:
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

Palestra_Mov_EsultaComune:
	jump_in_place_down
	jump_in_place_down
	step_end


@ un passo indietro: libera la casella della postazione
Palestra_Mov_AlzatiDalPosto:
	walk_down
	step_end

