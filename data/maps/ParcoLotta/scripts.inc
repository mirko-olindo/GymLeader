@ GENERATO DA assets/tools/monta_parco.py. NON SI MODIFICA A MANO:
@ il prossimo che lancia lo strumento cancella tutto senza dirlo.

ParcoLotta_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ParcoLotta_OnTransition
	.byte 0

ParcoLotta_OnTransition:
@ perdere una rivincita non deve farti svenire: non c'e' un centro
@ Pokemon dove risvegliarsi
	setflag FLAG_NON_SVIENI
@ chi c'e' si decide prima che gli oggetti nascano
	special PreparaParco
	end

ParcoLotta_EventScript_Esci::
	lockall
	special UsciDalBar
	waitstate
	end

ParcoLotta_EventScript_Custode::
	lock
	faceplayer
	specialvar VAR_RESULT, QuantiAlParco
	goto_if_eq VAR_RESULT, 0, ParcoLotta_EventScript_CustodeVuoto
	buffernumberstring 0, VAR_RESULT
	msgbox ParcoLotta_Text_Custode, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_CustodeVuoto::
	msgbox ParcoLotta_Text_CustodeVuoto, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona0::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice0, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida0, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_SFIDANTE_30
	trainerbattle_no_intro TRAINER_SFIDANTE_30, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_SFIDANTE_30
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo0::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo0, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona1::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice1, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida1, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_SFIDANTE_31
	trainerbattle_no_intro TRAINER_SFIDANTE_31, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_SFIDANTE_31
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo1::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo1, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona2::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice2, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida2, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_SFIDANTE_32
	trainerbattle_no_intro TRAINER_SFIDANTE_32, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_SFIDANTE_32
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo2::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo2, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona3::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice3, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida3, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_SFIDANTE_33
	trainerbattle_no_intro TRAINER_SFIDANTE_33, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_SFIDANTE_33
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo3::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo3, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona4::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice4, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida4, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_SFIDANTE_34
	trainerbattle_no_intro TRAINER_SFIDANTE_34, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_SFIDANTE_34
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo4::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo4, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona5::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice5, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida5, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_SFIDANTE_35
	trainerbattle_no_intro TRAINER_SFIDANTE_35, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_SFIDANTE_35
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo5::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo5, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona6::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice6, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida6, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_SFIDANTE_36
	trainerbattle_no_intro TRAINER_SFIDANTE_36, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_SFIDANTE_36
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo6::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo6, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona7::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice7, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida7, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_SFIDANTE_37
	trainerbattle_no_intro TRAINER_SFIDANTE_37, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_SFIDANTE_37
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo7::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo7, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona8::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice8, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida8, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_SFIDANTE_38
	trainerbattle_no_intro TRAINER_SFIDANTE_38, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_SFIDANTE_38
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo8::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo8, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona9::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice9, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida9, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_SFIDANTE_39
	trainerbattle_no_intro TRAINER_SFIDANTE_39, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_SFIDANTE_39
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo9::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo9, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona10::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice10, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida10, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_SFIDANTE_40
	trainerbattle_no_intro TRAINER_SFIDANTE_40, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_SFIDANTE_40
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo10::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo10, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona11::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice11, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida11, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_SFIDANTE_41
	trainerbattle_no_intro TRAINER_SFIDANTE_41, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_SFIDANTE_41
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo11::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo11, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona12::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice12, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida12, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_CAPO_1
	trainerbattle_no_intro TRAINER_CAPO_1, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_CAPO_1
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo12::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo12, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona13::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice13, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida13, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_CAPO_2
	trainerbattle_no_intro TRAINER_CAPO_2, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_CAPO_2
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo13::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo13, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona14::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice14, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida14, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_CAPO_3
	trainerbattle_no_intro TRAINER_CAPO_3, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_CAPO_3
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo14::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo14, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona15::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice15, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida15, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_CAPO_4
	trainerbattle_no_intro TRAINER_CAPO_4, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_CAPO_4
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo15::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo15, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona16::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice16, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida16, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_CAPO_5
	trainerbattle_no_intro TRAINER_CAPO_5, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_CAPO_5
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo16::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo16, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona17::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice17, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida17, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_CAPO_6
	trainerbattle_no_intro TRAINER_CAPO_6, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_CAPO_6
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo17::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo17, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona18::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice18, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida18, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_CAPO_7
	trainerbattle_no_intro TRAINER_CAPO_7, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_CAPO_7
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo18::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo18, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_Persona19::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Dice19, MSGBOX_DEFAULT
	msgbox ParcoLotta_Text_Rivincita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ParcoLotta_EventScript_MagariNo
	closemessage
	msgbox ParcoLotta_Text_Sfida19, MSGBOX_DEFAULT
	closemessage
