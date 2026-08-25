@ GENERATO DA assets/tools/monta_bar.py. NON SI MODIFICA A MANO:
@ il prossimo che lancia lo strumento cancella tutto senza dirlo.
Bar_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Bar_OnTransition
	.byte 0

@ Chi c'e' stasera si decide PRIMA che gli oggetti nascano: lo sprite
@ di un oggetto si legge una volta sola, quando nasce, e cambiarlo
@ dopo non sposta niente.
Bar_OnTransition:
@ LA RETE DI PROTEZIONE. Senza, perdere una rivincita fa svenire e il
@ gioco ti porta all'ultimo centro Pokemon visitato — che in questa
@ partita non esiste. Finivi fuori dal mondo del gioco.
	setflag FLAG_NON_SVIENI
	special ApreIlBar
	end

Bar_EventScript_Posto0::
	lock
	faceplayer
	setvar VAR_0x8000, 0
	goto Bar_EventScript_Parla

Bar_EventScript_Simbolo0::
	lock
	faceplayer
	setvar VAR_0x8000, 0
	specialvar VAR_RESULT, AvventoreDelPosto
	goto_if_eq VAR_RESULT, 255, Bar_EventScript_Niente
	msgbox Bar_Text_Simbolo, MSGBOX_DEFAULT
	release
	end

Bar_EventScript_Posto1::
	lock
	faceplayer
	setvar VAR_0x8000, 1
	goto Bar_EventScript_Parla

Bar_EventScript_Simbolo1::
	lock
	faceplayer
	setvar VAR_0x8000, 1
	specialvar VAR_RESULT, AvventoreDelPosto
	goto_if_eq VAR_RESULT, 255, Bar_EventScript_Niente
	msgbox Bar_Text_Simbolo, MSGBOX_DEFAULT
	release
	end

Bar_EventScript_Posto2::
	lock
	faceplayer
	setvar VAR_0x8000, 2
	goto Bar_EventScript_Parla

Bar_EventScript_Simbolo2::
	lock
	faceplayer
	setvar VAR_0x8000, 2
	specialvar VAR_RESULT, AvventoreDelPosto
	goto_if_eq VAR_RESULT, 255, Bar_EventScript_Niente
	msgbox Bar_Text_Simbolo, MSGBOX_DEFAULT
	release
	end

Bar_EventScript_Posto3::
	lock
	faceplayer
	setvar VAR_0x8000, 3
	goto Bar_EventScript_Parla

Bar_EventScript_Simbolo3::
	lock
	faceplayer
	setvar VAR_0x8000, 3
	specialvar VAR_RESULT, AvventoreDelPosto
	goto_if_eq VAR_RESULT, 255, Bar_EventScript_Niente
	msgbox Bar_Text_Simbolo, MSGBOX_DEFAULT
	release
	end

Bar_EventScript_Posto4::
	lock
	faceplayer
	setvar VAR_0x8000, 4
	goto Bar_EventScript_Parla

Bar_EventScript_Simbolo4::
	lock
	faceplayer
	setvar VAR_0x8000, 4
	specialvar VAR_RESULT, AvventoreDelPosto
	goto_if_eq VAR_RESULT, 255, Bar_EventScript_Niente
	msgbox Bar_Text_Simbolo, MSGBOX_DEFAULT
	release
	end

