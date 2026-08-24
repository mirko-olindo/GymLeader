@ GENERATO DA assets/tools/monta_sfidanti.py. NON SI MODIFICA A MANO:
@ il prossimo che lancia lo strumento cancella tutto senza dirlo.
@ LA CODA DEL MATTINO — chi bussa oggi.

@ CHI BUSSA OGGI lo decide il codice, non lo script.
@
@ Nell'atto I sono cinque sfidanti e ogni quattro giornate un Elite.
@ Nell'atto II il quinto e' il capopalestra venuto a prenderti il
@ posto. Nell'atto III bussano solo Elite e capipalestra. Sono tre
@ regole diverse con dentro dei conti, e negli script i conti non si
@ fanno: si fanno in SorteggiaGiornata (src/atti.c).
Coda_EventScript_Prepara::
	call Coda_EventScript_PuliscoFlag
	specialvar VAR_RESULT, SorteggiaGiornata
	call Coda_EventScript_MettoFacce
	return

@ TUTTI, Elite compresi. Ne ripuliva tredici su venticinque: le flag
@ degli Elite restavano su per sempre, e trainerbattle vede la flag
@ alzata e non combatte. Il primo Elite che tornava era muto.
Coda_EventScript_PuliscoFlag::
	cleartrainerflag TRAINER_SFIDANTE_1
	cleartrainerflag TRAINER_SFIDANTE_2
	cleartrainerflag TRAINER_SFIDANTE_3
	cleartrainerflag TRAINER_SFIDANTE_4
	cleartrainerflag TRAINER_SFIDANTE_5
	cleartrainerflag TRAINER_SFIDANTE_6
	cleartrainerflag TRAINER_SFIDANTE_7
	cleartrainerflag TRAINER_SFIDANTE_8
	cleartrainerflag TRAINER_SFIDANTE_9
	cleartrainerflag TRAINER_SFIDANTE_10
	cleartrainerflag TRAINER_SFIDANTE_11
	cleartrainerflag TRAINER_SFIDANTE_12
	cleartrainerflag TRAINER_SFIDANTE_13
	cleartrainerflag TRAINER_SFIDANTE_14
	cleartrainerflag TRAINER_SFIDANTE_15
	cleartrainerflag TRAINER_SFIDANTE_16
	cleartrainerflag TRAINER_SFIDANTE_17
	cleartrainerflag TRAINER_SFIDANTE_18
	cleartrainerflag TRAINER_SFIDANTE_19
	cleartrainerflag TRAINER_SFIDANTE_20
	cleartrainerflag TRAINER_SFIDANTE_21
	cleartrainerflag TRAINER_SFIDANTE_22
	cleartrainerflag TRAINER_SFIDANTE_23
	cleartrainerflag TRAINER_SFIDANTE_24
	cleartrainerflag TRAINER_SFIDANTE_25
	cleartrainerflag TRAINER_CAPO_1
	cleartrainerflag TRAINER_CAPO_2
	cleartrainerflag TRAINER_CAPO_3
	cleartrainerflag TRAINER_CAPO_4
	cleartrainerflag TRAINER_CAPO_5
	cleartrainerflag TRAINER_CAPO_6
	cleartrainerflag TRAINER_CAPO_7
	cleartrainerflag TRAINER_CAPO_8
	return

Coda_EventScript_MettoFacce::
	copyvar VAR_0x8000, VAR_SFIDA_0
	goto_if_eq VAR_0x8000, 0, Coda_EventScript_Faccia0_0
	goto_if_eq VAR_0x8000, 1, Coda_EventScript_Faccia0_1
	goto_if_eq VAR_0x8000, 2, Coda_EventScript_Faccia0_2
	goto_if_eq VAR_0x8000, 3, Coda_EventScript_Faccia0_3
	goto_if_eq VAR_0x8000, 4, Coda_EventScript_Faccia0_4
	goto_if_eq VAR_0x8000, 5, Coda_EventScript_Faccia0_5
	goto_if_eq VAR_0x8000, 6, Coda_EventScript_Faccia0_6
	goto_if_eq VAR_0x8000, 7, Coda_EventScript_Faccia0_7
	goto_if_eq VAR_0x8000, 8, Coda_EventScript_Faccia0_8
	goto_if_eq VAR_0x8000, 9, Coda_EventScript_Faccia0_9
	goto_if_eq VAR_0x8000, 10, Coda_EventScript_Faccia0_10
	goto_if_eq VAR_0x8000, 11, Coda_EventScript_Faccia0_11
	goto_if_eq VAR_0x8000, 12, Coda_EventScript_Faccia0_12
	goto_if_eq VAR_0x8000, 13, Coda_EventScript_Faccia0_13
	goto_if_eq VAR_0x8000, 14, Coda_EventScript_Faccia0_14
	goto_if_eq VAR_0x8000, 15, Coda_EventScript_Faccia0_15
	goto_if_eq VAR_0x8000, 16, Coda_EventScript_Faccia0_16
	goto_if_eq VAR_0x8000, 17, Coda_EventScript_Faccia0_17
	goto_if_eq VAR_0x8000, 18, Coda_EventScript_Faccia0_18
	goto_if_eq VAR_0x8000, 19, Coda_EventScript_Faccia0_19
	goto_if_eq VAR_0x8000, 20, Coda_EventScript_Faccia0_20
	goto_if_eq VAR_0x8000, 21, Coda_EventScript_Faccia0_21
	goto_if_eq VAR_0x8000, 22, Coda_EventScript_Faccia0_22
	goto_if_eq VAR_0x8000, 23, Coda_EventScript_Faccia0_23
	goto_if_eq VAR_0x8000, 24, Coda_EventScript_Faccia0_24
	goto_if_eq VAR_0x8000, 25, Coda_EventScript_Faccia0_25
	goto_if_eq VAR_0x8000, 26, Coda_EventScript_Faccia0_26
	goto_if_eq VAR_0x8000, 27, Coda_EventScript_Faccia0_27
	goto_if_eq VAR_0x8000, 28, Coda_EventScript_Faccia0_28
	goto_if_eq VAR_0x8000, 29, Coda_EventScript_Faccia0_29
	goto_if_eq VAR_0x8000, 30, Coda_EventScript_Faccia0_30
	goto_if_eq VAR_0x8000, 31, Coda_EventScript_Faccia0_31
	goto_if_eq VAR_0x8000, 32, Coda_EventScript_Faccia0_32
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_0::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_ORFANA
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_1::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_GIOVANE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_2::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_3::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_CONTADINA
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_4::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_5::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_PITTRICE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_6::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_PALOMBARO
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_7::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_8::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SUONATORE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_9::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_10::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_VECCHIO
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_11::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_UOMODEICORVI
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_12::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_GIOVANE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_13::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_14::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_15::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_16::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_17::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_VECCHIO
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_18::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_UOMODEICORVI
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_19::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_20::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_21::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_22::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_23::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_PITTRICE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_24::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_25::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_ROXANNE
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_26::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BRAWLY
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_27::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_WATTSON
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_28::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_FLANNERY
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_29::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_NORMAN
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_30::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_WINONA
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_31::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_LIZA
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_Faccia0_32::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_JUAN
	goto Coda_EventScript_FatteFacce0
Coda_EventScript_FatteFacce0::
	copyvar VAR_0x8000, VAR_SFIDA_1
	goto_if_eq VAR_0x8000, 0, Coda_EventScript_Faccia1_0
	goto_if_eq VAR_0x8000, 1, Coda_EventScript_Faccia1_1
	goto_if_eq VAR_0x8000, 2, Coda_EventScript_Faccia1_2
	goto_if_eq VAR_0x8000, 3, Coda_EventScript_Faccia1_3
	goto_if_eq VAR_0x8000, 4, Coda_EventScript_Faccia1_4
	goto_if_eq VAR_0x8000, 5, Coda_EventScript_Faccia1_5
	goto_if_eq VAR_0x8000, 6, Coda_EventScript_Faccia1_6
	goto_if_eq VAR_0x8000, 7, Coda_EventScript_Faccia1_7
	goto_if_eq VAR_0x8000, 8, Coda_EventScript_Faccia1_8
	goto_if_eq VAR_0x8000, 9, Coda_EventScript_Faccia1_9
	goto_if_eq VAR_0x8000, 10, Coda_EventScript_Faccia1_10
	goto_if_eq VAR_0x8000, 11, Coda_EventScript_Faccia1_11
	goto_if_eq VAR_0x8000, 12, Coda_EventScript_Faccia1_12
	goto_if_eq VAR_0x8000, 13, Coda_EventScript_Faccia1_13
	goto_if_eq VAR_0x8000, 14, Coda_EventScript_Faccia1_14
	goto_if_eq VAR_0x8000, 15, Coda_EventScript_Faccia1_15
	goto_if_eq VAR_0x8000, 16, Coda_EventScript_Faccia1_16
	goto_if_eq VAR_0x8000, 17, Coda_EventScript_Faccia1_17
	goto_if_eq VAR_0x8000, 18, Coda_EventScript_Faccia1_18
	goto_if_eq VAR_0x8000, 19, Coda_EventScript_Faccia1_19
	goto_if_eq VAR_0x8000, 20, Coda_EventScript_Faccia1_20
	goto_if_eq VAR_0x8000, 21, Coda_EventScript_Faccia1_21
	goto_if_eq VAR_0x8000, 22, Coda_EventScript_Faccia1_22
	goto_if_eq VAR_0x8000, 23, Coda_EventScript_Faccia1_23
	goto_if_eq VAR_0x8000, 24, Coda_EventScript_Faccia1_24
	goto_if_eq VAR_0x8000, 25, Coda_EventScript_Faccia1_25
	goto_if_eq VAR_0x8000, 26, Coda_EventScript_Faccia1_26
	goto_if_eq VAR_0x8000, 27, Coda_EventScript_Faccia1_27
	goto_if_eq VAR_0x8000, 28, Coda_EventScript_Faccia1_28
	goto_if_eq VAR_0x8000, 29, Coda_EventScript_Faccia1_29
	goto_if_eq VAR_0x8000, 30, Coda_EventScript_Faccia1_30
	goto_if_eq VAR_0x8000, 31, Coda_EventScript_Faccia1_31
	goto_if_eq VAR_0x8000, 32, Coda_EventScript_Faccia1_32
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_0::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_ORFANA
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_1::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_GIOVANE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_2::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_3::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_CONTADINA
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_4::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_5::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_PITTRICE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_6::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_PALOMBARO
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_7::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_8::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_SUONATORE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_9::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_10::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_VECCHIO
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_11::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_UOMODEICORVI
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_12::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_GIOVANE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_13::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_14::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_15::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_16::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_17::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_VECCHIO
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_18::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_UOMODEICORVI
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_19::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_20::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_21::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_22::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_23::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_PITTRICE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_24::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_25::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_ROXANNE
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_26::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_BRAWLY
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_27::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_WATTSON
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_28::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_FLANNERY
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_29::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_NORMAN
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_30::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_WINONA
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_31::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_LIZA
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_Faccia1_32::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_JUAN
	goto Coda_EventScript_FatteFacce1