@ la flag dell'allenatore si abbassa PRIMA (se l'avevi battuto
@ stamattina era alzata, e trainerbattle non partiva) e DOPO,
@ cosi' la rivincita si rifa' quante volte vuoi
	cleartrainerflag TRAINER_CAPO_8
	trainerbattle_no_intro TRAINER_CAPO_8, ParcoLotta_Text_Battuto
	cleartrainerflag TRAINER_CAPO_8
	goto ParcoLotta_EventScript_FineRivincita

ParcoLotta_EventScript_Simbolo19::
	lock
	faceplayer
	msgbox ParcoLotta_Text_Simbolo19, MSGBOX_DEFAULT
	release
	end

ParcoLotta_EventScript_FineRivincita::
	special GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_LOST, ParcoLotta_EventScript_Riposo
	msgbox ParcoLotta_Text_Persa, MSGBOX_DEFAULT
ParcoLotta_EventScript_Riposo::
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	release
	end

ParcoLotta_EventScript_MagariNo::
	msgbox ParcoLotta_Text_MagariNo, MSGBOX_DEFAULT
	release
	end

ParcoLotta_Text_Custode:
	.string "Benvenuto al Parco Lotta.\p"
	.string "La Lega manda qui chi viene battuto\n"
	.string "da un capopalestra nuovo. Si allenano\l"
	.string "per la rivincita, e aspettano te.\p"
	.string "Per ora sono {STR_VAR_1} su venti.\n"
	.string "Il Parco si ricorda di tutti.$"

ParcoLotta_Text_CustodeVuoto:
	.string "Benvenuto al Parco Lotta.\p"
	.string "Qui la Lega manda chi viene battuto\n"
	.string "da un capopalestra nuovo.\p"
	.string "Per ora e' vuoto. Gli Elite e i\n"
	.string "capipalestra che stendi vengono qui,\l"
	.string "e qui restano anche dopo.$"

ParcoLotta_Text_Rivincita:
	.string "Ti va di rifarla?$"

ParcoLotta_Text_Battuto:
	.string "Va bene. Ci rivediamo qui.$"

ParcoLotta_Text_Persa:
	.string "Te l'avevo detto.\pQui pero' non conta niente: al Parco\nnessuno si prende la tua palestra.$"

ParcoLotta_Text_MagariNo:
	.string "Un'altra volta, allora.\nTanto io resto qui.$"

ParcoLotta_Text_Dice0:
	.string "Zie', te lo dico solo a te: la Venusaur non\nmi ascolta piu' da quando l'hai battuta.$"

ParcoLotta_Text_Sfida0:
	.string "Rifacciamola. Stavolta pero' non\nti aspettare che vada piano.$"

ParcoLotta_Text_Simbolo0:
	.string "Il VENUSAUR di MIRMO.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice1:
	.string "Sapevo gia' come andava a finire.\nL'ho fatto lo stesso.$"

ParcoLotta_Text_Sfida1:
	.string "So gia' come finisce anche stavolta.\nMa forse mi sbaglio di nuovo.$"

ParcoLotta_Text_Simbolo1:
	.string "Il GARDEVOIR di ODILLA.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice2:
	.string "Quel pezzaccio se lo ricordano tutti.\nAnche l'Umbreon. Guardalo.$"

ParcoLotta_Text_Sfida2:
	.string "Senti che pezzaccio. Un'altra volta.$"

ParcoLotta_Text_Simbolo2:
	.string "Il UMBREON di JUSTINA.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice3:
	.string "Ho fatto molta strada per perdere.\nRifarei la strada.$"

ParcoLotta_Text_Sfida3:
	.string "Sono venuto da molto lontano.\nTanto vale riprovarci.$"

ParcoLotta_Text_Simbolo3:
	.string "Il HAXORUS di DRAGO.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice4:
	.string "Niente trucchi, avevo detto. E infatti\nhai vinto senza trucchi. Bravo.$"

ParcoLotta_Text_Sfida4:
	.string "Solo braccia. Come la prima volta.$"

ParcoLotta_Text_Simbolo4:
	.string "Il CONKELDURR di TITO.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice5:
	.string "Guardavo in alto anche mentre cadevo.\nE' un'abitudine.$"

ParcoLotta_Text_Sfida5:
	.string "Guarda in alto, capopalestra.$"

