@ GENERATO da assets/tools/monta_capi.py — le modifiche vanno li'.
@ I capipalestra di Hoenn nelle loro palestre: colleghi, poi rivali.

Capi_EventScript_Petra::
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Capi_EventScript_Petra_Lega
	goto_if_set FLAG_CAPO_0, Capi_EventScript_Petra_Battuto
	goto_if_set FLAG_PROMOSSO, Capi_EventScript_Petra_Titolo
	msgbox Capi_Text_Petra_Palestra, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Petra_Titolo:
	msgbox Capi_Text_Petra_Titolo, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Petra_Battuto:
	msgbox Capi_Text_Petra_Battuto, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Petra_Lega:
	msgbox Capi_Text_Petra_Lega, MSGBOX_DEFAULT
	release
	end

Capi_Text_Petra_Palestra:
	.string "Il nuovo capopalestra! Ho letto di te\nsul bollettino della Lega.\pIo insegno ai ragazzini come si vince.\nTu stai insegnando loro come si perde?$"

Capi_Text_Petra_Titolo:
	.string "La Lega mi ha scritto: dice che il tuo\nposto e' in palio.\pHo fatto i compiti. Arrivo presto.$"

Capi_Text_Petra_Battuto:
	.string "Ho riletto la lotta tre volte.\nAvevi ragione tu, in tutte e tre.$"

Capi_Text_Petra_Lega:
	.string "Alla Lega, adesso. Ti ho messo nei\nmiei appunti, alla voce 'da studiare'.$"

Capi_EventScript_Rovigo::
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Capi_EventScript_Rovigo_Lega
	goto_if_set FLAG_CAPO_1, Capi_EventScript_Rovigo_Battuto
	goto_if_set FLAG_PROMOSSO, Capi_EventScript_Rovigo_Titolo
	msgbox Capi_Text_Rovigo_Palestra, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Rovigo_Titolo:
	msgbox Capi_Text_Rovigo_Titolo, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Rovigo_Battuto:
	msgbox Capi_Text_Rovigo_Battuto, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Rovigo_Lega:
	msgbox Capi_Text_Rovigo_Lega, MSGBOX_DEFAULT
	release
	end

Capi_Text_Rovigo_Palestra:
	.string "Ehi, collega! Qui a Bluruvia ci sono\nonde e lotte, nient'altro.\pVieni a fare surf quando chiudi.\nSe mai chiudi.$"

Capi_Text_Rovigo_Titolo:
	.string "La tua palestra e' l'onda grossa di\nquest'anno. E io le onde grosse le\lcavalco. Tieniti pronto.$"

Capi_Text_Rovigo_Battuto:
	.string "Sono finito sotto l'onda.\nCapita. Si risale.$"

Capi_Text_Rovigo_Lega:
	.string "Alla Lega! Da qui sembri piccolo\npiccolo. Ma lo so che non e' vero.$"

Capi_EventScript_Max::
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Capi_EventScript_Max_Lega
	goto_if_set FLAG_CAPO_2, Capi_EventScript_Max_Battuto
	goto_if_set FLAG_PROMOSSO, Capi_EventScript_Max_Titolo
	msgbox Capi_Text_Max_Palestra, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Max_Titolo:
	msgbox Capi_Text_Max_Titolo, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Max_Battuto:
	msgbox Capi_Text_Max_Battuto, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Max_Lega:
	msgbox Capi_Text_Max_Lega, MSGBOX_DEFAULT
	release
	end

Capi_Text_Max_Palestra:
	.string "Wahahaha! Una palestra nuova!\nAlla mia eta' le novita' si festeggiano.\pDomani magari vengo a vedere come\nlavori. Dal fondo, eh. Senza disturbare.$"

Capi_Text_Max_Titolo:
	.string "Mi hanno detto che il tuo posto si puo'\nprendere. Wahahaha! Che scherzo!$"

Capi_Text_Max_Battuto:
	.string "Wahahaha! Battuto in casa tua.\nEra da anni che non mi divertivo cosi'.$"

Capi_Text_Max_Lega:
	.string "Alla Lega! Il vecchio Max l'aveva detto,\nche saresti arrivato lontano. Credo.$"

Capi_EventScript_Fiammetta::
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Capi_EventScript_Fiammetta_Lega
	goto_if_set FLAG_CAPO_3, Capi_EventScript_Fiammetta_Battuto
	goto_if_set FLAG_PROMOSSO, Capi_EventScript_Fiammetta_Titolo
	msgbox Capi_Text_Fiammetta_Palestra, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Fiammetta_Titolo:
	msgbox Capi_Text_Fiammetta_Titolo, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Fiammetta_Battuto:
	msgbox Capi_Text_Fiammetta_Battuto, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Fiammetta_Lega:
	msgbox Capi_Text_Fiammetta_Lega, MSGBOX_DEFAULT
	release
	end

Capi_Text_Fiammetta_Palestra:
	.string "Tu! Sei quello della palestra nuova!\nHo saputo che apri ogni mattina.\pAnch'io all'inizio non sapevo cosa\nstessi facendo. Poi brucia meno.$"

Capi_Text_Fiammetta_Titolo:
	.string "Sto scaldando la squadra da una\nsettimana. Quando arrivo da te, arrivo\lcalda.$"

Capi_Text_Fiammetta_Battuto:
	.string "Ho perso, ma senza fumo negli occhi.\nMio nonno sarebbe contento lo stesso.$"

Capi_Text_Fiammetta_Lega:
	.string "Alla Lega... e io qui alle terme.\nVa bene cosi'. Il prossimo anno, pero'.$"