Coda_EventScript_FatteFacce1::
	copyvar VAR_0x8000, VAR_SFIDA_2
	goto_if_eq VAR_0x8000, 0, Coda_EventScript_Faccia2_0
	goto_if_eq VAR_0x8000, 1, Coda_EventScript_Faccia2_1
	goto_if_eq VAR_0x8000, 2, Coda_EventScript_Faccia2_2
	goto_if_eq VAR_0x8000, 3, Coda_EventScript_Faccia2_3
	goto_if_eq VAR_0x8000, 4, Coda_EventScript_Faccia2_4
	goto_if_eq VAR_0x8000, 5, Coda_EventScript_Faccia2_5
	goto_if_eq VAR_0x8000, 6, Coda_EventScript_Faccia2_6
	goto_if_eq VAR_0x8000, 7, Coda_EventScript_Faccia2_7
	goto_if_eq VAR_0x8000, 8, Coda_EventScript_Faccia2_8
	goto_if_eq VAR_0x8000, 9, Coda_EventScript_Faccia2_9
	goto_if_eq VAR_0x8000, 10, Coda_EventScript_Faccia2_10
	goto_if_eq VAR_0x8000, 11, Coda_EventScript_Faccia2_11
	goto_if_eq VAR_0x8000, 12, Coda_EventScript_Faccia2_12
	goto_if_eq VAR_0x8000, 13, Coda_EventScript_Faccia2_13
	goto_if_eq VAR_0x8000, 14, Coda_EventScript_Faccia2_14
	goto_if_eq VAR_0x8000, 15, Coda_EventScript_Faccia2_15
	goto_if_eq VAR_0x8000, 16, Coda_EventScript_Faccia2_16
	goto_if_eq VAR_0x8000, 17, Coda_EventScript_Faccia2_17
	goto_if_eq VAR_0x8000, 18, Coda_EventScript_Faccia2_18
	goto_if_eq VAR_0x8000, 19, Coda_EventScript_Faccia2_19
	goto_if_eq VAR_0x8000, 20, Coda_EventScript_Faccia2_20
	goto_if_eq VAR_0x8000, 21, Coda_EventScript_Faccia2_21
	goto_if_eq VAR_0x8000, 22, Coda_EventScript_Faccia2_22
	goto_if_eq VAR_0x8000, 23, Coda_EventScript_Faccia2_23
	goto_if_eq VAR_0x8000, 24, Coda_EventScript_Faccia2_24
	goto_if_eq VAR_0x8000, 25, Coda_EventScript_Faccia2_25
	goto_if_eq VAR_0x8000, 26, Coda_EventScript_Faccia2_26
	goto_if_eq VAR_0x8000, 27, Coda_EventScript_Faccia2_27
	goto_if_eq VAR_0x8000, 28, Coda_EventScript_Faccia2_28
	goto_if_eq VAR_0x8000, 29, Coda_EventScript_Faccia2_29
	goto_if_eq VAR_0x8000, 30, Coda_EventScript_Faccia2_30
	goto_if_eq VAR_0x8000, 31, Coda_EventScript_Faccia2_31
	goto_if_eq VAR_0x8000, 32, Coda_EventScript_Faccia2_32
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_0::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_ORFANA
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_1::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_GIOVANE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_2::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_3::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_CONTADINA
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_4::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_5::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_PITTRICE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_6::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_PALOMBARO
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_7::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_8::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_SUONATORE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_9::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_10::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_VECCHIO
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_11::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_UOMODEICORVI
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_12::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_GIOVANE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_13::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_14::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_15::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_16::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_17::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_VECCHIO
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_18::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_UOMODEICORVI
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_19::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_20::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_21::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_22::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_23::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_PITTRICE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_24::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_25::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_ROXANNE
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_26::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_BRAWLY
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_27::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_WATTSON
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_28::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_FLANNERY
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_29::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_NORMAN
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_30::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_WINONA
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_31::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_LIZA
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_Faccia2_32::
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_JUAN
	goto Coda_EventScript_FatteFacce2
Coda_EventScript_FatteFacce2::
	copyvar VAR_0x8000, VAR_SFIDA_3
	goto_if_eq VAR_0x8000, 0, Coda_EventScript_Faccia3_0
	goto_if_eq VAR_0x8000, 1, Coda_EventScript_Faccia3_1
	goto_if_eq VAR_0x8000, 2, Coda_EventScript_Faccia3_2
	goto_if_eq VAR_0x8000, 3, Coda_EventScript_Faccia3_3
	goto_if_eq VAR_0x8000, 4, Coda_EventScript_Faccia3_4
	goto_if_eq VAR_0x8000, 5, Coda_EventScript_Faccia3_5
	goto_if_eq VAR_0x8000, 6, Coda_EventScript_Faccia3_6
	goto_if_eq VAR_0x8000, 7, Coda_EventScript_Faccia3_7
	goto_if_eq VAR_0x8000, 8, Coda_EventScript_Faccia3_8
	goto_if_eq VAR_0x8000, 9, Coda_EventScript_Faccia3_9
	goto_if_eq VAR_0x8000, 10, Coda_EventScript_Faccia3_10
	goto_if_eq VAR_0x8000, 11, Coda_EventScript_Faccia3_11
	goto_if_eq VAR_0x8000, 12, Coda_EventScript_Faccia3_12
	goto_if_eq VAR_0x8000, 13, Coda_EventScript_Faccia3_13
	goto_if_eq VAR_0x8000, 14, Coda_EventScript_Faccia3_14
	goto_if_eq VAR_0x8000, 15, Coda_EventScript_Faccia3_15
	goto_if_eq VAR_0x8000, 16, Coda_EventScript_Faccia3_16
	goto_if_eq VAR_0x8000, 17, Coda_EventScript_Faccia3_17
	goto_if_eq VAR_0x8000, 18, Coda_EventScript_Faccia3_18
	goto_if_eq VAR_0x8000, 19, Coda_EventScript_Faccia3_19
	goto_if_eq VAR_0x8000, 20, Coda_EventScript_Faccia3_20
	goto_if_eq VAR_0x8000, 21, Coda_EventScript_Faccia3_21
	goto_if_eq VAR_0x8000, 22, Coda_EventScript_Faccia3_22
	goto_if_eq VAR_0x8000, 23, Coda_EventScript_Faccia3_23
	goto_if_eq VAR_0x8000, 24, Coda_EventScript_Faccia3_24
	goto_if_eq VAR_0x8000, 25, Coda_EventScript_Faccia3_25
	goto_if_eq VAR_0x8000, 26, Coda_EventScript_Faccia3_26
	goto_if_eq VAR_0x8000, 27, Coda_EventScript_Faccia3_27
	goto_if_eq VAR_0x8000, 28, Coda_EventScript_Faccia3_28
	goto_if_eq VAR_0x8000, 29, Coda_EventScript_Faccia3_29
	goto_if_eq VAR_0x8000, 30, Coda_EventScript_Faccia3_30
	goto_if_eq VAR_0x8000, 31, Coda_EventScript_Faccia3_31
	goto_if_eq VAR_0x8000, 32, Coda_EventScript_Faccia3_32
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_0::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_ORFANA
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_1::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_GIOVANE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_2::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_3::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_CONTADINA
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_4::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_5::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_PITTRICE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_6::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_PALOMBARO
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_7::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_8::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_SUONATORE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_9::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_10::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_VECCHIO
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_11::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_UOMODEICORVI
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_12::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_GIOVANE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_13::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_14::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_15::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_16::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_17::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_VECCHIO
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_18::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_UOMODEICORVI
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_19::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_20::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_21::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_22::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_23::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_PITTRICE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_24::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_25::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_ROXANNE
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_26::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_BRAWLY
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_27::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_WATTSON
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_28::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_FLANNERY
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_29::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_NORMAN
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_30::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_WINONA
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_31::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_LIZA
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_Faccia3_32::
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_JUAN
	goto Coda_EventScript_FatteFacce3
