#!/usr/bin/env python3
# Gerado automaticamente pelo programa de análise de complexidade

import csv, math, matplotlib.pyplot as plt

def ler_csv(nome):
    ns, ts = [], []
    with open(nome) as f:
        reader = csv.DictReader(f)
        for row in reader:
            ns.append(int(row['n']))
            ts.append(float(list(row.values())[1]))
    return ns, ts

fig, axes = plt.subplots(1, 5, figsize=(30, 5))
if not isinstance(axes, list): axes = [axes]

# --- Insertion Sort ---
ns0, ts0 = ler_csv('insertion_sort.csv')
axes[0].plot(ns0, ts0, 'o-', label='Medido', linewidth=2)
ref = ts0[len(ts0)//2]
nr  = ns0[len(ns0)//2]
teoria = [ref * (n/nr)**2 for n in ns0]
axes[0].plot(ns0, teoria, '--', label='O(n^2) teórico')
axes[0].set_title('Insertion Sort')
axes[0].set_xlabel('n')
axes[0].set_ylabel('Tempo (µs)')
axes[0].legend()
axes[0].grid(True)

# --- Merge Sort ---
ns1, ts1 = ler_csv('merge_sort.csv')
axes[1].plot(ns1, ts1, 'o-', label='Medido', linewidth=2)
ref = ts1[len(ts1)//2]
nr  = ns1[len(ns1)//2]
teoria = [ref * (n*math.log2(n+1))/(nr*math.log2(nr+1)) for n in ns1]
axes[1].plot(ns1, teoria, '--', label='O(n log n) teórico')
axes[1].set_title('Merge Sort')
axes[1].set_xlabel('n')
axes[1].set_ylabel('Tempo (µs)')
axes[1].legend()
axes[1].grid(True)

# --- Quick Sort ---
ns2, ts2 = ler_csv('quick_sort.csv')
axes[2].plot(ns2, ts2, 'o-', label='Medido', linewidth=2)
ref = ts2[len(ts2)//2]
nr  = ns2[len(ns2)//2]
teoria = [ref * (n*math.log2(n+1))/(nr*math.log2(nr+1)) for n in ns2]
axes[2].plot(ns2, teoria, '--', label='O(n log n) teórico')
axes[2].set_title('Quick Sort')
axes[2].set_xlabel('n')
axes[2].set_ylabel('Tempo (µs)')
axes[2].legend()
axes[2].grid(True)

# --- Busca Sequencial ---
ns3, ts3 = ler_csv('busca_sequencial.csv')
axes[3].plot(ns3, ts3, 'o-', label='Medido', linewidth=2)
ref = ts3[len(ts3)//2]
nr  = ns3[len(ns3)//2]
teoria = [ref * (n/nr) for n in ns3]
axes[3].plot(ns3, teoria, '--', label='O(n) teórico')
axes[3].set_title('Busca Sequencial')
axes[3].set_xlabel('n')
axes[3].set_ylabel('Tempo (µs)')
axes[3].legend()
axes[3].grid(True)

# --- Busca Binária ---
ns4, ts4 = ler_csv('busca_binaria.csv')
axes[4].plot(ns4, ts4, 'o-', label='Medido', linewidth=2)
ref = ts4[len(ts4)//2]
nr  = ns4[len(ns4)//2]
teoria = [ref * (math.log2(n+1)/math.log2(nr+1)) for n in ns4]
axes[4].plot(ns4, teoria, '--', label='O(log n) teórico')
axes[4].set_title('Busca Binária')
axes[4].set_xlabel('n')
axes[4].set_ylabel('Tempo (µs)')
axes[4].legend()
axes[4].grid(True)

plt.tight_layout()
plt.savefig('graficos.png', dpi=150, bbox_inches='tight')
print('Grafico salvo em graficos.png')
plt.show()