Bar_EventScript_Parla::
	specialvar VAR_RESULT, AvventoreDelPosto
	goto_if_eq VAR_RESULT, 255, Bar_EventScript_Niente
	goto_if_eq VAR_RESULT, 0, Bar_EventScript_Chiacchiera0
	goto_if_eq VAR_RESULT, 1, Bar_EventScript_Chiacchiera1
	goto_if_eq VAR_RESULT, 2, Bar_EventScript_Chiacchiera2
	goto_if_eq VAR_RESULT, 3, Bar_EventScript_Chiacchiera3
	goto_if_eq VAR_RESULT, 4, Bar_EventScript_Chiacchiera4
	goto_if_eq VAR_RESULT, 5, Bar_EventScript_Chiacchiera5
	goto_if_eq VAR_RESULT, 6, Bar_EventScript_Chiacchiera6
	goto_if_eq VAR_RESULT, 7, Bar_EventScript_Chiacchiera7
	goto_if_eq VAR_RESULT, 8, Bar_EventScript_Chiacchiera8
	goto_if_eq VAR_RESULT, 9, Bar_EventScript_Chiacchiera9
	goto_if_eq VAR_RESULT, 10, Bar_EventScript_Chiacchiera10
	goto_if_eq VAR_RESULT, 11, Bar_EventScript_Chiacchiera11
	goto_if_eq VAR_RESULT, 12, Bar_EventScript_Chiacchiera12
	goto_if_eq VAR_RESULT, 13, Bar_EventScript_Chiacchiera13
	goto_if_eq VAR_RESULT, 14, Bar_EventScript_Chiacchiera14
	goto_if_eq VAR_RESULT, 15, Bar_EventScript_Chiacchiera15
	goto_if_eq VAR_RESULT, 16, Bar_EventScript_Chiacchiera16
	goto_if_eq VAR_RESULT, 17, Bar_EventScript_Chiacchiera17
	goto_if_eq VAR_RESULT, 18, Bar_EventScript_Chiacchiera18
	goto_if_eq VAR_RESULT, 19, Bar_EventScript_Chiacchiera19
	goto Bar_EventScript_Niente

Bar_EventScript_Niente::
	release
	end

Bar_EventScript_Chiacchiera0::
	msgbox Bar_Text_Dice0, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida0, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_SFIDANTE_14
	trainerbattle_no_intro TRAINER_SFIDANTE_14, Bar_Text_Battuto0
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_SFIDANTE_14
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera1::
	msgbox Bar_Text_Dice1, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida1, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_SFIDANTE_15
	trainerbattle_no_intro TRAINER_SFIDANTE_15, Bar_Text_Battuto1
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_SFIDANTE_15
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera2::
	msgbox Bar_Text_Dice2, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida2, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_SFIDANTE_16
	trainerbattle_no_intro TRAINER_SFIDANTE_16, Bar_Text_Battuto2
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_SFIDANTE_16
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera3::
	msgbox Bar_Text_Dice3, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida3, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_SFIDANTE_17
	trainerbattle_no_intro TRAINER_SFIDANTE_17, Bar_Text_Battuto3
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_SFIDANTE_17
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera4::
	msgbox Bar_Text_Dice4, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida4, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_SFIDANTE_18
	trainerbattle_no_intro TRAINER_SFIDANTE_18, Bar_Text_Battuto4
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_SFIDANTE_18
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera5::
	msgbox Bar_Text_Dice5, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida5, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_SFIDANTE_19
	trainerbattle_no_intro TRAINER_SFIDANTE_19, Bar_Text_Battuto5
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_SFIDANTE_19
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera6::
	msgbox Bar_Text_Dice6, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida6, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_SFIDANTE_20
	trainerbattle_no_intro TRAINER_SFIDANTE_20, Bar_Text_Battuto6
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_SFIDANTE_20
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera7::
	msgbox Bar_Text_Dice7, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida7, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_SFIDANTE_21
	trainerbattle_no_intro TRAINER_SFIDANTE_21, Bar_Text_Battuto7
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_SFIDANTE_21
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera8::
	msgbox Bar_Text_Dice8, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida8, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_SFIDANTE_22
	trainerbattle_no_intro TRAINER_SFIDANTE_22, Bar_Text_Battuto8
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_SFIDANTE_22
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera9::
	msgbox Bar_Text_Dice9, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida9, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_SFIDANTE_23
	trainerbattle_no_intro TRAINER_SFIDANTE_23, Bar_Text_Battuto9
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_SFIDANTE_23
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera10::
	msgbox Bar_Text_Dice10, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida10, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_SFIDANTE_24
	trainerbattle_no_intro TRAINER_SFIDANTE_24, Bar_Text_Battuto10
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_SFIDANTE_24
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera11::
	msgbox Bar_Text_Dice11, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida11, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_SFIDANTE_25
	trainerbattle_no_intro TRAINER_SFIDANTE_25, Bar_Text_Battuto11
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_SFIDANTE_25
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera12::
	msgbox Bar_Text_Dice12, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida12, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_CAPO_1
	trainerbattle_no_intro TRAINER_CAPO_1, Bar_Text_Battuto12
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_CAPO_1
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera13::
	msgbox Bar_Text_Dice13, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida13, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_CAPO_2
	trainerbattle_no_intro TRAINER_CAPO_2, Bar_Text_Battuto13
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_CAPO_2
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera14::
	msgbox Bar_Text_Dice14, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida14, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_CAPO_3
	trainerbattle_no_intro TRAINER_CAPO_3, Bar_Text_Battuto14
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_CAPO_3
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera15::
	msgbox Bar_Text_Dice15, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida15, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_CAPO_4
	trainerbattle_no_intro TRAINER_CAPO_4, Bar_Text_Battuto15
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_CAPO_4
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera16::
	msgbox Bar_Text_Dice16, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida16, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_CAPO_5
	trainerbattle_no_intro TRAINER_CAPO_5, Bar_Text_Battuto16
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_CAPO_5
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera17::
	msgbox Bar_Text_Dice17, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida17, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_CAPO_6
	trainerbattle_no_intro TRAINER_CAPO_6, Bar_Text_Battuto17
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_CAPO_6
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera18::
	msgbox Bar_Text_Dice18, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida18, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_CAPO_7
	trainerbattle_no_intro TRAINER_CAPO_7, Bar_Text_Battuto18
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_CAPO_7
	goto Bar_EventScript_FineRivincita