Coda_EventScript_FatteFacce3::
	copyvar VAR_0x8000, VAR_SFIDA_4
	goto_if_eq VAR_0x8000, 0, Coda_EventScript_Faccia4_0
	goto_if_eq VAR_0x8000, 1, Coda_EventScript_Faccia4_1
	goto_if_eq VAR_0x8000, 2, Coda_EventScript_Faccia4_2
	goto_if_eq VAR_0x8000, 3, Coda_EventScript_Faccia4_3
	goto_if_eq VAR_0x8000, 4, Coda_EventScript_Faccia4_4
	goto_if_eq VAR_0x8000, 5, Coda_EventScript_Faccia4_5
	goto_if_eq VAR_0x8000, 6, Coda_EventScript_Faccia4_6
	goto_if_eq VAR_0x8000, 7, Coda_EventScript_Faccia4_7
	goto_if_eq VAR_0x8000, 8, Coda_EventScript_Faccia4_8
	goto_if_eq VAR_0x8000, 9, Coda_EventScript_Faccia4_9
	goto_if_eq VAR_0x8000, 10, Coda_EventScript_Faccia4_10
	goto_if_eq VAR_0x8000, 11, Coda_EventScript_Faccia4_11
	goto_if_eq VAR_0x8000, 12, Coda_EventScript_Faccia4_12
	goto_if_eq VAR_0x8000, 13, Coda_EventScript_Faccia4_13
	goto_if_eq VAR_0x8000, 14, Coda_EventScript_Faccia4_14
	goto_if_eq VAR_0x8000, 15, Coda_EventScript_Faccia4_15
	goto_if_eq VAR_0x8000, 16, Coda_EventScript_Faccia4_16
	goto_if_eq VAR_0x8000, 17, Coda_EventScript_Faccia4_17
	goto_if_eq VAR_0x8000, 18, Coda_EventScript_Faccia4_18
	goto_if_eq VAR_0x8000, 19, Coda_EventScript_Faccia4_19
	goto_if_eq VAR_0x8000, 20, Coda_EventScript_Faccia4_20
	goto_if_eq VAR_0x8000, 21, Coda_EventScript_Faccia4_21
	goto_if_eq VAR_0x8000, 22, Coda_EventScript_Faccia4_22
	goto_if_eq VAR_0x8000, 23, Coda_EventScript_Faccia4_23
	goto_if_eq VAR_0x8000, 24, Coda_EventScript_Faccia4_24
	goto_if_eq VAR_0x8000, 25, Coda_EventScript_Faccia4_25
	goto_if_eq VAR_0x8000, 26, Coda_EventScript_Faccia4_26
	goto_if_eq VAR_0x8000, 27, Coda_EventScript_Faccia4_27
	goto_if_eq VAR_0x8000, 28, Coda_EventScript_Faccia4_28
	goto_if_eq VAR_0x8000, 29, Coda_EventScript_Faccia4_29
	goto_if_eq VAR_0x8000, 30, Coda_EventScript_Faccia4_30
	goto_if_eq VAR_0x8000, 31, Coda_EventScript_Faccia4_31
	goto_if_eq VAR_0x8000, 32, Coda_EventScript_Faccia4_32
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_0::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_ORFANA
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_1::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_GIOVANE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_2::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_3::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_CONTADINA
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_4::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_5::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_PITTRICE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_6::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_PALOMBARO
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_7::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_8::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_SUONATORE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_9::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_10::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_VECCHIO
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_11::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_UOMODEICORVI
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_12::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_GIOVANE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_13::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_14::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_15::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_16::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_17::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_VECCHIO
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_18::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_UOMODEICORVI
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_19::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_20::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_SCAVATORE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_21::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_CACCIATORE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_22::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_STREGA
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_23::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_PITTRICE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_24::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_MAESTRA
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_25::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_ROXANNE
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_26::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_BRAWLY
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_27::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_WATTSON
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_28::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_FLANNERY
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_29::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_NORMAN
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_30::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_WINONA
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_31::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_LIZA
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_Faccia4_32::
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_JUAN
	goto Coda_EventScript_FatteFacce4
Coda_EventScript_FatteFacce4::
	return

Coda_EventScript_RifaiFacce::
	removeobject 1
	removeobject 2
	removeobject 3
	removeobject 4
	removeobject 5
	clearflag FLAG_SFIDANTE_0
	clearflag FLAG_SFIDANTE_1
	clearflag FLAG_SFIDANTE_2
	clearflag FLAG_SFIDANTE_3
	clearflag FLAG_SFIDANTE_4
	addobject 1
	addobject 2
	addobject 3
	addobject 4
	addobject 5
	return

@ Da chiamare: presentazione, battaglia, esito. Finisce con return.

Coda_EventScript_Sfida0::
	copyvar VAR_0x8000, VAR_SFIDA_0
	goto_if_eq VAR_0x8000, 0, Coda_EventScript_Duello0_0
	goto_if_eq VAR_0x8000, 1, Coda_EventScript_Duello0_1
	goto_if_eq VAR_0x8000, 2, Coda_EventScript_Duello0_2
	goto_if_eq VAR_0x8000, 3, Coda_EventScript_Duello0_3
	goto_if_eq VAR_0x8000, 4, Coda_EventScript_Duello0_4
	goto_if_eq VAR_0x8000, 5, Coda_EventScript_Duello0_5
	goto_if_eq VAR_0x8000, 6, Coda_EventScript_Duello0_6
	goto_if_eq VAR_0x8000, 7, Coda_EventScript_Duello0_7
	goto_if_eq VAR_0x8000, 8, Coda_EventScript_Duello0_8
	goto_if_eq VAR_0x8000, 9, Coda_EventScript_Duello0_9
	goto_if_eq VAR_0x8000, 10, Coda_EventScript_Duello0_10
	goto_if_eq VAR_0x8000, 11, Coda_EventScript_Duello0_11
	goto_if_eq VAR_0x8000, 12, Coda_EventScript_Duello0_12
	goto_if_eq VAR_0x8000, 13, Coda_EventScript_Duello0_13
	goto_if_eq VAR_0x8000, 14, Coda_EventScript_Duello0_14
	goto_if_eq VAR_0x8000, 15, Coda_EventScript_Duello0_15
	goto_if_eq VAR_0x8000, 16, Coda_EventScript_Duello0_16
	goto_if_eq VAR_0x8000, 17, Coda_EventScript_Duello0_17
	goto_if_eq VAR_0x8000, 18, Coda_EventScript_Duello0_18
	goto_if_eq VAR_0x8000, 19, Coda_EventScript_Duello0_19
	goto_if_eq VAR_0x8000, 20, Coda_EventScript_Duello0_20
	goto_if_eq VAR_0x8000, 21, Coda_EventScript_Duello0_21
	goto_if_eq VAR_0x8000, 22, Coda_EventScript_Duello0_22
	goto_if_eq VAR_0x8000, 23, Coda_EventScript_Duello0_23
	goto_if_eq VAR_0x8000, 24, Coda_EventScript_Duello0_24
	goto_if_eq VAR_0x8000, 25, Coda_EventScript_Duello0_25
	goto_if_eq VAR_0x8000, 26, Coda_EventScript_Duello0_26
	goto_if_eq VAR_0x8000, 27, Coda_EventScript_Duello0_27
	goto_if_eq VAR_0x8000, 28, Coda_EventScript_Duello0_28
	goto_if_eq VAR_0x8000, 29, Coda_EventScript_Duello0_29
	goto_if_eq VAR_0x8000, 30, Coda_EventScript_Duello0_30
	goto_if_eq VAR_0x8000, 31, Coda_EventScript_Duello0_31
	goto_if_eq VAR_0x8000, 32, Coda_EventScript_Duello0_32
	return