Capi_EventScript_Norman::
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Capi_EventScript_Norman_Lega
	goto_if_set FLAG_CAPO_4, Capi_EventScript_Norman_Battuto
	goto_if_set FLAG_PROMOSSO, Capi_EventScript_Norman_Titolo
	msgbox Capi_Text_Norman_Palestra, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Norman_Titolo:
	msgbox Capi_Text_Norman_Titolo, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Norman_Battuto:
	msgbox Capi_Text_Norman_Battuto, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Norman_Lega:
	msgbox Capi_Text_Norman_Lega, MSGBOX_DEFAULT
	release
	end

Capi_Text_Norman_Palestra:
	.string "Una palestra nuova in citta'. La Lega\nne apre di rado.\pUn consiglio da chi lo fa da anni:\nla prima medaglia che dai brucia.\lLa decima no. Preoccupati della decima.$"

Capi_Text_Norman_Titolo:
	.string "Il tuo posto e' in palio, e la Lega mi\nha chiesto di metterti alla prova.\pNon e' una cosa personale. E' il\nmestiere.$"

Capi_Text_Norman_Battuto:
	.string "Mi hai battuto da capopalestra a\ncapopalestra. Non succedeva da molto.$"

Capi_Text_Norman_Lega:
	.string "Alla Lega. Ricordati di chi ti viene a\nsfidare: una volta eri tu, quello.$"

Capi_EventScript_Volante::
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Capi_EventScript_Volante_Lega
	goto_if_set FLAG_CAPO_5, Capi_EventScript_Volante_Battuto
	goto_if_set FLAG_PROMOSSO, Capi_EventScript_Volante_Titolo
	msgbox Capi_Text_Volante_Palestra, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Volante_Titolo:
	msgbox Capi_Text_Volante_Titolo, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Volante_Battuto:
	msgbox Capi_Text_Volante_Battuto, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Volante_Lega:
	msgbox Capi_Text_Volante_Lega, MSGBOX_DEFAULT
	release
	end

Capi_Text_Volante_Palestra:
	.string "Da lassu' ho visto la tua insegna.\nE' piccola, ma si vede.\pSi diventa grandi un giorno alla volta.\nAnche in volo.$"

Capi_Text_Volante_Titolo:
	.string "Il vento gira, e adesso gira verso la\ntua citta'. Ci vediamo li'.$"

Capi_Text_Volante_Battuto:
	.string "Sei salito piu' in alto di me.\nNon me l'aspettavo, e mi fa piacere.$"

Capi_Text_Volante_Lega:
	.string "Alla Lega... da qui ti vedo appena.\nVola bene.$"

Capi_EventScript_Olivia::
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Capi_EventScript_Olivia_Lega
	goto_if_set FLAG_CAPO_6, Capi_EventScript_Olivia_Battuto
	goto_if_set FLAG_PROMOSSO, Capi_EventScript_Olivia_Titolo
	msgbox Capi_Text_Olivia_Palestra, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Olivia_Titolo:
	msgbox Capi_Text_Olivia_Titolo, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Olivia_Battuto:
	msgbox Capi_Text_Olivia_Battuto, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Olivia_Lega:
	msgbox Capi_Text_Olivia_Lega, MSGBOX_DEFAULT
	release
	end

Capi_Text_Olivia_Palestra:
	.string "Io e mio fratello abbiamo previsto che\nsaresti venuto qui.\pLui dice che avremmo dovuto prevedere\nanche cosa dirti. Non l'abbiamo fatto.$"

Capi_Text_Olivia_Titolo:
	.string "Abbiamo un piano per prenderci il tuo\nposto. Lui dice che e' perfetto.\lIo dico che e' lungo.$"

Capi_Text_Olivia_Battuto:
	.string "Il piano era perfetto. Era lungo.\nTu sei stato piu' corto.$"

Capi_Text_Olivia_Lega:
	.string "Alla Lega. Avevamo previsto anche\nquesto. Davvero, stavolta.$"

Capi_EventScript_Spartaco::
	lock
	faceplayer
	goto_if_set FLAG_ATTO_III, Capi_EventScript_Spartaco_Lega
	goto_if_set FLAG_CAPO_7, Capi_EventScript_Spartaco_Battuto
	goto_if_set FLAG_PROMOSSO, Capi_EventScript_Spartaco_Titolo
	msgbox Capi_Text_Spartaco_Palestra, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Spartaco_Titolo:
	msgbox Capi_Text_Spartaco_Titolo, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Spartaco_Battuto:
	msgbox Capi_Text_Spartaco_Battuto, MSGBOX_DEFAULT
	release
	end
Capi_EventScript_Spartaco_Lega:
	msgbox Capi_Text_Spartaco_Lega, MSGBOX_DEFAULT
	release
	end

Capi_Text_Spartaco_Palestra:
	.string "Una palestra nuova. Che eleganza\nsarebbe, aprirla con stile.\pLo stile non si insegna, pero'.\nSi nota, o non si nota.$"

Capi_Text_Spartaco_Titolo:
	.string "Verro' a trovarti. Danzando, s'intende.\nOgni lotta merita un ingresso.$"

Capi_Text_Spartaco_Battuto:
	.string "Hai vinto con eleganza. Detto da me,\ne' quasi una medaglia.$"

Capi_Text_Spartaco_Lega:
	.string "Alla Lega. Ti guardero' da qui,\ncome si guarda l'acqua: senza fretta.$"

Capi_EventScript_Guida::
	msgbox Capi_Text_Guida, MSGBOX_NPC
	end

Capi_Text_Guida:
	.string "Il capopalestra c'e', ma oggi non da'\nmedaglie: non e' giornata di sfide.\pE poi, a quanto si dice, adesso le\nmedaglie le dai tu.$"
