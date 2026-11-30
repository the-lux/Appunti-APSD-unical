> [!definizione]
> Le formule di scalabilità servono a misurare e prevedere i tempi di coordinazione ed esecuzione di processi

I tre mattoni di base sono: il tempo seriale ==`Ts`== (quanto ci vorrebbe con 1 solo processore), il tempo parallelo ==`Tp`== (quanto ci vuole con `p` processori), e l'overhead ==`To`== (il "costo sprecato" della coordinazione). Tutto il resto — speedup, efficienza, isoefficiency — si ricava da questi tre.

# Le quantità fondamentali

| `p`<br>p è il numero di processori                                                                                                                                                                                                                                               |
| -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `n`<br>Dimensione del problema                                                                                                                                                                                                                                                   |
| `Ts  =  tempo seriale`<br><br>Il tempo che ci vuole per risolvere il problema su ==**1 solo processore**==, senza alcuna parallelizzazione. È la misura base del problema. Spesso dipende dalla dimensione n: es. ==Ts = n, o Ts = n², o Ts = 2n.==                              |
| `Tp  =  Ts  +  To`<br><br>==Il tempo parallelo con p processori==. È la somma del lavoro utile diviso per i processori (Ts/p) più l'overhead distribuito. In genere l'esercizio ti dà direttamente To.                                                                           |
| `To  =  overhead`<br><br>Il "tempo sprecato" in comunicazione, sincronizzazione e idle dei processori. È l'==extra-costo della parallelizzazione==. Tipicamente dipende da p e n<br>es. To = 2·p·log p, o To = 8·p·log p, ecc. **Questo è ciò che l'esercizio ti dà come dato.** |
# Formule per esame

| `S  =  Ts  /  Tp`<br><br>Lo ==speedup==: quante volte è più veloce la versione parallela rispetto a quella seriale. Idealmente sarebbe = p (speedup lineare), ma in pratica S < p.                                   |
| -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| $$E=\frac{S}{p}=\frac{Ts}{p * Tp}$$<br>L'==efficienza==: quanto bene sto usando i processori. Varia tra 0 e 1. E=1 = perfetto, ogni processore lavora al 100%. E=0.5 = metà del tempo i processori sono in overhead. |
| $$E=\frac{T_s}{(T_s + T_o)}$$<br>Questa è la forma che usi all'esame per risolvere i problemi di ==isoefficiency==. Si ricava sostituendo Tp = (Ts + To)/p nella formula dell'efficienza.                            |
| $$E_1=E_2 \Rrightarrow \frac{T_{o1}}{T_{s1}} =\frac{T_{o1}}{T_{s1}}$$<br>Questa è la formula "veloce" per i problemi di ==isoefficiency== quando l'efficienza tra due processi deve rimanere costante (uguale)       |
|                                                                                                                                                                                                                      |



Tempi di ordinamento 
Proprietà del ipercubo 
Mesh 2D