Coda_EventScript_Duello0_0::
	msgbox Coda_Text_Sfida0, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_1, Coda_Text_Sconfitta0
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_1::
	msgbox Coda_Text_Sfida1, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_2, Coda_Text_Sconfitta1
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_2::
	msgbox Coda_Text_Sfida2, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_3, Coda_Text_Sconfitta2
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_3::
	msgbox Coda_Text_Sfida3, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_4, Coda_Text_Sconfitta3
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_4::
	msgbox Coda_Text_Sfida4, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_5, Coda_Text_Sconfitta4
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_5::
	msgbox Coda_Text_Sfida5, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_6, Coda_Text_Sconfitta5
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_6::
	msgbox Coda_Text_Sfida6, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_7, Coda_Text_Sconfitta6
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_7::
	msgbox Coda_Text_Sfida7, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_8, Coda_Text_Sconfitta7
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_8::
	msgbox Coda_Text_Sfida8, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_9, Coda_Text_Sconfitta8
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_9::
	msgbox Coda_Text_Sfida9, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_10, Coda_Text_Sconfitta9
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_10::
	msgbox Coda_Text_Sfida10, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_11, Coda_Text_Sconfitta10
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_11::
	msgbox Coda_Text_Sfida11, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_12, Coda_Text_Sconfitta11
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_12::
	msgbox Coda_Text_Sfida12, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_13, Coda_Text_Sconfitta12
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_13::
	msgbox Coda_Text_Sfida13, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_14, Coda_Text_Sconfitta13
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_14::
	msgbox Coda_Text_Sfida14, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_15, Coda_Text_Sconfitta14
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_15::
	msgbox Coda_Text_Sfida15, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_16, Coda_Text_Sconfitta15
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_16::
	msgbox Coda_Text_Sfida16, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_17, Coda_Text_Sconfitta16
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_17::
	msgbox Coda_Text_Sfida17, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_18, Coda_Text_Sconfitta17
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_18::
	msgbox Coda_Text_Sfida18, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_19, Coda_Text_Sconfitta18
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_19::
	msgbox Coda_Text_Sfida19, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_20, Coda_Text_Sconfitta19
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_20::
	msgbox Coda_Text_Sfida20, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_21, Coda_Text_Sconfitta20
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_21::
	msgbox Coda_Text_Sfida21, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_22, Coda_Text_Sconfitta21
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_22::
	msgbox Coda_Text_Sfida22, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_23, Coda_Text_Sconfitta22
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_23::
	msgbox Coda_Text_Sfida23, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_24, Coda_Text_Sconfitta23
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_24::
	msgbox Coda_Text_Sfida24, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_25, Coda_Text_Sconfitta24
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_25::
	msgbox Coda_Text_Sfida25, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_1, Coda_Text_Sconfitta25
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_26::
	msgbox Coda_Text_Sfida26, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_2, Coda_Text_Sconfitta26
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_27::
	msgbox Coda_Text_Sfida27, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_3, Coda_Text_Sconfitta27
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_28::
	msgbox Coda_Text_Sfida28, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_4, Coda_Text_Sconfitta28
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_29::
	msgbox Coda_Text_Sfida29, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_5, Coda_Text_Sconfitta29
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_30::
	msgbox Coda_Text_Sfida30, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_6, Coda_Text_Sconfitta30
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_31::
	msgbox Coda_Text_Sfida31, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_7, Coda_Text_Sconfitta31
	goto Coda_EventScript_Esito0

Coda_EventScript_Duello0_32::
	msgbox Coda_Text_Sfida32, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_8, Coda_Text_Sconfitta32
	goto Coda_EventScript_Esito0

Coda_EventScript_Sfida1::
	copyvar VAR_0x8000, VAR_SFIDA_1
	goto_if_eq VAR_0x8000, 0, Coda_EventScript_Duello1_0
	goto_if_eq VAR_0x8000, 1, Coda_EventScript_Duello1_1
	goto_if_eq VAR_0x8000, 2, Coda_EventScript_Duello1_2
	goto_if_eq VAR_0x8000, 3, Coda_EventScript_Duello1_3
	goto_if_eq VAR_0x8000, 4, Coda_EventScript_Duello1_4
	goto_if_eq VAR_0x8000, 5, Coda_EventScript_Duello1_5
	goto_if_eq VAR_0x8000, 6, Coda_EventScript_Duello1_6
	goto_if_eq VAR_0x8000, 7, Coda_EventScript_Duello1_7
	goto_if_eq VAR_0x8000, 8, Coda_EventScript_Duello1_8
	goto_if_eq VAR_0x8000, 9, Coda_EventScript_Duello1_9
	goto_if_eq VAR_0x8000, 10, Coda_EventScript_Duello1_10
	goto_if_eq VAR_0x8000, 11, Coda_EventScript_Duello1_11
	goto_if_eq VAR_0x8000, 12, Coda_EventScript_Duello1_12
	goto_if_eq VAR_0x8000, 13, Coda_EventScript_Duello1_13
	goto_if_eq VAR_0x8000, 14, Coda_EventScript_Duello1_14
	goto_if_eq VAR_0x8000, 15, Coda_EventScript_Duello1_15
	goto_if_eq VAR_0x8000, 16, Coda_EventScript_Duello1_16
	goto_if_eq VAR_0x8000, 17, Coda_EventScript_Duello1_17
	goto_if_eq VAR_0x8000, 18, Coda_EventScript_Duello1_18
	goto_if_eq VAR_0x8000, 19, Coda_EventScript_Duello1_19
	goto_if_eq VAR_0x8000, 20, Coda_EventScript_Duello1_20
	goto_if_eq VAR_0x8000, 21, Coda_EventScript_Duello1_21
	goto_if_eq VAR_0x8000, 22, Coda_EventScript_Duello1_22
	goto_if_eq VAR_0x8000, 23, Coda_EventScript_Duello1_23
	goto_if_eq VAR_0x8000, 24, Coda_EventScript_Duello1_24
	goto_if_eq VAR_0x8000, 25, Coda_EventScript_Duello1_25
	goto_if_eq VAR_0x8000, 26, Coda_EventScript_Duello1_26
	goto_if_eq VAR_0x8000, 27, Coda_EventScript_Duello1_27
	goto_if_eq VAR_0x8000, 28, Coda_EventScript_Duello1_28
	goto_if_eq VAR_0x8000, 29, Coda_EventScript_Duello1_29
	goto_if_eq VAR_0x8000, 30, Coda_EventScript_Duello1_30
	goto_if_eq VAR_0x8000, 31, Coda_EventScript_Duello1_31
	goto_if_eq VAR_0x8000, 32, Coda_EventScript_Duello1_32
	return

Coda_EventScript_Duello1_0::
	msgbox Coda_Text_Sfida0, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_1, Coda_Text_Sconfitta0
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_1::
	msgbox Coda_Text_Sfida1, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_2, Coda_Text_Sconfitta1
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_2::
	msgbox Coda_Text_Sfida2, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_3, Coda_Text_Sconfitta2
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_3::
	msgbox Coda_Text_Sfida3, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_4, Coda_Text_Sconfitta3
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_4::
	msgbox Coda_Text_Sfida4, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_5, Coda_Text_Sconfitta4
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_5::
	msgbox Coda_Text_Sfida5, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_6, Coda_Text_Sconfitta5
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_6::
	msgbox Coda_Text_Sfida6, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_7, Coda_Text_Sconfitta6
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_7::
	msgbox Coda_Text_Sfida7, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_8, Coda_Text_Sconfitta7
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_8::
	msgbox Coda_Text_Sfida8, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_9, Coda_Text_Sconfitta8
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_9::
	msgbox Coda_Text_Sfida9, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_10, Coda_Text_Sconfitta9
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_10::
	msgbox Coda_Text_Sfida10, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_11, Coda_Text_Sconfitta10
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_11::
	msgbox Coda_Text_Sfida11, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_12, Coda_Text_Sconfitta11
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_12::
	msgbox Coda_Text_Sfida12, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_13, Coda_Text_Sconfitta12
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_13::
	msgbox Coda_Text_Sfida13, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_14, Coda_Text_Sconfitta13
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_14::
	msgbox Coda_Text_Sfida14, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_15, Coda_Text_Sconfitta14
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_15::
	msgbox Coda_Text_Sfida15, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_16, Coda_Text_Sconfitta15
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_16::
	msgbox Coda_Text_Sfida16, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_17, Coda_Text_Sconfitta16
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_17::
	msgbox Coda_Text_Sfida17, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_18, Coda_Text_Sconfitta17
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_18::
	msgbox Coda_Text_Sfida18, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_19, Coda_Text_Sconfitta18
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_19::
	msgbox Coda_Text_Sfida19, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_20, Coda_Text_Sconfitta19
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_20::
	msgbox Coda_Text_Sfida20, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_21, Coda_Text_Sconfitta20
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_21::
	msgbox Coda_Text_Sfida21, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_22, Coda_Text_Sconfitta21
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_22::
	msgbox Coda_Text_Sfida22, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_23, Coda_Text_Sconfitta22
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_23::
	msgbox Coda_Text_Sfida23, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_24, Coda_Text_Sconfitta23
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_24::
	msgbox Coda_Text_Sfida24, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_25, Coda_Text_Sconfitta24
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_25::
	msgbox Coda_Text_Sfida25, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_1, Coda_Text_Sconfitta25
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_26::
	msgbox Coda_Text_Sfida26, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_2, Coda_Text_Sconfitta26
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_27::
	msgbox Coda_Text_Sfida27, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_3, Coda_Text_Sconfitta27
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_28::
	msgbox Coda_Text_Sfida28, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_4, Coda_Text_Sconfitta28
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_29::
	msgbox Coda_Text_Sfida29, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_5, Coda_Text_Sconfitta29
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_30::
	msgbox Coda_Text_Sfida30, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_6, Coda_Text_Sconfitta30
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_31::
	msgbox Coda_Text_Sfida31, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_7, Coda_Text_Sconfitta31
	goto Coda_EventScript_Esito1

Coda_EventScript_Duello1_32::
	msgbox Coda_Text_Sfida32, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_8, Coda_Text_Sconfitta32
	goto Coda_EventScript_Esito1

