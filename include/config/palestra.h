#ifndef GUARD_CONFIG_PALESTRA_H
#define GUARD_CONFIG_PALESTRA_H

// IL CAPOPALESTRA — configurazione del gioco.

// Nuova partita = schermata di creazione e poi subito in palestra, senza
// camion e senza professore.
//
// IL NOME INGANNA: non e' un banco di prova, e' il gioco. Si chiamava cosi'
// quando la schermata di creazione non esisteva ancora. Mettendolo a FALSE
// torna l'apertura di Smeraldo — il camion, Birch, il Pokemon da scegliere —
// che con un capopalestra non c'entra niente.
#define MODO_PROVA TRUE

// COLLAUDO: la partita si avvia da sola, senza toccare un tasto, e finisce
// dritta in palestra. Serve a far girare il gioco sotto il debugger per
// vedere DOVE si atterra davvero, invece di indovinarlo. Va spento prima di
// giocare: salta tutte le scelte.
#define MODO_COLLAUDO FALSE

// Con FALSE il collaudo attraversa la schermata di creazione vera invece di
// saltarla: serve a provare proprio quel pezzo.
#define COLLAUDO_SALTA_SCELTE FALSE
// da quale allenatore parte il pilota automatico (per riprodurre una scelta)
#define COLLAUDO_AVATAR 1
// col collaudo acceso, parte dritto dal torneo
#define COLLAUDO_TORNEO FALSE

// Per guardare gli Elite senza farsi quattro sfide prima: il contatore parte
// gia' a un passo dalla soglia, cosi' il primo della fila e' un Elite.
// Va spento per giocare: altrimenti il primo giorno si apre con Justina.
#define PROVA_ELITE_SUBITO FALSE

// Per provare il torneo senza giocare venti giornate: la partita comincia
// gia' con una squadra alla soglia, e coi tipi di Justina e Mirmo aperti,
// cosi' finiscono nel tabellone. Le scelte le fai comunque tu.
// Va spento per giocare sul serio.
#define PROVA_TORNEO FALSE

// Per vedere il bar pieno senza battere prima mezzo mondo: segna come gia'
// battuti qualche Elite e qualche capopalestra. Va spento per giocare.
#define PROVA_BAR FALSE

// LA DISUBBIDIENZA NON HA SENSO QUI.
//
// Nel gioco originale i Pokemon oltre un certo livello ti ignorano finche'
// non prendi la medaglia che ti autorizza a comandarli. Ma qui le medaglie
// le DAI TU: sei il capopalestra, non le prendi mai, e il tetto resta a
// dieci per sempre. Ogni premio, ogni leggendario, ogni Pokemon cresciuto
// oltre il livello dieci si metteva a dormire in mezzo alla lotta.
//
// E dalla ottava generazione la regola vale anche per i Pokemon TUOI, in
// base al livello a cui li hai presi: quindi non c'era nemmeno modo di
// aggirarla allevandoli da piccoli.
#define DISUBBIDIENZA FALSE

// Anche gli sfidanti possono avere un cromatico. Uno su quaranta: piu' raro
// del tuo (uno su dieci fra i premi), perche' il tuo te lo sei scelto e il
// suo te lo trovi davanti. Serve a far esistere il momento in cui esce dalla
// palla qualcosa che non ti aspettavi.
#define CROMATICO_AVVERSARIO 40

// Quanti Pokemon si schierano. Nelle sfide di tutti i giorni pochi, cosi' la
// giornata ne regge parecchie; negli eventi tutti e sei, perche' devono durare.
#define SQUADRA_SFIDA      3
#define SQUADRA_EVENTO     6

// Gli sfidanti: il tempo alza il pavimento, la fama alza il soffitto.
// Cioe': tutti crescono col passare delle settimane (prevedibile, ci si
// prepara), ma e' la fama a decidere ogni quanto arriva quello fuori scala.
#define LIVELLO_BASE          5    // il pavimento: sotto questo non si scende
// Quanto stanno SOPRA i tuoi due migliori gli sfidanti di tutti i giorni.
// Un pelo, non una montagna: devono impensierirti senza fermare la giornata.
#define SCARTO_SFIDANTE       1
// Gli Elite invece sono un muro: cinque sopra di te, tutti i giorni.
// NEGATIVO: gli Elite stanno SOTTO di te. A decidere e' la squadra.
#define BONUS_ELITE          -2
// IL TORNEO: l'invito arriva quando il tuo piu' forte tocca questo livello.
// Qui non si gira per l'erba alta a livellare: si combatte cinque volte al
// giorno e basta. Quindi ogni lotta deve pesare.
// Quante volte l'esperienza normale. Adesso che gli sfidanti stanno al tuo
// passo, ogni lotta vale sempre: non ci sono piu' le giornate contro gente
// di dieci livelli sotto che non dava niente.
#define ESPERIENZA_PER       3

#define LIVELLO_TORNEO      40
#define BONUS_TORNEO         6   // quanto sono sopra di te i capipalestra
#define BONUS_PROMOZIONE     8   // quanto salgono gli sfidanti dopo il torneo
// Quanto stanno sopra di te i capipalestra che vengono a prenderti il posto.
// Non e' il torneo: li' vai tu da loro, e ci vai preparato. Qui arrivano a
// casa tua in mezzo a una giornata di lavoro, quindi un filo meno.
#define BONUS_DIFESA         4

// LA FINE DELLA CORSA, quella buona.
//
// Alla Lega ogni giornata sono cinque nomi grossi e ogni sconfitta e'
// l'ultima. Sopravvivere a sette giornate cosi' vuol dire aver vinto.
// Non serve un avversario finale: il finale e' il mestiere fatto bene
// abbastanza a lungo, che e' quello che il gioco ha raccontato dall'inizio.
#define GIORNATE_ALLA_LEGA   7

// La schermata d'apertura disegnata da Mirko: si vede all'accensione e resta
// dietro la scritta del titolo. Spegnendolo tornano Rayquaza e le nuvole.
#define APERTURA_NOSTRA TRUE

#define FAMA_PER_ASSO       250    // quanta fama serve perche' arrivi un asso

#define BONUS_ASSO            8    // quanto e' sopra la media, quello fuori scala

u32 LivelloSfidanteOggi(void);
u32 FormaPerLivello(u32 specie, u32 livello, u32 seme);
struct Pokemon;
u32 SquadraDiProva(struct Pokemon *party, u16 trainerNum);
u32 TipoVeroDi(u32 tipoPalestra);
#define QUANTE_PALESTRE 18

#endif // GUARD_CONFIG_PALESTRA_H
