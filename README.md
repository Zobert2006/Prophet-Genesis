# Prophet Genesis

**Prophet Genesis** è un JRPG in stile **NES** (ispirato ai primi *Final Fantasy*) sviluppato da zero in **C++20**, prequel narrativo di **TerraTwin** (JRPG HD-2D sviluppato in Unity 6 / C#).

## Il Gioco & L'Universo Narrativo
Ambientato su un pianeta clone della Terra dominato da una teocrazia ultra-sviluppata — una società che investe il 95% delle proprie ricchezze per dimostrare l'esistenza della nostra Terra — *Prophet Genesis* racconta l'ascesa del **Profeta**: da orfano apolide a teocrate spietato capace di piegare la società che lo aveva adottato e instaurare un regime di terrore e controllo basato sul dogma delle sue visioni.

È un gioco **inglorioso**, in cui il giocatore veste direttamente i panni del Profeta stesso e compie scelte e azioni spietate pur di raggiungere il proprio obiettivo.

## Obiettivo Tecnico e Didattico
Oltre al lato creativo, *Prophet Genesis* nasce come progetto **didattico bare-metal** per approfondire il **C++ moderno**, la gestione della memoria, i formati binari e l'ottimizzazione a basso livello:
- Nessun game engine ad alto livello: caricamento asset (parser BMP 8-bit indicizzato da zero) e rendering su **software framebuffer** (`256×240`) scritti a mano in C++20.
- Dipendenze esterne ridotte al minimo (solo SDL2 come layer per finestra, input e audio).

## Struttura della Repository

```text
Prophet-Genesis/
├── makefile                             # Configurazione di build cross-platform (GNU Make)
├── README.md                            # Documentazione principale
├── .gitignore
├── Script/                              # Codice sorgente C++ e artefatti di build
│   ├── include/                         # File header (.hpp)
│   │   └── bmpLoader.hpp
│   ├── src/                             # File sorgente (.cpp)
│   │   ├── bmpLoader.cpp
│   │   └── main.cpp
│   ├── build/                           # File oggetto (.o/.d, ignorati da Git)
│   └── bin/                             # Eseguibile compilato (ignorato da Git)
├── Resources/                           # Asset di gioco
│   ├── audio/                           # Musiche chiptune ed effetti sonori
│   └── sprite/
│       ├── animation/                   # Spritesheet di animazione
│       │   └── prophet_test.bmp         # Primo sprite test 16×16 (BMP 8-bit NES)
│       ├── icons/                       # Icone (menu, oggetti, abilità)
│       └── texture/
│           ├── environment/             # Tileset e sfondi ambientali
│           ├── objects/                 # Oggetti interattivi e prop
│           └── ui/                      # Elementi grafici dell'interfaccia
└── Docs/                                # Documentazione e file sorgenti creativi
    ├── psd/                             # File sorgenti grafici (.psd)
    ├── project_files/                   # File di progetto e appunti (HANDOFF.md)
    └── lore/                            # Worldbuilding, trama e dialoghi
```

## Compilazione ed Esecuzione

Dalla **root del progetto** (`Prophet-Genesis/`):

### Windows (MSYS2 / MinGW)
```bash
mingw32-make          # Compila in modalità Debug (-g -O0, default)
mingw32-make release  # Compila in modalità Release (-O2 -DNDEBUG)
mingw32-make run      # Compila ed esegue il gioco
mingw32-make clean    # Rimuove i file di build e l'eseguibile
```

### Linux / macOS / MSYS2 Shell
```bash
make                  # Compila in modalità Debug (default)
make release          # Compila in modalità Release (-O2)
make run              # Compila ed esegue il gioco
make clean            # Pulisce i file di build
```