Coda_EventScript_Sfida2::
	copyvar VAR_0x8000, VAR_SFIDA_2
	goto_if_eq VAR_0x8000, 0, Coda_EventScript_Duello2_0
	goto_if_eq VAR_0x8000, 1, Coda_EventScript_Duello2_1
	goto_if_eq VAR_0x8000, 2, Coda_EventScript_Duello2_2
	goto_if_eq VAR_0x8000, 3, Coda_EventScript_Duello2_3
	goto_if_eq VAR_0x8000, 4, Coda_EventScript_Duello2_4
	goto_if_eq VAR_0x8000, 5, Coda_EventScript_Duello2_5
	goto_if_eq VAR_0x8000, 6, Coda_EventScript_Duello2_6
	goto_if_eq VAR_0x8000, 7, Coda_EventScript_Duello2_7
	goto_if_eq VAR_0x8000, 8, Coda_EventScript_Duello2_8
	goto_if_eq VAR_0x8000, 9, Coda_EventScript_Duello2_9
	goto_if_eq VAR_0x8000, 10, Coda_EventScript_Duello2_10
	goto_if_eq VAR_0x8000, 11, Coda_EventScript_Duello2_11
	goto_if_eq VAR_0x8000, 12, Coda_EventScript_Duello2_12
	goto_if_eq VAR_0x8000, 13, Coda_EventScript_Duello2_13
	goto_if_eq VAR_0x8000, 14, Coda_EventScript_Duello2_14
	goto_if_eq VAR_0x8000, 15, Coda_EventScript_Duello2_15
	goto_if_eq VAR_0x8000, 16, Coda_EventScript_Duello2_16
	goto_if_eq VAR_0x8000, 17, Coda_EventScript_Duello2_17
	goto_if_eq VAR_0x8000, 18, Coda_EventScript_Duello2_18
	goto_if_eq VAR_0x8000, 19, Coda_EventScript_Duello2_19
	goto_if_eq VAR_0x8000, 20, Coda_EventScript_Duello2_20
	goto_if_eq VAR_0x8000, 21, Coda_EventScript_Duello2_21
	goto_if_eq VAR_0x8000, 22, Coda_EventScript_Duello2_22
	goto_if_eq VAR_0x8000, 23, Coda_EventScript_Duello2_23
	goto_if_eq VAR_0x8000, 24, Coda_EventScript_Duello2_24
	goto_if_eq VAR_0x8000, 25, Coda_EventScript_Duello2_25
	goto_if_eq VAR_0x8000, 26, Coda_EventScript_Duello2_26
	goto_if_eq VAR_0x8000, 27, Coda_EventScript_Duello2_27
	goto_if_eq VAR_0x8000, 28, Coda_EventScript_Duello2_28
	goto_if_eq VAR_0x8000, 29, Coda_EventScript_Duello2_29
	goto_if_eq VAR_0x8000, 30, Coda_EventScript_Duello2_30
	goto_if_eq VAR_0x8000, 31, Coda_EventScript_Duello2_31
	goto_if_eq VAR_0x8000, 32, Coda_EventScript_Duello2_32
	return

Coda_EventScript_Duello2_0::
	msgbox Coda_Text_Sfida0, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_1, Coda_Text_Sconfitta0
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_1::
	msgbox Coda_Text_Sfida1, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_2, Coda_Text_Sconfitta1
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_2::
	msgbox Coda_Text_Sfida2, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_3, Coda_Text_Sconfitta2
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_3::
	msgbox Coda_Text_Sfida3, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_4, Coda_Text_Sconfitta3
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_4::
	msgbox Coda_Text_Sfida4, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_5, Coda_Text_Sconfitta4
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_5::
	msgbox Coda_Text_Sfida5, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_6, Coda_Text_Sconfitta5
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_6::
	msgbox Coda_Text_Sfida6, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_7, Coda_Text_Sconfitta6
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_7::
	msgbox Coda_Text_Sfida7, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_8, Coda_Text_Sconfitta7
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_8::
	msgbox Coda_Text_Sfida8, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_9, Coda_Text_Sconfitta8
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_9::
	msgbox Coda_Text_Sfida9, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_10, Coda_Text_Sconfitta9
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_10::
	msgbox Coda_Text_Sfida10, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_11, Coda_Text_Sconfitta10
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_11::
	msgbox Coda_Text_Sfida11, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_12, Coda_Text_Sconfitta11
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_12::
	msgbox Coda_Text_Sfida12, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_13, Coda_Text_Sconfitta12
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_13::
	msgbox Coda_Text_Sfida13, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_14, Coda_Text_Sconfitta13
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_14::
	msgbox Coda_Text_Sfida14, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_15, Coda_Text_Sconfitta14
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_15::
	msgbox Coda_Text_Sfida15, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_16, Coda_Text_Sconfitta15
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_16::
	msgbox Coda_Text_Sfida16, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_17, Coda_Text_Sconfitta16
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_17::
	msgbox Coda_Text_Sfida17, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_18, Coda_Text_Sconfitta17
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_18::
	msgbox Coda_Text_Sfida18, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_19, Coda_Text_Sconfitta18
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_19::
	msgbox Coda_Text_Sfida19, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_20, Coda_Text_Sconfitta19
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_20::
	msgbox Coda_Text_Sfida20, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_21, Coda_Text_Sconfitta20
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_21::
	msgbox Coda_Text_Sfida21, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_22, Coda_Text_Sconfitta21
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_22::
	msgbox Coda_Text_Sfida22, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_23, Coda_Text_Sconfitta22
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_23::
	msgbox Coda_Text_Sfida23, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_24, Coda_Text_Sconfitta23
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_24::
	msgbox Coda_Text_Sfida24, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_25, Coda_Text_Sconfitta24
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_25::
	msgbox Coda_Text_Sfida25, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_1, Coda_Text_Sconfitta25
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_26::
	msgbox Coda_Text_Sfida26, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_2, Coda_Text_Sconfitta26
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_27::
	msgbox Coda_Text_Sfida27, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_3, Coda_Text_Sconfitta27
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_28::
	msgbox Coda_Text_Sfida28, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_4, Coda_Text_Sconfitta28
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_29::
	msgbox Coda_Text_Sfida29, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_5, Coda_Text_Sconfitta29
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_30::
	msgbox Coda_Text_Sfida30, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_6, Coda_Text_Sconfitta30
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_31::
	msgbox Coda_Text_Sfida31, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_7, Coda_Text_Sconfitta31
	goto Coda_EventScript_Esito2

Coda_EventScript_Duello2_32::
	msgbox Coda_Text_Sfida32, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_8, Coda_Text_Sconfitta32
	goto Coda_EventScript_Esito2

Coda_EventScript_Sfida3::
	copyvar VAR_0x8000, VAR_SFIDA_3
	goto_if_eq VAR_0x8000, 0, Coda_EventScript_Duello3_0
	goto_if_eq VAR_0x8000, 1, Coda_EventScript_Duello3_1
	goto_if_eq VAR_0x8000, 2, Coda_EventScript_Duello3_2
	goto_if_eq VAR_0x8000, 3, Coda_EventScript_Duello3_3
	goto_if_eq VAR_0x8000, 4, Coda_EventScript_Duello3_4
	goto_if_eq VAR_0x8000, 5, Coda_EventScript_Duello3_5
	goto_if_eq VAR_0x8000, 6, Coda_EventScript_Duello3_6
	goto_if_eq VAR_0x8000, 7, Coda_EventScript_Duello3_7
	goto_if_eq VAR_0x8000, 8, Coda_EventScript_Duello3_8
	goto_if_eq VAR_0x8000, 9, Coda_EventScript_Duello3_9
	goto_if_eq VAR_0x8000, 10, Coda_EventScript_Duello3_10
	goto_if_eq VAR_0x8000, 11, Coda_EventScript_Duello3_11
	goto_if_eq VAR_0x8000, 12, Coda_EventScript_Duello3_12
	goto_if_eq VAR_0x8000, 13, Coda_EventScript_Duello3_13
	goto_if_eq VAR_0x8000, 14, Coda_EventScript_Duello3_14
	goto_if_eq VAR_0x8000, 15, Coda_EventScript_Duello3_15
	goto_if_eq VAR_0x8000, 16, Coda_EventScript_Duello3_16
	goto_if_eq VAR_0x8000, 17, Coda_EventScript_Duello3_17
	goto_if_eq VAR_0x8000, 18, Coda_EventScript_Duello3_18
	goto_if_eq VAR_0x8000, 19, Coda_EventScript_Duello3_19
	goto_if_eq VAR_0x8000, 20, Coda_EventScript_Duello3_20
	goto_if_eq VAR_0x8000, 21, Coda_EventScript_Duello3_21
	goto_if_eq VAR_0x8000, 22, Coda_EventScript_Duello3_22
	goto_if_eq VAR_0x8000, 23, Coda_EventScript_Duello3_23
	goto_if_eq VAR_0x8000, 24, Coda_EventScript_Duello3_24
	goto_if_eq VAR_0x8000, 25, Coda_EventScript_Duello3_25
	goto_if_eq VAR_0x8000, 26, Coda_EventScript_Duello3_26
	goto_if_eq VAR_0x8000, 27, Coda_EventScript_Duello3_27
	goto_if_eq VAR_0x8000, 28, Coda_EventScript_Duello3_28
	goto_if_eq VAR_0x8000, 29, Coda_EventScript_Duello3_29
	goto_if_eq VAR_0x8000, 30, Coda_EventScript_Duello3_30
	goto_if_eq VAR_0x8000, 31, Coda_EventScript_Duello3_31
	goto_if_eq VAR_0x8000, 32, Coda_EventScript_Duello3_32
	return

