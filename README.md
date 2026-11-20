# Prophet Genesis

JRPG in stile NES sviluppato in **C++**, prequel narrativo di **TerraTwin**.

## Struttura della Repository

```text
Prophet-Genesis/
├── Script/                 # Codice sorgente C++ e build system
│   ├── include/            # File header (.hpp / .h)
│   ├── src/                # File sorgente (.cpp)
│   ├── bin/                # Eseguibile compilato (ignorato da Git)
│   └── makefile            # Configurazione di compilazione (GNU Make)
├── Resources/              # Asset di gioco
│   ├── audio/              # Musiche chiptune ed effetti sonori
│   └── sprite/
│       ├── animation/      # Spritesheet di animazione
│       ├── icons/          # Icone (menu, oggetti, abilità)
│       └── texture/
│           ├── environment/ # Tileset e sfondi ambientali
│           ├── objects/    # Oggetti interattivi e prop
│           └── ui/         # Elementi grafici dell'interfaccia
└── Docs/                   # Documentazione e file sorgenti creativi
    ├── psd/                # File sorgenti grafici (.psd)
    ├── project_files/      # Game Design Document, schemi e file di progetto
    └── lore/               # Worldbuilding, trama e dialoghi
```

## Compilazione ed Esecuzione

Dalla cartella `Script/`:

```bash
make          # Compila in modalità Debug (default)
make release  # Compila in modalità Release (-O2)
make run      # Compila ed esegue il gioco
make clean    # Pulisce i file di build
```