Bar_EventScript_Chiacchiera19::
	msgbox Bar_Text_Dice19, MSGBOX_DEFAULT
	msgbox Bar_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Bar_EventScript_MagariNo
	closemessage
	msgbox Bar_Text_Sfida19, MSGBOX_DEFAULT
	closemessage
@ PRIMA della lotta, non dopo. trainerbattle guarda la flag e se
@ e' alzata non combatte: chi avevi battuto in palestra quella
@ mattina aveva la flag su, e al bar la rivincita non partiva.
@ Dicevi di si' e non succedeva niente.
	cleartrainerflag TRAINER_CAPO_8
	trainerbattle_no_intro TRAINER_CAPO_8, Bar_Text_Battuto19
@ e la si rilascia anche dopo, cosi' si puo' rifare all'infinito
	cleartrainerflag TRAINER_CAPO_8
	goto Bar_EventScript_FineRivincita

@ Vinta o persa, qui non cambia niente: e' una rivincita per
@ divertimento. Il barista ti rimette in sesto e si va avanti.
Bar_EventScript_FineRivincita::
	special GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_LOST, Bar_EventScript_Riposo
	msgbox Bar_Text_PersaAlBar, MSGBOX_DEFAULT
Bar_EventScript_Riposo::
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	release
	end

Bar_EventScript_MagariNo::
	msgbox Bar_Text_MagariNo, MSGBOX_DEFAULT
	release
	end

@ --- si esce ---
Bar_EventScript_Esci::
	lockall
	special UsciDalBar
	waitstate
	end

Bar_EventScript_Barista::
	lock
	faceplayer
	msgbox Bar_Text_Barista, MSGBOX_DEFAULT
	release
	end

Bar_EventScript_Cuoco::
	lock
	faceplayer
	msgbox Bar_Text_Cuoco, MSGBOX_DEFAULT
	release
	end

Bar_EventScript_Camion::
	lock
	faceplayer
	msgbox Bar_Text_Camion, MSGBOX_DEFAULT
	release
	end