Coda_EventScript_Duello3_0::
	msgbox Coda_Text_Sfida0, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_1, Coda_Text_Sconfitta0
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_1::
	msgbox Coda_Text_Sfida1, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_2, Coda_Text_Sconfitta1
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_2::
	msgbox Coda_Text_Sfida2, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_3, Coda_Text_Sconfitta2
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_3::
	msgbox Coda_Text_Sfida3, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_4, Coda_Text_Sconfitta3
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_4::
	msgbox Coda_Text_Sfida4, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_5, Coda_Text_Sconfitta4
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_5::
	msgbox Coda_Text_Sfida5, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_6, Coda_Text_Sconfitta5
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_6::
	msgbox Coda_Text_Sfida6, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_7, Coda_Text_Sconfitta6
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_7::
	msgbox Coda_Text_Sfida7, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_8, Coda_Text_Sconfitta7
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_8::
	msgbox Coda_Text_Sfida8, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_9, Coda_Text_Sconfitta8
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_9::
	msgbox Coda_Text_Sfida9, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_10, Coda_Text_Sconfitta9
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_10::
	msgbox Coda_Text_Sfida10, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_11, Coda_Text_Sconfitta10
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_11::
	msgbox Coda_Text_Sfida11, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_12, Coda_Text_Sconfitta11
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_12::
	msgbox Coda_Text_Sfida12, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_13, Coda_Text_Sconfitta12
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_13::
	msgbox Coda_Text_Sfida13, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_14, Coda_Text_Sconfitta13
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_14::
	msgbox Coda_Text_Sfida14, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_15, Coda_Text_Sconfitta14
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_15::
	msgbox Coda_Text_Sfida15, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_16, Coda_Text_Sconfitta15
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_16::
	msgbox Coda_Text_Sfida16, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_17, Coda_Text_Sconfitta16
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_17::
	msgbox Coda_Text_Sfida17, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_18, Coda_Text_Sconfitta17
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_18::
	msgbox Coda_Text_Sfida18, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_19, Coda_Text_Sconfitta18
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_19::
	msgbox Coda_Text_Sfida19, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_20, Coda_Text_Sconfitta19
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_20::
	msgbox Coda_Text_Sfida20, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_21, Coda_Text_Sconfitta20
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_21::
	msgbox Coda_Text_Sfida21, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_22, Coda_Text_Sconfitta21
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_22::
	msgbox Coda_Text_Sfida22, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_23, Coda_Text_Sconfitta22
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_23::
	msgbox Coda_Text_Sfida23, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_24, Coda_Text_Sconfitta23
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_24::
	msgbox Coda_Text_Sfida24, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_25, Coda_Text_Sconfitta24
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_25::
	msgbox Coda_Text_Sfida25, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_1, Coda_Text_Sconfitta25
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_26::
	msgbox Coda_Text_Sfida26, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_2, Coda_Text_Sconfitta26
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_27::
	msgbox Coda_Text_Sfida27, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_3, Coda_Text_Sconfitta27
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_28::
	msgbox Coda_Text_Sfida28, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_4, Coda_Text_Sconfitta28
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_29::
	msgbox Coda_Text_Sfida29, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_5, Coda_Text_Sconfitta29
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_30::
	msgbox Coda_Text_Sfida30, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_6, Coda_Text_Sconfitta30
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_31::
	msgbox Coda_Text_Sfida31, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_7, Coda_Text_Sconfitta31
	goto Coda_EventScript_Esito3

Coda_EventScript_Duello3_32::
	msgbox Coda_Text_Sfida32, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_8, Coda_Text_Sconfitta32
	goto Coda_EventScript_Esito3

Coda_EventScript_Sfida4::
	copyvar VAR_0x8000, VAR_SFIDA_4
	goto_if_eq VAR_0x8000, 0, Coda_EventScript_Duello4_0
	goto_if_eq VAR_0x8000, 1, Coda_EventScript_Duello4_1
	goto_if_eq VAR_0x8000, 2, Coda_EventScript_Duello4_2
	goto_if_eq VAR_0x8000, 3, Coda_EventScript_Duello4_3
	goto_if_eq VAR_0x8000, 4, Coda_EventScript_Duello4_4
	goto_if_eq VAR_0x8000, 5, Coda_EventScript_Duello4_5
	goto_if_eq VAR_0x8000, 6, Coda_EventScript_Duello4_6
	goto_if_eq VAR_0x8000, 7, Coda_EventScript_Duello4_7
	goto_if_eq VAR_0x8000, 8, Coda_EventScript_Duello4_8
	goto_if_eq VAR_0x8000, 9, Coda_EventScript_Duello4_9
	goto_if_eq VAR_0x8000, 10, Coda_EventScript_Duello4_10
	goto_if_eq VAR_0x8000, 11, Coda_EventScript_Duello4_11
	goto_if_eq VAR_0x8000, 12, Coda_EventScript_Duello4_12
	goto_if_eq VAR_0x8000, 13, Coda_EventScript_Duello4_13
	goto_if_eq VAR_0x8000, 14, Coda_EventScript_Duello4_14
	goto_if_eq VAR_0x8000, 15, Coda_EventScript_Duello4_15
	goto_if_eq VAR_0x8000, 16, Coda_EventScript_Duello4_16
	goto_if_eq VAR_0x8000, 17, Coda_EventScript_Duello4_17
	goto_if_eq VAR_0x8000, 18, Coda_EventScript_Duello4_18
	goto_if_eq VAR_0x8000, 19, Coda_EventScript_Duello4_19
	goto_if_eq VAR_0x8000, 20, Coda_EventScript_Duello4_20
	goto_if_eq VAR_0x8000, 21, Coda_EventScript_Duello4_21
	goto_if_eq VAR_0x8000, 22, Coda_EventScript_Duello4_22
	goto_if_eq VAR_0x8000, 23, Coda_EventScript_Duello4_23
	goto_if_eq VAR_0x8000, 24, Coda_EventScript_Duello4_24
	goto_if_eq VAR_0x8000, 25, Coda_EventScript_Duello4_25
	goto_if_eq VAR_0x8000, 26, Coda_EventScript_Duello4_26
	goto_if_eq VAR_0x8000, 27, Coda_EventScript_Duello4_27
	goto_if_eq VAR_0x8000, 28, Coda_EventScript_Duello4_28
	goto_if_eq VAR_0x8000, 29, Coda_EventScript_Duello4_29
	goto_if_eq VAR_0x8000, 30, Coda_EventScript_Duello4_30
	goto_if_eq VAR_0x8000, 31, Coda_EventScript_Duello4_31
	goto_if_eq VAR_0x8000, 32, Coda_EventScript_Duello4_32
	return

Coda_EventScript_Duello4_0::
	msgbox Coda_Text_Sfida0, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_1, Coda_Text_Sconfitta0
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_1::
	msgbox Coda_Text_Sfida1, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_2, Coda_Text_Sconfitta1
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_2::
	msgbox Coda_Text_Sfida2, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_3, Coda_Text_Sconfitta2
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_3::
	msgbox Coda_Text_Sfida3, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_4, Coda_Text_Sconfitta3
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_4::
	msgbox Coda_Text_Sfida4, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_5, Coda_Text_Sconfitta4
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_5::
	msgbox Coda_Text_Sfida5, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_6, Coda_Text_Sconfitta5
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_6::
	msgbox Coda_Text_Sfida6, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_7, Coda_Text_Sconfitta6
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_7::
	msgbox Coda_Text_Sfida7, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_8, Coda_Text_Sconfitta7
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_8::
	msgbox Coda_Text_Sfida8, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_9, Coda_Text_Sconfitta8
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_9::
	msgbox Coda_Text_Sfida9, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_10, Coda_Text_Sconfitta9
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_10::
	msgbox Coda_Text_Sfida10, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_11, Coda_Text_Sconfitta10
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_11::
	msgbox Coda_Text_Sfida11, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_12, Coda_Text_Sconfitta11
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_12::
	msgbox Coda_Text_Sfida12, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_13, Coda_Text_Sconfitta12
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_13::
	msgbox Coda_Text_Sfida13, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_14, Coda_Text_Sconfitta13
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_14::
	msgbox Coda_Text_Sfida14, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_15, Coda_Text_Sconfitta14
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_15::
	msgbox Coda_Text_Sfida15, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_16, Coda_Text_Sconfitta15
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_16::
	msgbox Coda_Text_Sfida16, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_17, Coda_Text_Sconfitta16
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_17::
	msgbox Coda_Text_Sfida17, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_18, Coda_Text_Sconfitta17
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_18::
	msgbox Coda_Text_Sfida18, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_19, Coda_Text_Sconfitta18
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_19::
	msgbox Coda_Text_Sfida19, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_20, Coda_Text_Sconfitta19
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_20::
	msgbox Coda_Text_Sfida20, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_21, Coda_Text_Sconfitta20
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_21::
	msgbox Coda_Text_Sfida21, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_22, Coda_Text_Sconfitta21
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_22::
	msgbox Coda_Text_Sfida22, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_23, Coda_Text_Sconfitta22
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_23::
	msgbox Coda_Text_Sfida23, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_24, Coda_Text_Sconfitta23
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_24::
	msgbox Coda_Text_Sfida24, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SFIDANTE_25, Coda_Text_Sconfitta24
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_25::
	msgbox Coda_Text_Sfida25, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_1, Coda_Text_Sconfitta25
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_26::
	msgbox Coda_Text_Sfida26, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_2, Coda_Text_Sconfitta26
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_27::
	msgbox Coda_Text_Sfida27, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_3, Coda_Text_Sconfitta27
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_28::
	msgbox Coda_Text_Sfida28, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_4, Coda_Text_Sconfitta28
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_29::
	msgbox Coda_Text_Sfida29, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_5, Coda_Text_Sconfitta29
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_30::
	msgbox Coda_Text_Sfida30, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_6, Coda_Text_Sconfitta30
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_31::
	msgbox Coda_Text_Sfida31, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_7, Coda_Text_Sconfitta31
	goto Coda_EventScript_Esito4

