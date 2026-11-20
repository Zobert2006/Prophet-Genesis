# Prophet Genesis — Context & Handoff Reminder

> Usa questo file per riprendere immediatamente il lavoro in una nuova conversazione.

## 1. Cos'è il progetto
- **Titolo**: **Prophet Genesis** (prequel narrativo di *TerraTwin*, JRPG HD-2D sviluppato in Unity 6 / C# dallo stesso autore).
- **Trama / Tono**: Racconta l'ascesa del **Profeta** (da orfano apolide a leader di una teocrazia distopica su un pianeta clone della Terra). È un gioco *inglorioso* in cui il giocatore interpreta il Profeta stesso.
- **Stile**: JRPG in stile **NES** (stile primi *Final Fantasy*).
- **Obiettivo primario**: **Didattico** — imparare a fondo il **C++ moderno**, gestione della memoria, layout dei dati, risorse binarie e ottimizzazione.

---

## 2. Stato attuale della Repository
- **Struttura cartelle**: `Script/` (`include/`, `src/`, `bin/`, `makefile`), `Resources/` (`audio/`, `sprite/animation/`, `sprite/icons/`, `sprite/texture/{environment,objects,ui}/`), `Docs/` (`psd/`, `project_files/`, `lore/`).
- **Build system**: [`Script/makefile`](../../Script/makefile) configurato per `g++` con `-std=c++20`, warning rigorosi (`-Wall -Wextra -Wpedantic -Wshadow -Wconversion`), target `debug`, `release`, `run`, `clean`.
- **Primo asset creato**: [`Resources/sprite/animation/prophet_test.bmp`](../../Resources/sprite/animation/prophet_test.bmp)
  - Dimensioni: `16×16` pixel (composto da 4 tile NES `8×8`).
  - Formato: **BMP 8-bit indicizzato non compresso** (`BI_RGB`), 326 byte totali.
  - Palette (4 indici):
    - `0`: `#FF00FF` (chroma key trasparente)
    - `1`: `#0F0F0F` (`$0F` Nero NES)
    - `2`: `#A81000` (`$16` Cremisi NES)
    - `3`: `#FCE0A8` (`$37` Oro pallido NES)

---

## 3. Decisioni Tecniche Concordate
- **Approccio Bare-Metal (niente engine pronti)**:
  - Niente Raylib, niente engine 2D ad alto livello.
  - Si usa un **Software Framebuffer** in RAM: `uint32_t screenBuffer[256 * 240]`.
  - Tutto il rendering (sprite, tilemap, palette swap, trasparenza, flip H/V, clipping ai bordi) viene scritto **a mano in C++**.
- **Libreria OS minima**: **SDL2** usata solo come "cavo HDMI virtuale" + input tastiera + audio (1 sola `SDL_UpdateTexture` + `SDL_RenderCopy` + `SDL_RenderPresent` per frame).
- **Scaling della finestra**: risoluzione logica fissa NES `256×240`, scalata con **Integer Scaling / Nearest Neighbor** (es. 3× = `768×720` o 4× = `1024×960`) per avere pixel nitidi e una finestra comoda su monitor moderni.

---

## 4. Prossimi Step (da dove ripartire)
1. **Parser BMP binario da zero in C++** (`BmpLoader.hpp` / `BmpLoader.cpp`, zero librerie esterne):
   - Leggere `BITMAPFILEHEADER` (14 byte) e `BITMAPINFOHEADER` (40 byte).
   - Estrarre la tabella palette e la matrice di indici gestendo l'ordine **bottom-up** e il **padding a 4 byte** delle righe.
   - Testare il caricamento su `Resources/sprite/animation/prophet_test.bmp` stampando gli indici/ASCII in console.
2. **Framebuffer Software & Rasterizer** (`ScreenBuffer`):
   - `clear(color)` e `drawSprite(x, y, sprite, palette, flipH, flipV)` con clipping manuale.
3. **Display Runner con SDL2**:
   - Aprire la finestra scalata (3×/4×, scaling `nearest`), collegare `screenBuffer` e avviare il game loop a 60 FPS mostrando il Profeta a schermo.
4. **Espansione sprite**:
   - Creare lo spritesheet di camminata del Profeta (giù/su/sinistra/destra) sfruttando il flip orizzontale stile NES.