Bar_EventScript_Glitch::
	lock
	faceplayer
	msgbox Bar_Text_Glitch, MSGBOX_DEFAULT
	release
	end

Bar_Text_Rivincita:
	.string "Ti va di rifarla?$"

Bar_Text_PersaAlBar:
	.string "Te l'avevo detto.\p"
	.string "Qui pero' non conta niente: nessuno\nsi prende la palestra al bar.$"

Bar_Text_MagariNo:
	.string "Un'altra volta, allora.\nTanto io sono qui tutte le sere.$"

Bar_Text_Simbolo:
	.string "Il Pokemon di {STR_VAR_1}.\p"
	.string "Ti guarda come se ti riconoscesse.$"

Bar_Text_Dice0:
	.string "Zie', te lo dico solo a te: la Venusaur non\nmi ascolta piu' da quando l'hai battuta.$"

Bar_Text_Sfida0:
	.string "Rifacciamola. Stavolta pero' non\nti aspettare che vada piano.$"

Bar_Text_Battuto0:
	.string "Va bene. Offro io.$"

Bar_Text_Dice1:
	.string "Sapevo gia' come andava a finire.\nL'ho fatto lo stesso.$"

Bar_Text_Sfida1:
	.string "So gia' come finisce anche stavolta.\nMa forse mi sbaglio di nuovo.$"

Bar_Text_Battuto1:
	.string "Va bene. Offro io.$"

Bar_Text_Dice2:
	.string "Quel pezzaccio se lo ricordano tutti.\nAnche l'Umbreon. Guardalo.$"

Bar_Text_Sfida2:
	.string "Senti che pezzaccio. Un'altra volta.$"

Bar_Text_Battuto2:
	.string "Va bene. Offro io.$"

Bar_Text_Dice3:
	.string "Ho fatto molta strada per perdere.\nRifarei la strada.$"

Bar_Text_Sfida3:
	.string "Sono venuto da molto lontano.\nTanto vale riprovarci.$"

Bar_Text_Battuto3:
	.string "Va bene. Offro io.$"

Bar_Text_Dice4:
	.string "Niente trucchi, avevo detto. E infatti\nhai vinto senza trucchi. Bravo.$"

Bar_Text_Sfida4:
	.string "Solo braccia. Come la prima volta.$"

Bar_Text_Battuto4:
	.string "Va bene. Offro io.$"

Bar_Text_Dice5:
	.string "Guardavo in alto anche mentre cadevo.\nE' un'abitudine.$"

Bar_Text_Sfida5:
	.string "Guarda in alto, capopalestra.$"

Bar_Text_Battuto5:
	.string "Va bene. Offro io.$"

Bar_Text_Dice6:
	.string "Sotto i piedi c'e' piu' di quanto credi.\nAnche qui sotto. Non chiedermi cosa.$"

Bar_Text_Sfida6:
	.string "Scaviamo di nuovo, allora.$"

Bar_Text_Battuto6:
	.string "Va bene. Offro io.$"

Bar_Text_Dice7:
	.string "Ero qui da prima di te. Ci saro' anche\ndopo. E' il bello di essere roccia.$"

Bar_Text_Sfida7:
	.string "Ancora. Tanto io non mi consumo.$"

Bar_Text_Battuto7:
	.string "Va bene. Offro io.$"

Bar_Text_Dice8:
	.string "La Volcarona non si e' offesa.\nIo un po' si'.$"

Bar_Text_Sfida8:
	.string "Rifacciamola prima che mi passi.$"

Bar_Text_Battuto8:
	.string "Va bene. Offro io.$"

Bar_Text_Dice9:
	.string "Il veleno agisce piano. Come i rancori.\nScherzo. Quasi.$"

Bar_Text_Sfida9:
	.string "Vediamo se stavolta fai in tempo.$"

Bar_Text_Battuto9:
	.string "Va bene. Offro io.$"

Bar_Text_Dice10:
	.string "Ho perso, ma con stile. Guarda che\nfreddo fa in questo bicchiere.$"