Coda_EventScript_Duello4_32::
	msgbox Coda_Text_Sfida32, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAPO_8, Coda_Text_Sconfitta32
	goto Coda_EventScript_Esito4

Coda_EventScript_Esito0::
@ CHI ERA. Le special che decidono cosa succede adesso lo leggono
@ da qui: un posto solo, invece di ripetere il numero ovunque.
	copyvar VAR_0x8000, VAR_SFIDA_0
	special GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, Coda_EventScript_Caduto0
@ era un capopalestra? allora e' uno di meno fra quelli che
@ possono toglierti la palestra
	goto_if_ge VAR_SFIDA_0, 25, Coda_EventScript_CapoBattuto0
@ era un Elite? allora hai appena aperto il suo tipo
	goto_if_lt VAR_SFIDA_0, 13, Palestra_EventScript_HaiVinto
@ Se quel tipo era gia' tuo non c'e' niente da annunciare:
@ alla Lega gli Elite tornano, e tornano gia' aperti.
	specialvar VAR_RESULT, SbloccaTipoElite
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiVinto
	msgbox Coda_Text_TipoAperto, MSGBOX_DEFAULT
	closemessage
	goto Palestra_EventScript_HaiVinto

Coda_EventScript_Esito1::
@ CHI ERA. Le special che decidono cosa succede adesso lo leggono
@ da qui: un posto solo, invece di ripetere il numero ovunque.
	copyvar VAR_0x8000, VAR_SFIDA_1
	special GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, Coda_EventScript_Caduto1
@ era un capopalestra? allora e' uno di meno fra quelli che
@ possono toglierti la palestra
	goto_if_ge VAR_SFIDA_1, 25, Coda_EventScript_CapoBattuto1
@ era un Elite? allora hai appena aperto il suo tipo
	goto_if_lt VAR_SFIDA_1, 13, Palestra_EventScript_HaiVinto
@ Se quel tipo era gia' tuo non c'e' niente da annunciare:
@ alla Lega gli Elite tornano, e tornano gia' aperti.
	specialvar VAR_RESULT, SbloccaTipoElite
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiVinto
	msgbox Coda_Text_TipoAperto, MSGBOX_DEFAULT
	closemessage
	goto Palestra_EventScript_HaiVinto

Coda_EventScript_Esito2::
@ CHI ERA. Le special che decidono cosa succede adesso lo leggono
@ da qui: un posto solo, invece di ripetere il numero ovunque.
	copyvar VAR_0x8000, VAR_SFIDA_2
	special GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, Coda_EventScript_Caduto2
@ era un capopalestra? allora e' uno di meno fra quelli che
@ possono toglierti la palestra
	goto_if_ge VAR_SFIDA_2, 25, Coda_EventScript_CapoBattuto2
@ era un Elite? allora hai appena aperto il suo tipo
	goto_if_lt VAR_SFIDA_2, 13, Palestra_EventScript_HaiVinto
@ Se quel tipo era gia' tuo non c'e' niente da annunciare:
@ alla Lega gli Elite tornano, e tornano gia' aperti.
	specialvar VAR_RESULT, SbloccaTipoElite
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiVinto
	msgbox Coda_Text_TipoAperto, MSGBOX_DEFAULT
	closemessage
	goto Palestra_EventScript_HaiVinto

Coda_EventScript_Esito3::
@ CHI ERA. Le special che decidono cosa succede adesso lo leggono
@ da qui: un posto solo, invece di ripetere il numero ovunque.
	copyvar VAR_0x8000, VAR_SFIDA_3
	special GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, Coda_EventScript_Caduto3
@ era un capopalestra? allora e' uno di meno fra quelli che
@ possono toglierti la palestra
	goto_if_ge VAR_SFIDA_3, 25, Coda_EventScript_CapoBattuto3
@ era un Elite? allora hai appena aperto il suo tipo
	goto_if_lt VAR_SFIDA_3, 13, Palestra_EventScript_HaiVinto
@ Se quel tipo era gia' tuo non c'e' niente da annunciare:
@ alla Lega gli Elite tornano, e tornano gia' aperti.
	specialvar VAR_RESULT, SbloccaTipoElite
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiVinto
	msgbox Coda_Text_TipoAperto, MSGBOX_DEFAULT
	closemessage
	goto Palestra_EventScript_HaiVinto

Coda_EventScript_Esito4::
@ CHI ERA. Le special che decidono cosa succede adesso lo leggono
@ da qui: un posto solo, invece di ripetere il numero ovunque.
	copyvar VAR_0x8000, VAR_SFIDA_4
	special GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, Coda_EventScript_Caduto4
@ era un capopalestra? allora e' uno di meno fra quelli che
@ possono toglierti la palestra
	goto_if_ge VAR_SFIDA_4, 25, Coda_EventScript_CapoBattuto4
@ era un Elite? allora hai appena aperto il suo tipo
	goto_if_lt VAR_SFIDA_4, 13, Palestra_EventScript_HaiVinto
@ Se quel tipo era gia' tuo non c'e' niente da annunciare:
@ alla Lega gli Elite tornano, e tornano gia' aperti.
	specialvar VAR_RESULT, SbloccaTipoElite
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiVinto
	msgbox Coda_Text_TipoAperto, MSGBOX_DEFAULT
	closemessage
	goto Palestra_EventScript_HaiVinto

Coda_EventScript_Caduto0::
	specialvar VAR_RESULT, SconfittaFatale
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiPerso
	msgbox Coda_Text_PalestraPersa, MSGBOX_DEFAULT
	buffernumberstring 0, VAR_GIORNO
	buffernumberstring 1, VAR_VITTORIE
	msgbox Coda_Text_BilancioFinale, MSGBOX_DEFAULT
	closemessage
	special SalvaLaPartita
	special FineDellaCorsa
	end

Coda_EventScript_Caduto1::
	specialvar VAR_RESULT, SconfittaFatale
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiPerso
	msgbox Coda_Text_PalestraPersa, MSGBOX_DEFAULT
	buffernumberstring 0, VAR_GIORNO
	buffernumberstring 1, VAR_VITTORIE
	msgbox Coda_Text_BilancioFinale, MSGBOX_DEFAULT
	closemessage
	special SalvaLaPartita
	special FineDellaCorsa
	end

Coda_EventScript_Caduto2::
	specialvar VAR_RESULT, SconfittaFatale
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiPerso
	msgbox Coda_Text_PalestraPersa, MSGBOX_DEFAULT
	buffernumberstring 0, VAR_GIORNO
	buffernumberstring 1, VAR_VITTORIE
	msgbox Coda_Text_BilancioFinale, MSGBOX_DEFAULT
	closemessage
	special SalvaLaPartita
	special FineDellaCorsa
	end

Coda_EventScript_Caduto3::
	specialvar VAR_RESULT, SconfittaFatale
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiPerso
	msgbox Coda_Text_PalestraPersa, MSGBOX_DEFAULT
	buffernumberstring 0, VAR_GIORNO
	buffernumberstring 1, VAR_VITTORIE
	msgbox Coda_Text_BilancioFinale, MSGBOX_DEFAULT
	closemessage
	special SalvaLaPartita
	special FineDellaCorsa
	end

Coda_EventScript_Caduto4::
	specialvar VAR_RESULT, SconfittaFatale
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiPerso
	msgbox Coda_Text_PalestraPersa, MSGBOX_DEFAULT
	buffernumberstring 0, VAR_GIORNO
	buffernumberstring 1, VAR_VITTORIE
	msgbox Coda_Text_BilancioFinale, MSGBOX_DEFAULT
	closemessage
	special SalvaLaPartita
	special FineDellaCorsa
	end

Coda_EventScript_CapoBattuto0::
	specialvar VAR_RESULT, SegnaCapoBattuto
	msgbox Coda_Text_CapoBattuto, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiVinto
	goto Coda_EventScript_ComincioLaLega

