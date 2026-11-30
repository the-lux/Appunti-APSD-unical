Sulla base del file **APSD.pdf** e dei documenti relativi alle tracce d'esame (**Preliminare_** e **Traccia_**), ecco le formule fondamentali suddivise per categoria, essenziali per risolvere i calcoli di performance, reti e algoritmi.

### 1. Metriche di Performance e Costo
Queste formule sono alla base dei primi esercizi di quasi ogni test preliminare e dello scritto.
 [[E-learning.c]]
- **Speedup ($S$):** Definito come il rapporto tra il tempo di esecuzione sequenziale ($T_s$) e quello parallelo ($T_p$). $$S = \frac{T_s}{T_p}$$ $$ S= O(n/ln\space n)$$
- **Efficienza ($E$):** Misura la frazione di tempo in cui un processore è effettivamente utilizzato. $$E = \frac{S}{p} = \frac{T_s}{p \cdot T_p}$$
  A causa dei limiti inferiore e superiore dell’accelerazione, è un numero compreso tra 0 e 1. 
  Se E = 1, il programma ha una speedup lineare.<span style="color:rgb(0, 176, 80)"><span style="color:rgb(0, 176, 80)"> </span></span>
  Se E < 1/p, il programma mostra un rallentamento (cioè il calcolo parallelo è inutile!”)

- **Relazione Efficienza-Overhead:** Utile per esercizi dove $T_o$ è noto. $$E = \frac{1}{1 + \frac{T_o}{T_s}}$$
- **Overhead Parallelo Totale ($T_o$):** Il tempo totale speso dai processori in attività non utili (comunicazione, inattività, sincronizzazione). $$T_o = p \cdot T_p - T_s$$
- **Costo di un sistema parallelo:** Definito come il prodotto del tempo parallelo per il numero di processori. $$Costo = p \cdot T_p$$

### 2. Leggi di Scalabilità

Fondamentali per determinare i limiti teorici del parallelismo.

#### **Legge di Amdahl:** 
Determina lo speedup massimo possibile data una frazione seriale $f$ (parte di codice non parallelizzabile). $$S(n) = \frac{n}{1 + (n - 1)f}$$ Per $n \to \infty$, lo speedup massimo tende a $\frac{1}{f}$.
#### Funzione di Isoefficienza

La **funzione di isoefficienza** $W(p)$ determina il tasso di crescita della dimensione del problema $W$ rispetto al numero di processori $p$ necessario a mantenere l'efficienza costante:

$$W = K \cdot T_o(W, p)$$

dove $K = \dfrac{E}{1 - E}$ è una costante legata all'efficienza desiderata $E$.

$T_o(W, p)$ indica che l'overhead può dipendere sia dalla dimensione del problema $W$ che dal numero di processori $p$. Ad esempio, un overhead della forma:

$$T_o = p \cdot \log(W) \cdot \log(p)$$

dipende da entrambe le variabili, rendendo necessario risolvere un'equazione più complessa per ricavare $W$ in funzione di $p$.

> **Esempio ricorrente:** Se l'overhead è $T_o = 2p \log p$, la funzione di isoefficienza risultante è $\Theta(p \log p)$.

##### Definizione di W (Work)

$W$ rappresenta la **quantità totale di lavoro** del problema, equivalente al tempo necessario per risolverlo su un singolo processore, ovvero il tempo seriale $T_s$:

$$W = T_s$$
### 3. Reti di Interconnessione

Utilizzate per calcolare distanze, routing e tempi di comunicazione.

- **Ipercubo ($d$ dimensioni, $p = 2^d$ nodi):**
    - **Diametro:** $\log p$.
    - **Ampiezza di bisezione:** $p/2$.
    - **Connettività degli archi:** $\log p$.
    - **Distanza di Hamming:** La distanza tra due nodi è il numero di bit differenti nelle loro etichette binarie.
- **Rete Omega ($p$ ingressi/uscite):**
    - **Numero di stadi:** $\log p$.
    - **Nodi di commutazione:** $\frac{p}{2} \log p$.
    - **Routing (Left Rotation):** L'ingresso $i$ è collegato all'uscita $j$ secondo la formula: $j = 2i$ se $0 \le i \le \frac{p}{2} - 1$ oppure $j = 2i + 1 - p$ se $\frac{p}{2} \le i \le p - 1$.
    - Il costo della rete cresce al crescere di  $p\cdot log\space p$ .

### 4. Costi di Comunicazione

Queste formule servono per stimare il tempo di trasferimento dei messaggi ($t_{comm}$).

- **Modello Store-and-Forward:** $t_{comm} = t_s + (m \cdot t_w + t_h)l$.
- **Modello Cut-Through (e Packet Routing):** $t_{comm} = t_s + t_h \cdot l + t_w \cdot m$.
- **Modello Semplificato (comune negli esercizi):** $$t_{comm} = t_s + t_w \cdot m$$
    - $t_s$: tempo di avvio (startup).
    - $t_w$: tempo di trasferimento per parola.
    - $m$: dimensione del messaggio.
    - $l$: numero di salti (hops).

### 5. Algoritmi di Sorting (Bitonic Sort)

- **Complessità temporale parallela:** $\Theta(\log^2 n)$. [[APSD.pdf#page=224|Vai a spiegazione (porco)]]
- **Fasi di ordinamento:** Per un ipercubo, il tempo è proporzionale a $T_w \cdot \log^2 N$ (trascurando la computazione).
- **Tempo Compare-Split:** Quando un nodo ha $n/p$ elementi, il tempo dell'operazione è proporzionale a $n/p$.
- **Identificazione Partner (XOR):** In MPI, per trovare il nodo con cui scambiare i dati al passo `bitpos` in un ipercubo di dimensione `dim`: `other = rank ^ (1 << (dim - 1 - bitpos))`
- **Bitonic Sort per ipercubi**: il tempo parallelo è $Tp = Θ(log^2n)$
- Algoritmo sequenziale ottimale di sort (es. mergesort) $log(n/p)$.

### 6. MPI_Type_vector (Calcolo della dimensione)

Negli esercizi sullo scritto, è fondamentale calcolare la dimensione occupata in memoria da un tipo derivato: $$\text{Dimensione} = (\text{nblocks} - 1) \times \text{stride} + \text{blocklength}$$ Questa formula serve per allocare correttamente i buffer di ricezione (`vr`) quando si usano stride non unitari.

