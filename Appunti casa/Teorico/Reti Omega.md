Una **rete Omega** è una rete di interconnessione usata per collegare N ingressi (nodi) a N uscite tramite $\log_2N$ stadi (o switch) perché ogni stadio ha 2 ingressi e 2 uscite

Ogni nodo (ingresso o uscita) si identifica con un indirizzo binario esempio a 3 bit: da **000** a **111**.

## Due regole fondamentali

### Regola 1 — Come si instrada un pacchetto (routing bit per bit)

Al **stadio k** (k=1,2,3), lo switch guarda il **k-esimo bit della destinazione**:

- Se quel bit è **0** → esce dall'**uscita alta** dello switch
- Se quel bit è **1** → esce dall'**uscita bassa** dello switch
es. k=2     010   ->   va sotto
### Regola 2 — Come sono collegati gli stadi (perfect shuffle)

Tra uno stadio e il successivo, i fili sono collegati con un **perfect shuffle**: l'indirizzo del filo viene ottenuto **ruotando i bit a sinistra di 1 posizione** (rotazione ciclica).

Se un filo ha indirizzo `b₀b₁b₂`, dopo lo shuffle diventa `b₁b₂b₀`.

![[image-6.png|436]]

## Esempio concreto: routing di un pacchetto

Mandiamo un pacchetto da **ingresso 000** a **uscita 101**.

Lo switch che riceve un pacchetto guarda il bit della destinazione corrispondente al suo stadio.c  Percorso passo per passo: da **000** a **101**

La destinazione è **101**, quindi i tre bit da leggere in sequenza sono: **1**, **0**, **1**.

**Stadio 1** → leggo il bit più significativo della destinazione: è **1** → esco dall'uscita **bassa**.

**Stadio 2** → leggo il secondo bit della destinazione: è **0** → esco dall'uscita **alta**.

**Stadio 3** → leggo il terzo bit della destinazione: è **1** → esco dall'uscita **bassa**.

Risultato: il pacchetto arriva all'uscita **101**. ✓
## Quando si verifica la congestione 

Quando due pacchetti uno da **A** (da `a₀a₁a₂` a `a'₀a'₁a'₂`) e uno da **B** (da `b₀b₁b₂` a `b'₀b'₁b'₂`) si congestionano se in qualche punto della rete vogliono usare la stessa risorsa.
### Congestione allo stadio k (dentro uno switch)

Due pacchetti entrano nello **stesso switch** dello stadio k **e** vogliono uscire dalla ==**stessa uscita**.==

Per lo stadio k, lo switch è identificato dai primi **k-1** bit della sorgente, e l'uscita scelta è il **k-esimo bit della destinazione**:

| Stadio | Stesso switch se...             | Stessa uscita se... |
| ------ | ------------------------------- | ------------------- |
| 1      | `a₀ = b₀`                       | `a'₀ = b'₀`         |
| 2      | `a₀=b₀` AND `a₁=b₁`             | `a'₁ = b'₁`         |
| 3      | `a₀=b₀` AND `a₁=b₁` AND `a₂=b₂` | `a'₂ = b'₂`         |

Ma se `a₀a₁a₂ = b₀b₁b₂` i due pacchetti vengono dallo **stesso ingresso**, il che è banalmente un conflitto ovunque — di solito gli esercizi lo escludono.
![[image-7.png]]
### Congestione sul filo tra stadio k e stadio k+1

Due pacchetti vengono da **switch diversi** allo stadio k, ma il perfect shuffle li manda sullo **stesso ingresso** dello stadio k+1. Questo accade quando escono dalla **stessa uscita** dei loro rispettivi switch, pur venendo da switch diversi:

|Tra stadi|Switch diversi se...|Stessa uscita se...|
|---|---|---|
|1 → 2|`a₀ ≠ b₀`|`a'₀ = b'₀`|
|2 → 3|`a₀=b₀` XOR `a₁=b₁` (o entrambi diversi)|`a'₁ = b'₁`|
### La regola unificante

In qualsiasi punto della rete, la congestione si riduce sempre a questo:

> **Due pacchetti si congestionano ↔ percorrono lo stesso filo (o switch) nello stesso stadio.**

Il bit della **sorgente** determina _dove sei_ (quale switch), il bit della **destinazione** determina _dove vai_ (quale uscita). Se due pacchetti sono nello stesso posto e vogliono andare nella stessa direzione → congestione.
