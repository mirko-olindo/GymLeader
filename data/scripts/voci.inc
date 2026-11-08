@ GENERATO da assets/tools/monta_voci.py — le modifiche vanno li'.
@ La gente della tua citta' sa chi sei.

Voci_EventScript_SlateportCity::
	goto_if_ne VAR_CITTA, 0, SlateportCity_EventScript_Man1
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Voci_EventScript_SlateportCity_4
	goto_if_set FLAG_PROMOSSO, Voci_EventScript_SlateportCity_3
	goto_if_ge VAR_FAMA, 120, Voci_EventScript_SlateportCity_2
	goto_if_ge VAR_FAMA, 40, Voci_EventScript_SlateportCity_1
	msgbox Voci_Text_SlateportCity_0, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_SlateportCity_1:
	msgbox Voci_Text_SlateportCity_1, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_SlateportCity_2:
	msgbox Voci_Text_SlateportCity_2, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_SlateportCity_3:
	msgbox Voci_Text_SlateportCity_3, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_SlateportCity_4:
	msgbox Voci_Text_SlateportCity_4, MSGBOX_DEFAULT
	release
	end

Voci_Text_SlateportCity_0:
	.string "Una palestra, qui al porto?\nNon me n'ero accorto.\pAh, sei tu il capopalestra.\nAuguri, allora.$"

Voci_Text_SlateportCity_1:
	.string "Al mercato non si parla d'altro:\nla palestra nuova, quella del porto.$"

Voci_Text_SlateportCity_2:
	.string "Mio cugino e' venuto apposta dalla\nterraferma per sfidarti.\pHa perso. Ma era contento lo stesso.$"

Voci_Text_SlateportCity_3:
	.string "Dicono che adesso gli altri\ncapipalestra vengano da te.\pIl porto non ha mai visto tanta\ngente di passaggio.$"

Voci_Text_SlateportCity_4:
	.string "Alla Lega! E pensare che una volta\nqui c'era solo il mercato.$"

Voci_EventScript_LilycoveCity::
	goto_if_ne VAR_CITTA, 1, LilycoveCity_EventScript_Girl
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Voci_EventScript_LilycoveCity_4
	goto_if_set FLAG_PROMOSSO, Voci_EventScript_LilycoveCity_3
	goto_if_ge VAR_FAMA, 120, Voci_EventScript_LilycoveCity_2
	goto_if_ge VAR_FAMA, 40, Voci_EventScript_LilycoveCity_1
	msgbox Voci_Text_LilycoveCity_0, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_LilycoveCity_1:
	msgbox Voci_Text_LilycoveCity_1, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_LilycoveCity_2:
	msgbox Voci_Text_LilycoveCity_2, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_LilycoveCity_3:
	msgbox Voci_Text_LilycoveCity_3, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_LilycoveCity_4:
	msgbox Voci_Text_LilycoveCity_4, MSGBOX_DEFAULT
	release
	end

Voci_Text_LilycoveCity_0:
	.string "Una palestra in citta'? Credevo ci\nfossero solo i grandi magazzini.$"

Voci_Text_LilycoveCity_1:
	.string "Ho visto la fila davanti alla tua\npalestra. Piu' lunga di quella\ldei saldi!$"

Voci_Text_LilycoveCity_2:
	.string "Le mie amiche fanno il tifo per te.\nIo per gli sfidanti.\pMi piace quando c'e' partita.$"

Voci_Text_LilycoveCity_3:
	.string "Vengono i capipalestra, adesso?\nQuelli veri?\pAllora anche tu sei uno vero.$"

Voci_Text_LilycoveCity_4:
	.string "Alla Lega... e io che ti avevo\nscambiato per un commesso.$"

Voci_EventScript_VerdanturfTown::
	goto_if_ne VAR_CITTA, 2, VerdanturfTown_EventScript_Boy
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Voci_EventScript_VerdanturfTown_4
	goto_if_set FLAG_PROMOSSO, Voci_EventScript_VerdanturfTown_3
	goto_if_ge VAR_FAMA, 120, Voci_EventScript_VerdanturfTown_2
	goto_if_ge VAR_FAMA, 40, Voci_EventScript_VerdanturfTown_1
	msgbox Voci_Text_VerdanturfTown_0, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_VerdanturfTown_1:
	msgbox Voci_Text_VerdanturfTown_1, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_VerdanturfTown_2:
	msgbox Voci_Text_VerdanturfTown_2, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_VerdanturfTown_3:
	msgbox Voci_Text_VerdanturfTown_3, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_VerdanturfTown_4:
	msgbox Voci_Text_VerdanturfTown_4, MSGBOX_DEFAULT
	release
	end