Coda_EventScript_CapoBattuto1::
	specialvar VAR_RESULT, SegnaCapoBattuto
	msgbox Coda_Text_CapoBattuto, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiVinto
	goto Coda_EventScript_ComincioLaLega

Coda_EventScript_CapoBattuto2::
	specialvar VAR_RESULT, SegnaCapoBattuto
	msgbox Coda_Text_CapoBattuto, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiVinto
	goto Coda_EventScript_ComincioLaLega

Coda_EventScript_CapoBattuto3::
	specialvar VAR_RESULT, SegnaCapoBattuto
	msgbox Coda_Text_CapoBattuto, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiVinto
	goto Coda_EventScript_ComincioLaLega

Coda_EventScript_CapoBattuto4::
	specialvar VAR_RESULT, SegnaCapoBattuto
	msgbox Coda_Text_CapoBattuto, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_RESULT, 0, Palestra_EventScript_HaiVinto
	goto Coda_EventScript_ComincioLaLega

@ L'ULTIMO DEGLI OTTO. Da domani non si difende piu' niente.
Coda_EventScript_ComincioLaLega::
	fadedefaultbgm
	playbgm MUS_VICTORY_LEAGUE, 0
	msgbox Coda_Text_LegaUno, MSGBOX_DEFAULT
	msgbox Coda_Text_LegaDue, MSGBOX_DEFAULT
	closemessage
	goto Palestra_EventScript_HaiVinto

Coda_Text_PalestraPersa:
	.string "Ti ha battuto in casa tua.\p"
	.string "La palestra passa di mano oggi stesso.\nNon c'e' ricorso: si sapeva.$"

Coda_Text_BilancioFinale:
	.string "{STR_VAR_1} giorni da capopalestra,\n{STR_VAR_2} incontri vinti.\p"
	.string "I tipi che hai aperto restano tuoi.\nIl resto ricomincia.$"

Coda_Text_CapoBattuto:
	.string "Se ne va con la sua squadra.\p"
	.string "Uno di meno fra quelli che possono\ntoglierti il posto.$"

Coda_Text_LegaUno:
	.string "Erano otto. Sono finiti.\p"
	.string "Nessuno in Hoenn puo' piu' venire\na prenderti la palestra.$"

Coda_Text_LegaDue:
	.string "Da domani cambia chi bussa.\p"
	.string "Niente piu' ragazzini con due Pokemon:\n"
	.string "solo gente che ha un nome.\p"
	.string "E da qui in avanti ogni sconfitta\ne' l'ultima.$"

Coda_Text_TipoAperto:
	.string "Hai battuto un Elite.\p"
	.string "Il tipo {STR_VAR_1} e' tuo: nella\n"
	.string "prossima corsa potrai sceglierlo.$"

Coda_Text_Sfida0:
	.string "Ho sentito che qui c'e' una palestra nuova.$"

Coda_Text_Sconfitta0:
	.string "Va bene, hai vinto tu. Ci riprovo.$"

Coda_Text_Sfida1:
	.string "Sei tu il nuovo? Non sembri granche'.$"

Coda_Text_Sconfitta1:
	.string "Non sembravi granche'. Mi sbagliavo.$"

Coda_Text_Sfida2:
	.string "Vengo da lontano apposta.$"

Coda_Text_Sconfitta2:
	.string "Sono venuto da lontano per questo. Ne valeva la pena.$"

Coda_Text_Sfida3:
	.string "Passavo di qui. Facciamo due tiri.$"

Coda_Text_Sconfitta3:
	.string "Uff. Rimetto a posto il cestino e vado.$"

Coda_Text_Sfida4:
	.string "Ho scalato di peggio.$"

Coda_Text_Sconfitta4:
	.string "Le pietre non si spostano. Io si'.$"

Coda_Text_Sfida5:
	.string "Non voglio rovinarmi il trucco. Faccia veloce.$"

Coda_Text_Sconfitta5:
	.string "Ecco, adesso ho il trucco rovinato.$"

Coda_Text_Sfida6:
	.string "Il mare oggi non dava niente.$"

Coda_Text_Sconfitta6:
	.string "L'acqua trova sempre una strada. Oggi no.$"

Coda_Text_Sfida7:
	.string "Le ho chiesto se vincevo. Non ha risposto.$"

Coda_Text_Sconfitta7:
	.string "Si spegne cosi', la fiammella.$"

Coda_Text_Sfida8:
	.string "Suono meglio di come combatto. Forse.$"

Coda_Text_Sconfitta8:
	.string "Mi si e' scaricato tutto insieme.$"

Coda_Text_Sfida9:
	.string "Mio nipote dice che sei forte. Vediamo.$"

Coda_Text_Sconfitta9:
	.string "Il pelo e' a posto. L'orgoglio meno.$"

Coda_Text_Sfida10:
	.string "Ai miei tempi le palestre erano piu' dure.$"

Coda_Text_Sconfitta10:
	.string "Coccole dopo. Prima si perde.$"

Coda_Text_Sfida11:
	.string "I miei volano. I tuoi?$"

Coda_Text_Sconfitta11:
	.string "Torno su e ci ripenso.$"

Coda_Text_Sfida12:
	.string "Vengo a vedere se la voce e' vera.$"

Coda_Text_Sconfitta12:
	.string "Non capita spesso. Ricordamelo.$"

Coda_Text_Sfida13:
	.string "Zie', occhio che sono parecchio forte.$"

Coda_Text_Sconfitta13:
	.string "Zie'. Non me l'aspettavo proprio.$"

Coda_Text_Sfida14:
	.string "So gia' come va a finire.$"

Coda_Text_Sconfitta14:
	.string "L'avevo previsto. Fa male lo stesso.$"

Coda_Text_Sfida15:
	.string "Senti che pezzaccio.$"

Coda_Text_Sconfitta15:
	.string "Il pezzaccio stavolta l'hai fatto tu.$"

Coda_Text_Sfida16:
	.string "Sono venuto da molto lontano.$"

Coda_Text_Sconfitta16:
	.string "Sono venuto da molto lontano per perdere. Ne valeva la pena.$"

Coda_Text_Sfida17:
	.string "Niente trucchi. Solo braccia.$"

Coda_Text_Sconfitta17:
	.string "Braccia buone anche le tue. Mi arrendo.$"

Coda_Text_Sfida18:
	.string "Guarda in alto, capopalestra.$"

Coda_Text_Sconfitta18:
	.string "Guardavo in alto. Sono caduto.$"

Coda_Text_Sfida19:
	.string "Sotto i piedi c'e' piu' di quanto credi.$"

Coda_Text_Sconfitta19:
	.string "Sotto i piedi c'era anche questa.$"

Coda_Text_Sfida20:
	.string "Sono qui da prima di te.$"

Coda_Text_Sconfitta20:
	.string "Ero qui da prima di te. Resto comunque.$"

Coda_Text_Sfida21:
	.string "Piccoli. Ma sono tanti.$"

Coda_Text_Sconfitta21:
	.string "Mi hai bruciato le ali. Ricrescono.$"

Coda_Text_Sfida22:
	.string "Ti passa. Prima o poi.$"

Coda_Text_Sconfitta22:
	.string "Il veleno agisce piano. Tu no.$"

Coda_Text_Sfida23:
	.string "Fa freddo, qui dentro? Aspetta.$"

Coda_Text_Sconfitta23:
	.string "Si e' sciolto tutto. Che disdetta.$"

Coda_Text_Sfida24:
	.string "Niente di speciale. E' il punto.$"

Coda_Text_Sconfitta24:
	.string "Tipo Normale. Ci hai fatto caso, alla fine.$"

Coda_Text_Sfida25:
	.string "Insegno a dei ragazzini. Adesso vengo a imparare io.$"

Coda_Text_Sconfitta25:
	.string "Insegno ai ragazzini. Oggi ho imparato io.$"

Coda_Text_Sfida26:
	.string "L'onda arriva sempre. Oggi arriva a te.$"

Coda_Text_Sconfitta26:
	.string "L'onda si e' ritirata. Torna sempre.$"

Coda_Text_Sfida27:
	.string "Alla mia eta' si ride e si vince. In quest'ordine.$"

Coda_Text_Sconfitta27:
	.string "Ho riso anche stavolta. Che ci vuoi fare.$"

Coda_Text_Sfida28:
	.string "Mio nonno diceva di non scaldarsi troppo. Pazienza.$"

Coda_Text_Sconfitta28:
	.string "Mi sono scaldata troppo. Come sempre.$"

Coda_Text_Sfida29:
	.string "Una palestra ce l'ho anch'io. Ne voglio due.$"

Coda_Text_Sconfitta29:
	.string "Una palestra mi basta. Tienti la tua.$"

Coda_Text_Sfida30:
	.string "Dall'alto ho visto quanto sei arrivato in alto.$"

Coda_Text_Sconfitta30:
	.string "Dall'alto avevo visto giusto. Sei forte.$"

Coda_Text_Sfida31:
	.string "Mio fratello resta a casa. Basto io.$"

Coda_Text_Sconfitta31:
	.string "Mio fratello aveva ragione a restare a casa.$"

Coda_Text_Sfida32:
	.string "Con eleganza, ti tolgo la palestra.$"

Coda_Text_Sconfitta32:
	.string "Con eleganza, mi ritiro.$"