ParcoLotta_Text_Simbolo5:
	.string "Il CORVIKNIGHT di ALDA.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice6:
	.string "Sotto i piedi c'e' piu' di quanto credi.\nAnche qui sotto. Non chiedermi cosa.$"

ParcoLotta_Text_Sfida6:
	.string "Scaviamo di nuovo, allora.$"

ParcoLotta_Text_Simbolo6:
	.string "Il EXCADRILL di GERO.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice7:
	.string "Ero qui da prima di te. Ci saro' anche\ndopo. E' il bello di essere roccia.$"

ParcoLotta_Text_Sfida7:
	.string "Ancora. Tanto io non mi consumo.$"

ParcoLotta_Text_Simbolo7:
	.string "Il GIGALITH di PIETRO.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice8:
	.string "La Volcarona non si e' offesa.\nIo un po' si'.$"

ParcoLotta_Text_Sfida8:
	.string "Rifacciamola prima che mi passi.$"

ParcoLotta_Text_Simbolo8:
	.string "Il VOLCARONA di NINO.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice9:
	.string "Il veleno agisce piano. Come i rancori.\nScherzo. Quasi.$"

ParcoLotta_Text_Sfida9:
	.string "Vediamo se stavolta fai in tempo.$"

ParcoLotta_Text_Simbolo9:
	.string "Il TOXAPEX di TOFFI.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice10:
	.string "Ho perso, ma con stile. E qui al Parco\nil vento e' freddo come piace a me.$"

ParcoLotta_Text_Sfida10:
	.string "Un'altra. Prima che si sciolga il ghiaccio.$"

ParcoLotta_Text_Simbolo10:
	.string "Il WEAVILE di GELA.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice11:
	.string "Tipo Normale, muscoli eccezionali.\nAncora una serie, poi parliamo.$"

ParcoLotta_Text_Sfida11:
	.string "Un altro giro? Mi sono appena\nscaldato!$"

ParcoLotta_Text_Simbolo11:
	.string "Il OBSTAGOON di PEPO.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice12:
	.string "Insegno a dei ragazzini. Da domani\ninsegno anche come si perde.$"

ParcoLotta_Text_Sfida12:
	.string "Studio ancora. Vediamo se e' servito.$"

ParcoLotta_Text_Simbolo12:
	.string "Il NOSEPASS di PETRA.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice13:
	.string "L'onda arriva sempre. A me e' arrivata\naddosso.$"

ParcoLotta_Text_Sfida13:
	.string "Un'altra onda. Reggi?$"

ParcoLotta_Text_Simbolo13:
	.string "Il HARIYAMA di ROVIGO.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice14:
	.string "Ho riso anche mentre perdevo.\nAlla mia eta' e' l'unica strategia.$"

ParcoLotta_Text_Sfida14:
	.string "Uno scherzetto ancora, dai.$"

ParcoLotta_Text_Simbolo14:
	.string "Il MANECTRIC di MAX.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice15:
	.string "Mio nonno diceva che si impara di piu'\nperdendo. Ho imparato tantissimo.$"

ParcoLotta_Text_Sfida15:
	.string "Stavolta scaldo prima di cominciare.$"

ParcoLotta_Text_Simbolo15:
	.string "Il TORKOAL di FIAMMETTA.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice16:
	.string "Ho una palestra anch'io. Non e' la\nstessa cosa da quando ci sei tu.$"

ParcoLotta_Text_Sfida16:
	.string "Da padre a capopalestra: rifacciamola.$"

ParcoLotta_Text_Simbolo16:
	.string "Il SLAKING di NORMAN.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice17:
	.string "Dall'alto si vede tutto. Anche quando\nstai per perdere. Non aiuta.$"

ParcoLotta_Text_Sfida17:
	.string "Torniamo su. Il cielo e' grande.$"

ParcoLotta_Text_Simbolo17:
	.string "Il ALTARIA di VOLANTE.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice18:
	.string "Mio fratello dice che avevamo un piano.\nIo non me lo ricordo.$"

ParcoLotta_Text_Sfida18:
	.string "Stavolta il piano ce l'ho scritto.$"

ParcoLotta_Text_Simbolo18:
	.string "Il LUNATONE di OLIVIA.\p"
	.string "Ti guarda come se ti riconoscesse.$"

ParcoLotta_Text_Dice19:
	.string "L'eleganza non si perde perdendo.\nSi perde lamentandosi. Quindi taccio.$"

ParcoLotta_Text_Sfida19:
	.string "Con eleganza, un'altra volta.$"

ParcoLotta_Text_Simbolo19:
	.string "Il KINGDRA di SPARTACO.\p"
	.string "Ti guarda come se ti riconoscesse.$"