Voci_Text_VerdanturfTown_0:
	.string "Qui l'aria e' buona e succede poco.\pUna palestra, dici? Vedremo quanto\ndura.$"

Voci_Text_VerdanturfTown_1:
	.string "Mio padre dice che la tua palestra\nha portato gente in paese.\pMia madre dice che ha portato\nconfusione.$"

Voci_Text_VerdanturfTown_2:
	.string "Da grande voglio sfidarti.\nE vincere, ovviamente.$"

Voci_Text_VerdanturfTown_3:
	.string "I capipalestra vengono fin qui per\nbatterti. Per un paese cosi'!$"

Voci_Text_VerdanturfTown_4:
	.string "Alla Lega! Io lo dicevo, che saresti\ndurato.$"

Voci_EventScript_FallarborTown::
	goto_if_ne VAR_CITTA, 3, FallarborTown_EventScript_Girl
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Voci_EventScript_FallarborTown_4
	goto_if_set FLAG_PROMOSSO, Voci_EventScript_FallarborTown_3
	goto_if_ge VAR_FAMA, 120, Voci_EventScript_FallarborTown_2
	goto_if_ge VAR_FAMA, 40, Voci_EventScript_FallarborTown_1
	msgbox Voci_Text_FallarborTown_0, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_FallarborTown_1:
	msgbox Voci_Text_FallarborTown_1, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_FallarborTown_2:
	msgbox Voci_Text_FallarborTown_2, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_FallarborTown_3:
	msgbox Voci_Text_FallarborTown_3, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_FallarborTown_4:
	msgbox Voci_Text_FallarborTown_4, MSGBOX_DEFAULT
	release
	end

Voci_Text_FallarborTown_0:
	.string "Con tutta questa cenere, chi apre\nuna palestra qui?\pAh. Tu.$"

Voci_Text_FallarborTown_1:
	.string "Dicono che nella tua palestra non\nsi passa facilmente. Mi piace.$"

Voci_Text_FallarborTown_2:
	.string "Vengono a sfidarti anche dall'altra\nparte del vulcano, sai?$"

Voci_Text_FallarborTown_3:
	.string "Gli altri capipalestra vengono a\nprendersi il tuo posto.\pNon glielo lasciare, eh.$"

Voci_Text_FallarborTown_4:
	.string "Alla Lega... qui la cenere cade\nlo stesso. Ma con piu' orgoglio.$"

Voci_EventScript_PacifidlogTown::
	goto_if_ne VAR_CITTA, 4, PacifidlogTown_EventScript_Fisherman
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Voci_EventScript_PacifidlogTown_4
	goto_if_set FLAG_PROMOSSO, Voci_EventScript_PacifidlogTown_3
	goto_if_ge VAR_FAMA, 120, Voci_EventScript_PacifidlogTown_2
	goto_if_ge VAR_FAMA, 40, Voci_EventScript_PacifidlogTown_1
	msgbox Voci_Text_PacifidlogTown_0, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_PacifidlogTown_1:
	msgbox Voci_Text_PacifidlogTown_1, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_PacifidlogTown_2:
	msgbox Voci_Text_PacifidlogTown_2, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_PacifidlogTown_3:
	msgbox Voci_Text_PacifidlogTown_3, MSGBOX_DEFAULT
	release
	end

Voci_EventScript_PacifidlogTown_4:
	msgbox Voci_Text_PacifidlogTown_4, MSGBOX_DEFAULT
	release
	end

Voci_Text_PacifidlogTown_0:
	.string "Una palestra sulle palafitte?\pSperiamo che regga. La palestra,\nintendo. E pure tu.$"

Voci_Text_PacifidlogTown_1:
	.string "La gente arriva in barca per\nsfidarti. Il mare e' pieno.$"

Voci_Text_PacifidlogTown_2:
	.string "Prima qui si pescava e basta.\nAdesso si pesca e si tifa.$"

Voci_Text_PacifidlogTown_3:
	.string "Ho visto un capopalestra arrivare a\nnuoto. Pur di sfidarti!$"

Voci_Text_PacifidlogTown_4:
	.string "Alla Lega! Il mare lo racconta da\ngiorni, se lo sai ascoltare.$"
