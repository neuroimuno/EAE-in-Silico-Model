import pandas as pd
import numpy as np
import warnings
import matplotlib.pyplot as plt
from SALib.analyze import sobol as analyze_sobol

problem = {
    'num_vars': 13,
    'names': [
        'microglia', 'oligod', 'delta', 'lambda', 'ni', 'p',
        'gamma', 'beta', 'alpha', 'mi', 'kappa', 'citoP', 'citoA'
    ],
    'bounds': [[0.5, 1.5] for _ in range(13)]
}

variaveis = [
    ('Micróglia_Homeostatica', 'Micróglia Homeostática'),
    ('Micróglia_Ativa', 'Micróglia Ativa'),
    ('Oligodendrócitos', 'Oligodendrócitos'),
    ('Citocina_Pro', 'Citocina Pro-inflamatória'),
    ('Citocina_Anti', 'Citocina Anti-inflamatória'),
    ('Micróglia_Total', 'Micróglia Total')
]

print("Mapeando eixo do tempo...")
col_tempo = pd.read_csv('serie_temporal_completa.csv', usecols=['tempo_t'], dtype=np.float32)['tempo_t']
tempos = col_tempo.drop_duplicates().to_numpy()
n_passos = len(tempos)
total_sims = len(col_tempo) // n_passos
del col_tempo

print(f"Simulações: {total_sims} | Passos de tempo: {n_passos}")

S1_tempo = np.zeros((n_passos, 6, 13))
ST_tempo = np.zeros((n_passos, 6, 13))

with warnings.catch_warnings():
    warnings.simplefilter("ignore", category=RuntimeWarning)
    for idx_var, (col_csv, nome_display) in enumerate(variaveis):
        print(f"Processando {nome_display}...")
        serie = pd.read_csv('serie_temporal_completa.csv', usecols=[col_csv], dtype=np.float32)[col_csv]
        matriz_var = serie.to_numpy().reshape((total_sims, n_passos))
        del serie
        
        for idx_t in range(n_passos):
            y_fatia = matriz_var[:, idx_t].astype(np.float64)
            Si = analyze_sobol.analyze(problem, y_fatia, print_to_console=False)
            S1_tempo[idx_t, idx_var, :] = Si['S1']
            ST_tempo[idx_t, idx_var, :] = Si['ST']
        
        del matriz_var

        pd.DataFrame(ST_tempo[:, idx_var, :], index=tempos, columns=problem['names']).to_csv(f'sobol_ST_tempo_{col_csv}.csv')
        pd.DataFrame(S1_tempo[:, idx_var, :], index=tempos, columns=problem['names']).to_csv(f'sobol_S1_tempo_{col_csv}.csv')

plt.rcParams['font.size'] = 11
estilos = ['-', '--', '-.', ':']
cores = plt.cm.tab20(np.linspace(0, 1, 13))

for idx_var, (col_csv, nome_display) in enumerate(variaveis):
    fig, ax = plt.subplots(figsize=(10, 5.5))
    fig.canvas.manager.set_window_title(f'Sobol S1 - {nome_display}')
    
    for idx_p, nome_param in enumerate(problem['names']):
        ax.plot(
            tempos,
            S1_tempo[:, idx_var, idx_p],
            label=nome_param,
            color=cores[idx_p],
            linestyle=estilos[idx_p % len(estilos)],
            linewidth=1.8
        )
        
    ax.set_title(f'Índices de Sobol de Primeira Ordem ($S_{{1_i}}$) - {nome_display}', fontsize=13)
    ax.set_xlabel('Tempo (t)', fontsize=11)
    ax.set_ylabel('Índice de Sobol ($S_{1_i}$)', fontsize=11)
    
    y_min = min(0.0, np.nanmin(S1_tempo[:, idx_var, :]) * 1.05)
    y_max = max(0.7, np.nanmax(S1_tempo[:, idx_var, :]) * 1.05)
    ax.set_ylim(y_min, y_max)
    
    ax.set_xlim(tempos[0], tempos[-1])
    ax.grid(True, linestyle=':', alpha=0.6)
    ax.legend(ncol=2, fontsize=9.5, loc='upper right', frameon=True)
    
    fig.tight_layout()
    fig.savefig(f'sobol_S1_temporal_{col_csv}.png', dpi=300)

plt.show()