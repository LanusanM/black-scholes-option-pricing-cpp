# Pricing d'options européennes en C++

Ce programme calcule le prix d'options européennes (Call et Put) avec trois méthodes, puis les compare :

- **Formule exacte de Black-Scholes** : le prix de référence.
- **Monte Carlo** : simule des trajectoires aléatoires du prix de l'actif.
- **EDP par différences finies** : résout numériquement l'équation de Black-Scholes.

Il mesure aussi l'erreur de Monte Carlo et de l'EDP par rapport à la formule exacte. Les résultats sont écrits dans des fichiers `.dat` du dossier `Data/`.

## Compiler et lancer

```bash
cmake CMakeLists.txt
make
./build/tp4_fd_2d_Release Data/data.toml
```

Les paramètres (prix initial, strike, taux, volatilité, maturité…) se modifient dans `Data/data.toml`, sans recompiler.

## Afficher les courbes (facultatif)

```bash
gnuplot Data/pricing_global.plt
```

Les autres scripts `.plt` du dossier `Data/` tracent les courbes de convergence.