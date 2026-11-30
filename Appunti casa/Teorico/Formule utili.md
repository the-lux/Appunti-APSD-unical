# Legge di Amdahl
`Speedup = 1 / (f + (1-f)/n) → per n→∞: Speedup_max = 1/f`
Dove **f** è la frazione seriale del codice (non parallelizzabile). Se f=5%, lo speedup massimo teorico è 20×, indipendentemente dal numero di processori.
##### Valutazione delle reti di interconnessione statica
![[image-1.png]]
##### Valutazione delle reti di interconnessione dinamica
![[image-2.png]]