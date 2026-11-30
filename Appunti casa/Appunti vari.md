### Basi dell'ordinamento parallelo
Il limite inferiore seriale è O(n log n). Con n processori, il limite inferiore parallelo è O(log n)
### Compare-Exchange e Compare-Split
- Operazione base del sorting parallelo. **Compare-exchange** (==un elemento per processore==): Pᵢ e Pⱼ si scambiano gli elementi, Pᵢ mantiene il minimo e Pⱼ il massimo. 
- **Compare-split** (==n/p elementi per processore==): ogni processo invia il proprio blocco al vicino, li unisce e mantiene la metà appropriata.
### Sorting Networks
Reti fisse di comparatori (dispositivi con 2 ingressi e 2 uscite: min e max). La velocità è proporzionale alla profondità della rete. Il **Bitonic Sort** ordina n elementi in tempo ==Θ(log² n).==