Bar_Text_Sfida10:
	.string "Un'altra. Prima che si sciolga il ghiaccio.$"

Bar_Text_Battuto10:
	.string "Va bene. Offro io.$"

Bar_Text_Dice11:
	.string "Tipo Normale. Nessuno ci fa caso\nfinche' non gli tocca.$"

Bar_Text_Sfida11:
	.string "Adesso ci fai caso, pero'.$"

Bar_Text_Battuto11:
	.string "Va bene. Offro io.$"

Bar_Text_Dice12:
	.string "Insegno a dei ragazzini. Da domani\ninsegno anche come si perde.$"

Bar_Text_Sfida12:
	.string "Studio ancora. Vediamo se e' servito.$"

Bar_Text_Battuto12:
	.string "Va bene. Offro io.$"

Bar_Text_Dice13:
	.string "L'onda arriva sempre. A me e' arrivata\naddosso.$"

Bar_Text_Sfida13:
	.string "Un'altra onda. Reggi?$"

Bar_Text_Battuto13:
	.string "Va bene. Offro io.$"

Bar_Text_Dice14:
	.string "Ho riso anche mentre perdevo.\nAlla mia eta' e' l'unica strategia.$"

Bar_Text_Sfida14:
	.string "Uno scherzetto ancora, dai.$"

Bar_Text_Battuto14:
	.string "Va bene. Offro io.$"

Bar_Text_Dice15:
	.string "Mio nonno diceva che si impara di piu'\nperdendo. Ho imparato tantissimo.$"

Bar_Text_Sfida15:
	.string "Stavolta scaldo prima di cominciare.$"

Bar_Text_Battuto15:
	.string "Va bene. Offro io.$"

Bar_Text_Dice16:
	.string "Ho una palestra anch'io. Non e' la\nstessa cosa da quando ci sei tu.$"

Bar_Text_Sfida16:
	.string "Da padre a capopalestra: rifacciamola.$"

Bar_Text_Battuto16:
	.string "Va bene. Offro io.$"

Bar_Text_Dice17:
	.string "Dall'alto si vede tutto. Anche quando\nstai per perdere. Non aiuta.$"

Bar_Text_Sfida17:
	.string "Torniamo su. Il cielo e' grande.$"

Bar_Text_Battuto17:
	.string "Va bene. Offro io.$"

Bar_Text_Dice18:
	.string "Mio fratello dice che avevamo un piano.\nIo non me lo ricordo.$"

Bar_Text_Sfida18:
	.string "Stavolta il piano ce l'ho scritto.$"

Bar_Text_Battuto18:
	.string "Va bene. Offro io.$"

Bar_Text_Dice19:
	.string "L'eleganza non si perde perdendo.\nSi perde lamentandosi. Quindi taccio.$"

Bar_Text_Sfida19:
	.string "Con eleganza, un'altra volta.$"

Bar_Text_Battuto19:
	.string "Va bene. Offro io.$"

Bar_Text_Barista:
	.string "Benvenuto. Qui dentro nessuno\nti chiede la medaglia.\p"
	.string "Si entra tutti dalla stessa porta,\ne si paga tutti allo stesso banco.$"

Bar_Text_Cuoco:
	.string "Cucino per gente che ha perso.\p"
	.string "Mangiano di piu' di quelli che vincono.\nSempre stato cosi'.$"

Bar_Text_Camion:
	.string "Al porto c'e' un camion.\p"
	.string "Dicono che sotto ci sia qualcosa.\p"
	.string "Io l'ho spostato. Sotto c'era il\npavimento. Ma non l'ho detto a nessuno:\p"
	.string "la gente ci va ancora, e almeno\nesce di casa.$"

Bar_Text_Glitch:
	.string "Ho visto una cosa sulla costa.\p"
	.string "Non aveva nome. Non aveva forma.\nMi ha lasciato centoventotto Poke Ball.\p"
	.string "Il dottore dice che sto benissimo.\nIo dico che il dottore non c'era.$"
