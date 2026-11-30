#notebooklm
L'**ipercubo** e l'algoritmo di routing **E-cube** rappresentano concetti fondamentali nello studio delle reti di interconnessione statica per sistemi paralleli. Di seguito trovi una spiegazione dettagliata basata sui materiali forniti, con l'aggiunta di altri modelli di routing utili per l'esame.

### 1. L'Ipercubo (Hypercube)

L'ipercubo è un caso speciale di mesh a $d$ dimensioni, dove $d = \log p$ ($p$ è il numero totale di nodi). Viene costruito ricorsivamente: un ipercubo di dimensione $d$ si ottiene collegando i nodi corrispondenti di due ipercubi di dimensione $d-1$.

**Proprietà fondamentali:**

- **Numero di nodi:** Un ipercubo di dimensione $d$ possiede $2^d$ nodi.
- **Grado dei nodi:** Ogni nodo ha esattamente $d$ (ovvero $\log p$) vicini.
- **Diametro:** La distanza massima tra due nodi qualsiasi è $d = \log p$.
- **Etichettatura dei nodi:** I nodi sono identificati da stringhe binarie di lunghezza $d$. Due nodi sono direttamente collegati (vicini) se e solo se le loro etichette differiscono per **un solo bit**.
- **Distanza di Hamming:** La distanza minima tra due nodi è pari al numero di posizioni di bit in cui le loro etichette differiscono.

### 2. Algoritmo di Routing E-cube

Il routing **E-cube** è un meccanismo **deterministico** e **minimo** utilizzato specificamente per gli ipercubi per determinare il percorso di un messaggio dalla sorgente ($P_s$) alla destinazione ($P_d$) evitando deadlock.

**Logica di funzionamento:**

1. **Operazione XOR:** Si esegue l'operazione bit a bit XOR tra l'indirizzo binario della sorgente ($P_s$) e quello della destinazione ($P_d$).
2. **Scelta della direzione:** Il messaggio viene inviato lungo la dimensione $k$ corrispondente al **bit meno significativo (LSB)** che risulta diverso da zero nell'operazione XOR.
3. **Iterazione:** Il processo viene ripetuto in ogni nodo intermedio (confrontando l'indirizzo del nodo corrente con quello di destinazione) finché il risultato dello XOR non è zero, indicando che la destinazione è stata raggiunta.

**Esempio pratico:** Per inviare un messaggio dal nodo **010** al nodo **111**:

- $010 \text{ XOR } 111 = 101$.
- Il bit meno significativo (posizione 0) è 1.
- **Step 1:** Il messaggio si muove lungo la dimensione 0: $010 \to 011$.
- Nuovo XOR: $011 \text{ XOR } 111 = 100$.
- Il bit differente è alla posizione 2.
- **Step 2:** Il messaggio si muove lungo la dimensione 2: $011 \to 111$. Arrivo.

---

### Altri algoritmi e concetti di routing per l'esame

Oltre all'E-cube, nei test preliminari e nelle tracce d'esame compaiono spesso i seguenti modelli, che è bene conoscere per gestire i calcoli di overhead e le domande teoriche:

#### Tipi di meccanismi di instradamento:

- **Deterministico:** Determina un percorso unico e fisso per ogni coppia sorgente-destinazione (es. E-cube).
- **Adattivo:** Utilizza informazioni sullo stato della rete (congestione) per cambiare percorso dinamicamente.
- **Minimo vs Non minimo:** Il routing minimo sceglie sempre il cammino più breve, mentre quello non minimo può allungare il percorso per aggirare zone congestionate.

#### Protocolli di trasferimento (Costi di comunicazione):

- **Store-and-Forward:** Il messaggio viene ricevuto interamente da un nodo prima di essere inoltrato al successivo. È il meno efficiente. Costo: $t_{comm} = t_s + (m t_w + t_h)l$.
- **Packet Routing:** Il messaggio è diviso in pacchetti inoltrati in pipeline. Ogni pacchetto ha un header. Costo: $t_{comm} = t_s + t_h l + t_w m$.
- **Cut-Through:** Il messaggio è diviso in unità minime chiamate **flit**. Il primo flit "prenota" il percorso per i successivi, riducendo drasticamente l'overhead dell'header. È il modello più utilizzato per le stime di costo semplificate: $t_{comm} \approx t_s + t_w m$.

#### Strategie avanzate:

- **Dimension-Ordered Routing:** Utilizzato per le mesh; il messaggio percorre interamente una dimensione (es. tutte le X) prima di passare alla successiva (es. Y) per prevenire cicli e deadlock.
- **Two-Step Routing (Randomized):** Per evitare la formazione di "hot-spots" (congestione), il messaggio viene inviato prima a un nodo intermedio scelto casualmente e poi inoltrato alla destinazione finale.