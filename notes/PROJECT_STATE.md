# Rule of Rose — estado del proyecto

## Objetivo

Decompilación **completa** del juego a C++ legible, compartible y trabajada en
conjunto con un desarrollador profesional (proyecto personal). Sobre esa base,
un port nativo a PS Vita lo más fiel posible, dentro de los límites de la consola.

Política: el repo solo contiene código propio, herramientas y datos derivados
(nombres y direcciones). Nunca el ELF, los assets ni la ISO; cada colaborador
extrae sus archivos de su propio disco.

## Fuente

- ISO original: un dump propio (3.4 GB), fuera del repo (`ROR_ISO` o `--iso` para las herramientas que lo leen). Los demás discos de referencia (Ape Escape 3, Chulip, Chain Dive, demos...) están junto a él, uno por subcarpeta; `disc/` guarda solo los ejecutables extraídos que usan las herramientas.
- Versión: **SLUS-21448**, NTSC-U, v1.00 (Atlus, 2006).
- Otras versiones que existen: la japonesa original (Sony, 2006) y la europea
  (505 Games, 2006). No están comparadas; podrían diferir en código o
  conservar más información de depuración. Solo vale la pena revisarlas desde
  un disco propio.

## Ejecutable `SLUS_214.48`

| Dato | Valor |
|---|---|
| Entry point | `0x100008` |
| `.text` | `0x100000`–`0x280e88` (~1.5 MB); Ghidra detecta 7,230 funciones |
| `.vutext` | `0x291230`, 0x4180 bytes: microcódigo VU + 44 overlays `.DVP.overlay` |
| `.data` / `.rodata` | `0x295f00` / `0x2e5300` |
| `.bss` | `0x308100`, ~5.3 MB |
| Compilador | **ee-gcc 2.96 (SCE), `-Os -G0 -fno-exceptions -fno-strict-aliasing`**; `-fno-strict-aliasing` porque el juego relee valores tras escrituras de otro tipo (descubierto en `bed/bedsubmode`); `-G0` porque ninguna instrucción del programa usa `$gp` como base; confirmado byte a byte en 3 funciones (`matching/compiler_id/`). `-fno-exceptions` porque `.eh_frame` solo cubre libgcc: sin esa opción cada objeto C++ emitiría 0x70+ bytes de `.eh_frame` que el original no tiene |
| SDK | Sony libs 3.0 (`libgraph`, `libdma`, `libvu0`, `libipu`, `libmpeg`, `libpad2`, `libmc`, `libcdvd`, `libvib`, `libscf`) |

Sin `.symtab` ni información de depuración (no hay DWARF ni STABS), pero sí:

- 1,449 funciones con nombre original (`.gnu.linkonce.t.*`, métodos inline); con los demás nombres exactos del ELF, 1,733 de procedencia `linkonce` (2026-11-23). Además 648 del SDK por firma y 287 de otro juego, PoPoLoCrois (ver «Estado (2026-11-23, tarde)»).
- 284 vtables (`.gnu.linkonce.d._vt$*`), formato GCC2 sin thunks: entradas de 8 bytes `{short delta; short index; void *pfn}`, la 0 apunta a `__tf`.
- 289 clases; jerarquía reconstruida desde las funciones `__tf` → `notes/class_hierarchy.txt`.
- 111 nombres más inferidos por overrides de vtable (con su nombre mangled derivado), y 651 métodos virtuales ligados solo a su clase. Una función compartida por 5 clases abstractas en 6 posiciones distintas es `__pure_virtual` (`0x272a30`); se excluye de la propagación (antes contaminaba 320 nombres).
- 142 cadenas de ruta de fuente (asserts), 133 referenciadas desde código → 529 funciones ligadas a su archivo; orden de archivos en `notes/object_layout.txt`.

## Módulos del motor

Orden en `.text` (según `notes/object_layout.txt`): `bed/` → `utl/` → `dog/` → `mag/` → … → `debug/`, con los métodos inline de los headers al final (`0x281000+`).

- `bed/`: base (memoria, pad, modos).
- `utl/`: utilidades (archivos, TIM2, búsqueda).
- `dog/`: render y animación (`DogModel`, `DogActor`, `DogCamera`, `DogLight*`, `DogMotionBlend`).
- `mag/`: lógica de juego, escenas y menús (`MagLife*`, `MagScene*`); el módulo más grande.
- `emy/`: enemigos (`EmyMain`, `EmyManager`, `*Out*` por tipo).
- `game/`: `GamMan` (gestor principal), sonido, estado, triggers.
- `task/`: todas las tareas heredan de `CmnITask`.
- `mnu/`, `snd/`, `spr/`, `mcd/`, `msg/`, `sequence/`, `system/`, `debug/`.

Audio por el driver IOP `RXSNDDRV.IRX` con su librería cliente en el EE (`mw/sound`); no es exclusivo del juego: Arc the Lad: Twilight of the Spirits (SCUS-97231) y Wild Arms 5 (SLUS-21615), también de Sony, lo cargan (registros de PCSX2; investigación externa del 2026-11-16, ver `notes/BUILDS.md`). Es la **RX Library de SCE Japón** (`RX_SCE_LIBRARY_VERSION:4`; créditos «RX Lib. Team» en juegos de Sony desde 2001): PoPoLoCrois (SCPS-15063) la enlaza con símbolos y nombra 313 de las 583 funciones de `mw/sound` (2026-11-23). Esa noche: dividida en sus 25 archivos originales (`rx/rxsnd`, `rx/sndse`, `rx/rxfile`, `rx/filecdrom`...; R24 + la versión de depuración de 2002 escondida en `ARC.000` del disco de Arc the Lad, hallada con `tools/disc_scan.py --deep`).

## Assets

| Ruta | Contenido |
|---|---|
| `MOVIE/*.PSS` | 41 videos MPEG-2 (convertibles a H.264 para la Vita) |
| `DATA/BG/MAPUNIT.BIN` | 600 MB, escenarios: un `RTPK` con 263 salas (`docs/formats/mapunit.md`) |
| `DATA/CH/CHARA.RPK` | 523 MB, personajes; contenedor RPK desconocido |
| `DATA/EVT/*.RPK`, `DATA/MNURPK/*.RPK` | eventos, menús |
| `DATA/SEQ/W###/A###/` | 1,134 `.ARA` (script y sonidos de cada área, `docs/formats/ara.md`); además `DATA/SEQ/G000.GRB` y 15 `W000.WRD` |
| `DATA/SND/` | `XV` (bancos `.SE`), `XWS` (844 `.STR` de audio en streaming, `docs/formats/str.md`) |
| `DATA/WRD/` | 15 `.WRD` (texto) |

## Hoja de ruta

1. ✅ Recuperación de símbolos y proyecto Ghidra reproducible, con tipos de parámetros (1,267 firmas).
2. ✅ Compilador identificado: **ee-gcc 2.96 (SCE) con `-Os`**. 3 funciones coinciden byte a byte (87/87 instrucciones); falta confirmar en más módulos y averiguar `-G`. Entorno reproducible en `docker/` (imagen `ror-build`).
3. ✅ splat + build: `tools/dock python3 tools/configure.py && tools/dock ninja` reconstruye la imagen de carga idéntica byte a byte (SHA-1 `fa157dc8763b2f376f6bb73a70b6a4c250181997`), todo en asm por ahora. Claves: `subalign: 4` (las secciones linkonce originales van alineadas a 4) y `ld_align_section_vram_end: False`.
3b. ✅ División en 144 archivos (`config/splits.tsv`, `tools/split_files.py`), compilación sigue idéntica. Evidencias: (1) rutas de assert → 72 archivos conocidos (se corrigió la extracción de rutas: una ruta precedida por el último byte de un float, `0x3F`, se perdía, p. ej. `dog/dogmodel.cpp`); (2) orden de `.rodata`, midiendo contra la cadena más larga de referencias en orden (las pocas cruzadas son `extern const`); (3) **textos duplicados**: GCC comparte literales idénticos solo dentro de un archivo, así que dos copias = dos archivos → 339 restricciones de corte, ninguna contradice el orden de enlace; (4) `.ctors`/`.dtors` → 4 finales exactos; (5) no partir variables locales (candidatas a `static`); (6) cambio de familia de clase (`Hfm*`→`Bds*`) solo si lo anterior lo permite. Resultado: 50 archivos escondidos `unk/<clase principal>` (p. ej. un archivo por tipo de enemigo), 2 cortes con conflicto menor (`dog/dogcamera`, `game/gamstat`). Validación: la ruta `.cpp` de cada archivo conocido cae en su propio bloque de `.rodata`.
4. 🔄 Decompilación iniciada (flujo en `docs/DECOMPILING.md`). ✅ `bed/bedsubmode` (clase `BedSubMode`: pila de 4 estados de 16 bytes, `push`/`pop`/`clear`) y ✅ `utl/utlmisc` (`utlIsTcc`: ¿contiene el nombre "_tcc"?), ambos byte a byte y enlazados en la compilación completa. Hallazgos: hace falta `-fno-strict-aliasing`; el ensamblador de ee-gcc 2.96 deja la tabla de símbolos con un `sh_info` que el ld moderno rechaza (se arregla con `strip -N dummy-symbol-name`, como Sly 1); sin `subalign` cada objeto de ensamblador recibe la alineación del original (código 4; cada bloque de datos, la mayor potencia de 2 que divide su dirección, hasta 8). ✅ **Archivos parciales (`INCLUDE_ASM`)**: `tools/dock python3 tools/configure.py --new <archivo>` crea el `.cpp` con un `INCLUDE_ASM` por función (splat deja cada función en `asm/nonmatchings/` junto con su `.rodata`), y ese esqueleto ya compila idéntico; luego se sustituyen una a una. Mientras quede asm, `.text` y `.rodata` salen del objeto C++ y `.data`/`.bss` siguen en asm (el C++ los usa como `extern D_xxxxxxxx`); la cadena `__FILE__` compartida sigue como `INCLUDE_RODATA` vía `ASSERT_FILE`. El asm lo ensambla el propio ensamblador de ee-gcc 2.96 (GNU as 2.10-ee), y acepta nombres con `$` (destructores). ✅ `bed/bedpad` (clase `BedPad`, un puerto de mando, 13 funciones byte a byte: abrir/cerrar el socket de `scePad2`, vibración, y la lectura de cada frame: botones pulsados / recién pulsados / autorrepetición con retardo e intervalo, los 4 ejes de los sticks con zona muerta (0x60–0xA0), una dirección `x`/`y` de -1 a 1 que sale de la cruceta o del stick izquierdo, una cruceta "virtual" con autorrepetición y un contador de cambios rápidos de dirección; es la referencia para el control en el port. Su `.bss` sigue en asm porque sus últimos 4 bytes, `0x308480`, no los usa ningún código y no hay pruebas de a qué archivo pertenecen). ✅ `bed/bedpfh` (clase `BedPfh`, lector de los paquetes `.RPK`: `clear`, `setTop`, `getName`, `getIndex`, byte a byte) con su cabecera `bed/bedpfh.h`, cuyas funciones inline tienen que estar en líneas concretas (70-73 y 91) porque sus asserts llevan el `__LINE__` del `.h`; ese `.h` lo incluyen unos 18 archivos. `0x105BA4` es `operator delete` (`__builtin_delete`, lo llaman los destructores). Siguiente: archivos más grandes de `bed/`/`utl/`.
   - **Límites movidos con pruebas** (`config/splits_manual.tsv`, cada uno con su justificación): `0x101718` pone a cero un objeto de 0x1C bytes con los mismos campos que usa `bed/bedmemory` y solo se llama desde una inicialización estática sobre el montón global: es el constructor del montón, final de `bed/bedmemory`. `0x100320` pone a cero `m_stack` y `m_depth` con la disposición exacta de `BedSubMode` y lo llama el constructor de `mag/magscene2` justo tras construir ese miembro: es `BedSubMode::clear`, así que `bed/bedmemory` empieza en `0x100354`. `0x101CCC`–`0x102488` leen el mando con el socket de `BedPad` y sus campos: son de `bed/bedpad`, así que `utl/utlgame` empieza en `0x102490`. Lección: los límites `likely` pueden estar desplazados varias funciones; hay que revisar los extremos de cada archivo antes de darlo por terminado.
   - `tools/split_files.py` ya no depende del avance: lee también el desensamblado completo de los archivos decompilados (`make_full_disasm_for_code`) y usa como candidatos de corte las direcciones referenciadas, porque el `.rodata` compilado no deja símbolos en el mapa. Sin filas manuales nuevas, `config/splits.tsv` sale idéntico. Las filas de `config/splits_manual.tsv` valen ya en todo el código del juego, y una fila con el nombre de un archivo existente mueve su inicio.
   - 🔄 **`bed/bedmemory`** (clase `BedMemory`, los montones de memoria del juego: un búfer rellenado con "$RUNTIME" y partido en bloques, cada uno tras una cabecera `BEDMEMHEADER` (nombre original, sacado de un assert) que guarda archivo y línea de quien lo pidió; búsqueda del primer hueco desde abajo o desde arriba, alineación 32/64/128, `alloc`, `realloc`, `free`, `shrink`, `check`, `getInfo`): **14 de 17 funciones byte a byte** y el `.rodata` entero, incluidos textos que ningún código usa (un `ASSERT` con `=` en vez de `==` y código de depuración muerto con ○/■). `init`, `shrink` y `cutHead` siguen en asm con su C++ bajo `NON_MATCHING`: solo difieren en reparto de registros y planificación. El juego tiene tres fallos que se reproducen tal cual (`cutHead` resta los dos punteros, `shrink` y `realloc` no actualizan un enlace de la lista).
   - ✅ **`utl/utlfile`**: solo 2 funciones, byte a byte: copiar un texto a un búfer de tamaño fijo (recortándolo si no cabe) y unir dos textos igual (`"movie/"` + nombre, nombre + `"_c.bin"`). Su inicio real es `0x105E50`: sus asserts están en las líneas 15-16 del `.cpp`, así que es la primera función del archivo.
   - ✅ **`unk/001056E8`**: las 25 funciones que `split_files.py` había metido al principio de `utl/utlfile`. Ningún assert ni texto dice a qué archivo pertenecen (pueden ser el final de `utl/utlmisc` o varios archivos), así que llevan nombre provisional. Todo byte a byte, incluido su `.data`: conversión a punto fijo con la VU0 (`vftoi15`); un lector de textos de parámetros, una línea "nombre valor" cada vez (enteros, hexadecimal con `$`, decimales y "cadenas"; lo usa el menú de opciones); un contador de frames; los `operator new`/`delete` globales (todo `new` del juego sale del montón global, un `BedMemory`); y las funciones de ese montón: al arrancar lo hace tan grande como deja `malloc`, reservando sitio para la pila, y la librería de sonido recibe sus `alloc`/`realloc`/`free`.
   - ✅ **`utl/utlfind`** (10 funciones, byte a byte): ayudas del modo "buscar" del perro Brown (`MagLifeBwnCtrl`): hasta 4 objetos que buscar y cuál de ellos huele mejor desde su posición (alcance de olor entre distancia, la altura cuenta 10 veces; prefiere los de su misma zona). Sus 2 primeras funciones eran utilidades de texto y pasaron al final de `utl/utlfile` (que queda con 4). Aparecen nombres originales del juego: la clase `ObjStat` (objetos) y `GamMan` (gestor del juego, con sus listas de personajes), por sus métodos inline.
   - ✅ **`unk/00106658`** (25 funciones, byte a byte, con su tabla de datos): lo que `split_files.py` había puesto al principio de `dog/dogmotionblend`, que en realidad empieza en `0x10737C`. Son utilidades sin nombre de archivo: matemáticas de vectores sobre la VU0 (rotar, distancias, producto escalar y vectorial, interpolar, ángulos de giro e inclinación), tres ayudas para los nodos de modelos i3d y una tabla que traduce IDs de sonido entre tres rangos (`0x0A00xxxx`, `0x0A01xxxx`, `0x0A02xxxx`) según lo que devuelve `GamMan`.
   - ✅ **`dog/dogmotionblend`** (11 funciones, byte a byte): la clase `DogMotionBlend` (nombre original), que reproduce las animaciones de cada `DogActor`: una principal y hasta 4 superpuestas sobre algunos huesos (máscara de 128 bits), con velocidad, avance por tick (en bucle o parando en los extremos), fundidos de entrada y el cálculo de la pose final mezclando las poses de i3m. Sus asserts van de la línea 83 a la 587; los huecos se rellenan con líneas en blanco. Nueva herramienta: `tools/pad_asserts.py`, que coloca cada assert en su línea original.
   - 🔄 **`dog/dogactor`** (clase `DogActor`, nombre original: la base animada de los personajes, con su modelo, sus animaciones (paquetes `.RPK` en memoria o leídos del disco), la mezcla de poses, los nodos del esqueleto, una lista de comandos de movimiento y los giros): **99 de 100 funciones byte a byte** y su `.rodata` entero. `func_0010DF54` (la pose de cada frame) sigue en asm con su C++ bajo `NON_MATCHING`: solo cambia el orden de un incremento en su primer bucle. ✅ **`unk/0010F3A4`** (7 funciones, byte a byte): los métodos del ojo de `DogActor` (busca el material "eye" y lo hace parpadear); su `.rodata` va detrás del de `dog/dogactor`, así que son otro archivo, de nombre desconocido. Para esto: `config/splits_manual.tsv` puede fijar también dónde empieza el `.rodata` de un archivo; el build define las etiquetas que el asm usa dentro del `.rodata` compilado (`build/cpp_syms.ld`); y los 289 objetos de tipo `__ti<Clase>` tienen nombre (`symbols/symbol_addrs.txt`), porque cada archivo con clases virtuales los declara. Hallazgo: g++ 2.96 sabe que una función ya compilada en el mismo archivo no lanza excepciones, y eso cambia el código de quien la llama; mientras siga en asm se declara con `ASM_NOTHROW`.
   - ✅ **`dog/dogcamera`** (9 funciones, byte a byte): `DogCamera` (nombre original, hereda de `DogEntityEx`): guarda y recupera su estado (`save`/`restore`; `m_saved` sale de los asserts), se mueve a una posición y rotación en N frames (`moveTo`/`update`), calcula su matriz de vista, su ángulo de giro y conversiones del campo de visión (una tabla de 0 a 180 grados en pasos de 15, usando `modff`). Los nombres de los métodos son nuestros. Las 7 últimas funciones estaban asignadas a `dog/dogentity`: usan campos de la cámara y solo se llaman sobre la cámara de la escena, y su tabla va detrás de los textos de `dog/dogcamera` en `.rodata`. Los nombres RTTI `11DogEntityEx` y `9DogEntity` pasan del `.rodata` de `dog/doglightpool` al de `dog/dogentity`.
   - ✅ **`dog/dogentity`** (13 funciones, byte a byte, con su `.rodata` y los nombres RTTI): la base de todo lo que se coloca en el mundo (`DogEntity`, nombre original): posición, rotación, escala y desplazamientos, la matriz que sale de ellos (escala, giros Z-X-Y, posición) solo si algo cambió, ángulos siempre entre -π y π, mirar hacia un punto, los ejes de la matriz; y `DogEntityEx`, que añade un padre (la matriz final es la local por la del padre). Los nombres de los métodos son nuestros.
   - ✅ **`dog/doglightpool`** (31 funciones, byte a byte, con su `.rodata`): las luces de la escena. `DogLightPool` (nombre original) guarda todas las luces de cada tipo (ambiente, direccional, puntual, foco; los tipos "hemi" y "dist" existen pero no se usan aquí) y hasta 8 conjuntos (qué luces usa cada uno); permite crear y liberar luces, leer y escribir su posición, dirección, color y ángulos de foco (en grados), pasar un conjunto a i3d escalando el color o en gris, y buscar la luz puntual más cercana a un punto. `DogLightSet` (nombre nuestro) es la copia de un conjunto en el formato de i3d; el juego lee sus contadores fuera del array (un fallo del original, que se reproduce tal cual). Herramientas: `tools/pad_asserts.py` ahora también quita líneas en blanco y deja el relleno encima de cada función; `tools/match.py` ya no da por bueno un `.rodata` más corto que el del juego cuando la diferencia no es relleno de alineación.
   - ✅ **`dog/doglight`** (9 funciones, byte a byte, con su `.rodata`): `DogLight` (nombre según el archivo), las luces de un objeto: reserva espacio para N luces de cada tipo (ambiente como máximo 1, el resto hasta 16, incluidos los tipos "hemi" y "dist"), lee y escribe sus parámetros (como `DogLightPool`, más el segundo color de "hemi" y la activación por tipo), se copia a otro `DogLight` y arma la lista de luces de i3d solo cuando algo cambió. Su última función (0x113F28) estaba asignada a `dog/dogmodel`, que ahora empieza en 0x114034. Reproduce otro fallo del original: el parámetro de las luces "dist" comprueba `m_hemi`. Antes se hizo un intento corto con lo aprendido sobre `func_0010DF54` (`dog/dogactor`) y las 3 funciones pendientes de `bed/bedmemory`, sin éxito; siguen en asm con su C++ bajo `NON_MATCHING`.
   - 🔄 **`dog/dogmodel`** (clase `DogModel`, nombre original: el modelo i3d de un objeto, con sus matrices de nodos y su colisión; es la base de `DogActor`): **25 de 26 funciones byte a byte** y su `.rodata` entero. Incluye las consultas de colisión (segmento, esfera, altura del suelo, paredes; dos funciones de retorno guardan el impacto más cercano pasando los ejes de i3d a los del juego), la carga desde un `.RPK` o desde datos en memoria, la copia de otro modelo, la liberación según cómo se cargó, las matrices de nodos (los nodos "ba_"/"by_" miran a la cámara), el dibujo, un temporizador y los valores de usuario de i3d. `vfunc11` (la matriz de billboard) sigue en asm con su C++ bajo `NON_MATCHING`: el original calcula dos direcciones antes de un assert y no se encontró por qué. El `.rodata` del archivo acaba en 0x2E8DC0 (no en 0x2E8DA0): después de `"8DogModel"` van los textos de las copias de sus métodos en línea, y faltaba uno en la cabecera. Lecciones nuevas en `docs/DECOMPILING.md`: el planificador adelanta la escritura que agota un registro, las asignaciones en cadena dejan los flotantes en registro, y otras.
   - 🔄 **`dog/dogtexinfo`** (clase `DogTexInfo`, nombre según el archivo: las texturas de un modelo, imágenes TM2 cargadas de un pack `.RPK` y compartidas por nombre con un contador de usos; para cada una guarda la imagen y la paleta de i3d, los datos TM2 (copiados o no), el nombre y las referencias; puede teñir cada TM2 con un color, por defecto 255, 220, 152): **14 de 18 funciones byte a byte** y su `.rodata` entero. `findFree`, `releasePack`, `loadTM2` y `loadPack` siguen en asm con su C++ bajo `NON_MATCHING`: el código es el mismo, pero el optimizador de bucles (y una predicción de salto) del original decide distinto y no se encontró qué forma del código lo provoca. Su última función (0x11764C, vacía) estaba asignada a `mag/magsystem`, que ahora empieza en 0x117654.
   - 🔄 **`mag/magsystem`** (clase `MagSystem`, nombre según el archivo: el objeto principal del juego; prepara la pantalla (doble búfer de 512×448 o 512×384), los dos mandos, el DMA y el contexto de dibujo de i3d, comprueba que la librería i3d enlazada sea la misma versión que la del juego, cuenta los vsync con un semáforo, ejecuta cada cuadro (mandos, escena, dibujo, espera del vsync, intercambio de búferes), guarda capturas en `.bmp` y hace de puente entre el juego y su escena `MagScene` y sus 128 actores): **53 de 55 funciones byte a byte** y su `.rodata`. `setPlayer` y `endFrame` siguen en asm con su C++ bajo `NON_MATCHING` (difieren en los huecos de retardo del `switch` de `setPlayer` y en dónde se guarda `$ra` en `endFrame`). Su última función (0x11948C) y las rutas de los 13 capítulos (`data/ch/NN/CHAPNN.RPK`) estaban asignadas a `mag/maglifeman`, que ahora empieza en 0x1194B4. Se añadieron cabeceras propias del SDK (`libgraph`, `libdma`, `eekernel`, `sifdev`) con lo que usa el juego, y se nombraron las llamadas al sistema de semáforos por su número.
   - ✅ **`mag/maglifeman`** (clase `MagLifeManager`, nombre original: el fondo de las "life" de una escena, con `MagScene` en +0x2330. Es un array fijo de 64 entradas de 0x10 bytes — la vida (0x0), una prioridad (0x4, `0x8000 | tipo`) y los enlaces `prev`/`next` (0x8/0xC) — más la cabeza de la lista en +0x400: `add` (primera entrada libre, enlazada ordenada por prioridad, devuelve su número o -1), `remove`/`removeAt`/`indexOf`, `unlink`/`clearPod` (desenlazar y olvidar), `init`/`term` (vaciar el fondo / borrar todas las vidas), `live(mask)` (actualiza las que llevan el bit en +0x10 de la vida) y `render(stage, tipo)` (dibuja las visibles del tipo)): **las 12 funciones byte a byte** y su `.rodata`. El nombre de la clase es original (el mangle de `MagLife0::attached` recibe un `MagLifeManager`); `MagLifePod`, `m_life_buf` y `MAX_LIFE` salen de los asserts, y el resto de nombres son nuestros. Su `.h` declara `MagLife0`/`MagLife` solo para las llamadas virtuales (vptr en +0x14, huecos 2 `live`, 6 `render`, 8 `getHide`). Lección nueva: un tramo de stores al final de una función hoja sale **rotado** (el último primero y el penúltimo en el hueco de `jr $ra`), así que el orden de las sentencias se encuentra probando (`clearPod`).
   - `include/sdk/ctype.h`: las macros de newlib (`isdigit`, `isxdigit`) sobre su tabla `_ctype_`; `_end` y `_stack_size` (símbolos del enlazador) ya tienen nombre.
   - **libc y libm del SDK = newlib** (2026-12-23): una copia del CVS de entre el 4 y el 17 de abril de 2001, con `ee-gcc2.96 -O2 -g -G0 -fno-builtin`. 72 archivos compilan byte a byte desde las fuentes originales (`src/third_party/newlib/`, licencias permisivas); faltan `strtod`, `vfprintf`, `sprintf`, `malloc`, `mallocr`, `mlock` y `strrchr`. Las `mem*`/`str*` con instrucciones multimedia son ensamblador a mano.
   - `match.py` ya comprueba las relocaciones: rellena cada dirección como lo haría el enlazador (los nombres importados salen del mapa de la última compilación, `build/SLUS_214.48.map`) y la compara con la del juego. Antes las enmascaraba y daba por buenos dos símbolos intercambiados (pasó en `heapInit`: solo lo detectaba la compilación completa); ahora eso, o una llamada a la función equivocada, sale como `N relocs differ`, con una línea por referencia (`reloc at +0x0: _end (0x00828E94), game 0x00081000`). Si el `.rodata`/`.data`/`.bss` del objeto tiene otro tamaño que el del juego, las referencias a él no se comprueban (todo lo que va detrás de la pieza equivocada se desplaza) y su línea lo indica. Comprobado contra el enlazador real: las 417 relocaciones de los 7 archivos decompilados salen idénticas. Tampoco da por buena una sección `.data`/`.rodata` vacía cuando el original tiene bytes.
   - Herramientas: `tools/match.py` compara cada función en su dirección real (una función de tamaño distinto ya no descuadra las demás); `tools/try_variants.py` prueba variantes de código en serie (órdenes de sentencias, formas de expresión) y dice cuáles coinciden.
   - `tools/asserts.py` lista los 1,475 asserts del juego (archivo, línea, expresión, función); con `--lines` resume las líneas de un `.h`.
5. 🔄 Documentar los formatos. ✅ **RPK** (`docs/formats/rpk.md`): cabecera de 0x20 bytes con firma `RTPK`, tamaño total, banderas, alineación (0x800) y número de archivos; tablas opcionales de tamaños, posiciones, datos de usuario y nombres. Sacado del código de `bed/bedpfh` y comprobado contra los 49 `.RPK` del disco sin ninguna discrepancia. Falta el significado de la bandera `0x4000`.
   - ✅ **MAPUNIT** (`docs/formats/mapunit.md`): un `RTPK` de 263 salas, cada una otro `RTPK` con el modelo (`.mdl`: texturas TIM2 + dos `I3D_BIN`), las cámaras (`_c.bin`: posiciones fijas o caminos, con el campo de visión), la niebla y otros parámetros (`mapparam.bbb`), la colisión (`.i3r`/`.i3c`), las luces (`_l.bin`), el cielo (`tenkyu.rpk`) y los sectores (`sector.sec`, clase `SctLayer`). Comprobado contra las 263 salas sin discrepancias.
   - ✅ **ARA** (`docs/formats/ara.md`): un `RTPK` por área con el script del área, compilado a código MIPS (`ELFR101`) que el juego ejecuta en un intérprete MIPS propio (`sequence/`), una tabla de nodos (probablemente para la navegación), datos del área (nombres en japonés y sus salas) y, en 666 áreas, sus bancos de sonido `XVAB`. Comprobado contra los 1,134 `.ARA` sin discrepancias.
   - ✅ **STR** (`docs/formats/str.md`): están en `DATA/SND/XWS`, no en `DATA/SEQ`. PS-ADPCM sin cabecera a 48,000 Hz; los `S0xxxxx` son mono y los `S1xxxxx` estéreo, intercalados cada 0x10 bytes. Incluye los `.txth` para vgmstream y la tabla `STR_TBL.BIN`.
6. Capa de port: reemplazar las libs `sce*` por equivalentes Vita; reescribir el render (VU1 + GS) sobre vitaGL.

## Pendientes de la división y pistas nuevas (2026-09-28)

- **`.ctors`/`.dtors`** marcan 4 archivos con constructores globales; GCC los emite al final del archivo, así que dan finales exactos: `0x17F0D0` (dentro de `snd/sndman`), `0x2043DC` (dentro de `system/sysnowloading`), `0x2155F4` y `0x215A30` (dentro de `debug/mimu_debug`; el handler de assert `0x215A30` abre su propio archivo). Hay archivos escondidos en esos rangos.
- ✅ **Middleware identificado** (`0x218500`–`0x24B490`, ~200 KB, dos librerías en C que no son del SDK): `mw/i3d` (`0x218500`–`0x237D00`, gráficos: IDs de formato `I3D_BIN`/`I3D_I3M`/`I3D_I3C`, la llaman `dog/`, `mag/`, efectos y menús) y `mw/sound` (`0x237D00`–`0x24B490`, la llaman `snd/` y `game/`). Todas sus funciones están alineadas a 8 (otras opciones de compilación), así que el relleno NO marca archivos. Dividirlas en sus `.c` quedó pendiente por falta de evidencia (para `mw/sound` ya la hay desde el 2026-11-23: los prefijos de sus nombres reales, `rxSndSys`, `rxSndVoice`, `rxFile`, `rxTh`, `rxSys`, `rxGs`...): no tienen asserts ni rutas; la afinidad por llamadas (método de CodeCut) propone ~50 cortes por librería, pero en `mw/sound` solo 4 de 46 respetan sus 125 variables locales, así que no es fiable. Para el port, la API de `mw/i3d` es la frontera natural: se puede reimplementar sobre OpenGL/vitaGL sin decompilarla byte a byte.
- ✅ **Falsos positivos del SDK corregidos**: funciones globales que coincidían en varias direcciones (`sceVu0ClampVector` ×4, `sceVu0TransposeMatrix` ×3, `__get_eh_context` ×5) eran imitaciones cortas dentro del middleware; se conserva solo la copia rodeada de su librería (648 nombres). Los tramos falsos `sdk/libvu0`/`sdk/libgcc` en `0x236AC8`/`0x238740` desaparecieron.
- ✅ **`.data` y `.bss` divididos por archivo** (antes bloqueaban el C++). Dueño de cada variable = el único archivo cuyo código la usa, o (en `.data`) cuyas funciones/`.rodata` apunta una tabla; luego la secuencia más larga que respeta el orden de enlace. `.data`: 450 variables con dueño único, 443 (98%) consistentes, 46 archivos con bloque. `.bss`: 318, 291 (92%), 31 archivos; el primero es el buffer `_args` de crt0 (0x144 bytes). `.sbss` (188 bytes, usada por las funciones RTTI y libc) queda en un solo bloque. El tamaño de `.bss` se calcula del ELF (splat omitía 0x48 bytes de alineación): el ELF reconstruido termina en `0x828E94` como el original.
- **Prototipo**: existe un prototipo de localización del 19-jul-2006 catalogado en Hidden Palace, y una demo USA. Se desconoce si conservan símbolos (Sly 1 obtuvo nombres y archivos de un prototipo así).

## Formatos de audio

- `DATA/SND/XWS/*.STR` (844): PS-ADPCM crudo sin cabecera, 48,000 Hz; mono (`S0xxxxx`) o estéreo intercalado cada 0x10 (`S1xxxxx`); `vgmstream` lo lee con los `.txth` de `docs/formats/str.md`.
- `DATA/SND/XV/*.SE` (36): bancos con firma `XVAB` y bloques `HEAD`/`TGIF`/`TGPG`/`TGSP`; formato sin documentar (no está en vgmstream). Se entenderá al decompilar `snd/`.

## Librerías del SDK

`tools/sce_symbols.py` identifica 648 funciones por firma (base de datos de PS2Recomp). Orden en `.text` tras el juego: middleware `mw/i3d` y `mw/sound` (`0x218500`–`0x24B490`), luego libcdvd, libmc, libmpeg, libgraph, libdma, libvu0, libdev, libkernl, libipu, libdbc, libpad2, libvib, libscf, libm, libgcc, libc (y dos colas de libkernl/libgcc). Ninguna firma coincide dentro del código del juego, lo que confirma el límite `0x218500`. Cada librería tiene su propio bloque de `.rodata`.

## Pistas para decompilar

- `FUN_00215a30` es el handler de assert del juego: `printf("Assertion Failed: %s(%d)   %s\n", file, line, expr)` y bucle infinito. Cada llamada revela el archivo, la línea y la expresión originales.
- Los destructores GCC2 reciben `int __in_chrg`; el bit 0 indica si hay que liberar la memoria después.

## Riesgos principales para Vita

1. Microprogramas VU1 (44): hay que reescribirlos como shaders vitaGL/GXM.
2. Efectos de post-proceso del GS (grano, niebla, blur).
3. Formatos propietarios sin documentar.

## Herramientas evaluadas (2026-09-28)

| Proyecto | Veredicto |
|---|---|
| `chaoticgd/ghidra-emotionengine-reloaded` | **En uso.** v2.1.37 compilada contra Ghidra 12.1.4 |
| `bigianb/ghidra-ps2ee` | Abandonado (2019); su propio README remite a la línea beardypig → chaoticgd |
| `zipzip11/ps2-dwarf1` | No aplica a nuestro ELF (sin DWARF), **sí a PoPoLoCrois** (SCPS-15063, DWARF 1): tipos de `rxmpeg.c` y de las cabeceras rx (2026-11-23) |
| `Raikaru/mwccps2-debugger` | No aplica a Rule of Rose (GCC); PoPoLoCrois sí es Metrowerks (`.mwcats`), por si hace falta leer su depuración |
| `Cwf1997/ruleofrose` | "Decomp" vacío (solo README); sin código |
| `blueroses107-ai/Rule-of-rose-korean-translation` | Solo README |
| Cheats widescreen de OPL para SLUS_214.48 | Pueden dar direcciones de cámara/FOV |
| `TheOnlyZac/sly1` + `theclub654/ProjectCane` | Referencia principal: decomp C++ de PS2 con splat (ee-gcc 2.95.2 de SN) y su port jugable a PC. Obtuvo nombres/archivos de un prototipo con símbolos |
| `ethteck/kh1`, `Fantaskink/SOTC`, `RossyDoubleUnderscore/ICO-decomp`, `weirdbeardgame/Fatal-Frame-1`, `parappadev/parappa2` | Usan ee-gcc 2.96 + splat: referencias para `.data`/`.bss`, objdiff, progreso |
| `LostTemplarRH/sce-symbol-scanner` | Origen de la base de firmas; su CLI (Java, pre-release, sin licencia) usa además vecindad para funciones cortas. No ejecutado |
| `cualquiercosa327/psretrox` | Existe (herramienta de decompilación/recompilación PS2); no evaluada a fondo |
| `matt-kempster/m2c` | Sí, para decompilar: MIPS→C con GCC y C++ parcial (GPL, se instala como herramienta) |
| `vgmstream/vgmstream` | Sí, para el audio `.STR` (con `.txth`); no conoce los bancos `XVAB` |
| `ps2dev/ps2sdk` | Referencia de registros de hardware (GS/DMA/VIF); su API no es la de Sony (`sce*`) |
| `xerpi/libvita2d` | Posible para la UI en Vita; sin cambios desde 2022, vitaGL cubre lo mismo |
| Scripts de Noesis | No hay scripts públicos para Rule of Rose (búsqueda sin resultados) |
| `ran-j/PS2Recomp` | **En uso su base de firmas del SDK** (vía `tools/sce_symbols.py`). Su recompilador estático queda como opción para arrancar el port antes de terminar la decompilación |
| `N64Recomp/N64Recomp` | Mismo enfoque para N64 (el port de Zelda 64). Idea para nosotros: un port híbrido, todo el juego recompilado y cada función decompilada sustituyendo a la recompilada. `tools/export_recomp.py` da a PS2Recomp nuestro mapa de funciones; PS2Recomp es GPL-3.0 y experimental (GS/VU lentos) |
| `n64decomp/sm64` | Decomp de referencia: de ella vienen `include/target.h` (TARGET_PS2/TARGET_PC), `tools/host_check.py` y la idea de una compilación NON_MATCHING jugable |
| `jhuapl/codecut` | No: guarda el archivo de cada función en el *Namespace* de Ghidra, que usamos para las clases C++; nuestras pistas (asserts + orden de `.rodata`) son más exactas que su heurística |
| `astrelsky/ghidra_MIPSR5900` | Archivado (2020); reemplazado por ghidra-emotionengine-reloaded |
| `Rinnegatamante/vitaGL` | Sí, en la etapa Vita: capa OpenGL sobre sceGxm, muy activa |
| `TheOfficialFloW/gtasa_vita`, `bully_vita` | Referencia para la etapa Vita (audio, memoria, vitaGL); son ports de binarios Android, no de PS2 |
| `vitasdk/vitasdk` (imagen Docker oficial) | Sí, en la etapa Vita, fijando una serie mensual |

## Estado de la decompilación (2026-11-09)

Ver `tools/progress.py`. Todo lo subido compila idéntico (SHA-1 del load image).
Pendientes concretos y cercanos, todos con su C++ bajo `NON_MATCHING`:

- `mag/maglife`: `func_0011A14C` (2 instrucciones) y `func_0011A320` (1); el
  2026-11-09 se probaron más formas de la condición sin éxito. El
  relleno de delay slots ve `$a0` vivo en el destino del salto; no se encontró
  qué lo provoca en el fuente.
- `mag/magloader`: `func_001420F8` ($s2/$s3 cambiados) y `func_00142908`
  (6 instrucciones de orden).
- `mag/magscene`: `func_00134944` y `func_00134A00` (registros de float).
- `mag/maglifewindow`: `func_0012F7F4`, `func_0012F824`, `func_0012FE30` (orden
  de stores; `build/perm.py`, local, prueba órdenes a fuerza bruta).

Traducción mecánica (2026-11-09): 13.42 % del `.text` del juego. Casi todos los
archivos del juego tienen ya su `.cpp` con lo que el borrador de m2c iguala tal
cual. Lo que queda necesita trabajo a mano o mejorar el traductor; los rechazos
más comunes son funciones con `float`, variables en pila y acceso a campos de
structs por valor. Familias repetidas sin resolver: en `unk/GotMain` y
`unk/PigMain`, `func_001594D0` y sus cuatro hermanas (dos pruebas de bits tras
la comprobación 0xB/0xC), y `mag/magloader` `func_001420F8` (`$s2`/`$s3`).

Traductor nuevo (2026-11-10): 15.41 % del `.text` del juego. `tools/match.py
--server start` deja un contenedor encendido (1.5 s por prueba en vez de un
minuto en Windows) y `tools/auto_m2c.py` sustituye a los scripts locales:
traduce con tipos explícitos, `float`, variables en pila, llamadas por puntero
y prototipos deducidos para m2c; `--report` dice por qué falló cada función.
Quedan 957,672 bytes en ensamblador. Lo que más pesa, por orden: funciones que
compilan pero difieren (339 KB; registros y orden de instrucciones), copias de
structs que m2c no entiende (`ldl/ldr/sdl/sdr`, 200 KB), copias de 128 bits
(82 KB), reinterpretaciones `float`/entero (79 KB) y aritmética `double`
(llamadas a `fptodp`, `dpadd`...). Hallazgos del compilador: recorta los
decimales de las constantes `float` (0.1f es 0x3DCCCCCC) y emite del último al
primero algunas asignaciones consecutivas del mismo valor.

Trabajo en paralelo (2026-11-12): 22.06 % del `.text` del juego (253,144 /
1,147,560 B), 117 de 125 archivos con C++ (29 completos). El día empezó en
16.80 %. Un coordinador (Claude) reparte lotes de funciones chicas a varios
agentes, cada uno en su worktree (`tools/new_worktree.sh`), los verifica con
`tools/match.py` y la compilación completa, y los integra
(`tools/merge_worker.sh`); el ciclo entero lo hace `tools/orca/next_batch.sh
<worker> --loop` (ver `docs/WORKER_BRIEF.md`). Con `--retry`, un worker solo
recibe funciones que otro ya se saltó. `tools/twins.py` encuentra funciones
pendientes con las mismas instrucciones que una ya hecha y da su C++ como
punto de partida. Modelos probados: DeepSeek V4.1 Flash (OpenCode), Gemini
3.8 Flash y Gemini 4 Hydrogen (Antigravity), DeepSeek V4 Pro (2 de 10 en
segundos intentos) y Claude Fable 5.2 (8 de 10 en segundos intentos).

Hallazgos: GNU as 2.10-ee a veces pierde el `lui` de una macro `lw/sw
$r,sym($reg)` y deja el R_MIPS_HI16 sobre otra instrucción;
`tools/fix_hi16.py` lo repara en cada objeto (build y match.py). La jerarquía
real de `MagLife*` está en `mag/maglife.h` (los "key methods" deciden qué
archivo emite los nombres RTTI, y con ello dónde empieza cada `.rodata`).

Estado (2026-11-15, tarde): 28.07 % del `.text` del juego (322,124 /
1,147,560 B). Equipo: Gemini 4 Hydrogen (funciones de hasta 120
instrucciones; el que más rinde, ~45 KB en un día), Codex GPT-6.1-Sol
(funciones de 121 a 400; limitado por el plan Plus a ~1,5-2 h por bloque
de 5 h), OpenCode GLM-5.3 (61-120) desde las 18:05; investigación de solo
lectura con Sonnet (criterio) y Flash (rastreo), en notes/RESEARCH_QUEUE.md.
Hallazgo del día: el compilador alinea a 16 todas las tablas de saltos, y
eso destapó 15 límites de `.rodata`/archivo mal puestos (corregidos; quedan
5). Sin símbolos externos: la demo/prototipo SLUS-28064 y Chulip no aportan
nombres (Chulip no comparte motor). Corrección posterior: `i3d` no es de Punchline sino el «i3d package» de SCE Japón (Ape Escape 3 lo enlaza; `notes/RESEARCH_QUEUE.md`, `notes/I3D.md`).


## Estado (2026-11-22): 38.93 %

446,696 de 1,147,560 bytes del código del juego (127 de 134 archivos); 100
archivos compilan también con g++ y clang modernos. Middleware y SDK siguen
al 0 % (en ensamblador; para el port irán por una capa propia, no matching).
El 22 de noviembre se pasó de 34.93 % a 38.93 % (+45,868 bytes), el mejor día
del proyecto. Lo que más rindió:

- Cabeceras de clase por familia (plan de la investigación R22,
  `notes/research/R22-class-families.md`): enemigos (`src/emy/emy.h`, +66
  funciones), tareas (`task/cmnitask.h`), menús (`unk/mnuBase.h`,
  `mnu/mnucommon.h`), efectos (`unk/Eff0.h`); en total unas +160 funciones.
- Listas de intentos NON_MATCHING ordenados por cercanía
  (`tools/regalloc_triage.py`): 28 resueltos, sobre todo saltos likely
  (`ASM_NOTHROW` en las funciones llamadas, `bool` intermedio, salida
  temprana), registros (`PS2_REG`) y tipos de 64 bits.
- Herramientas: arreglos de la auditoría externa (match.py compara colas de
  datos y relleno de `.text`; try_variants no toca `src/`; host_check falla
  si el compilador no arranca); permutadores mejorados (investigación R23,
  `notes/research/R23-permuters.md`): Cyrax (`tools/permute.py`) prueba
  `throw()`, cambios de flujo y fijación de registros; Sektor
  (`tools/perm_official.py`) prepara C++ (clases de cabeceras como structs C,
  plantillas, llamadas a métodos no virtuales) y pasó de 15 a 27 de 79
  intentos preparables.

Pendiente: la lista G de cabeceras (TskMsgMan, efectos, MagLifeBwn,
MagLifePC, archivos sin clase), las llamadas virtuales para Sektor, y los
254 intentos NON_MATCHING (138 KB) que quedan.

## Estado (2026-11-23): 40.25 %

461,904 de 1,147,560 bytes del código del juego (127 de 134 archivos).
La noche del 22 al 23 se pasó de 39.23 % a 40.25 % (+11,772 bytes); la
sesión entera (desde el 22 a la 01:20) fue de 34.93 % a 40.25 %.

- Cabeceras (lista G, `build/workers/fable-tasks.tsv`): G2 efectos, G3
  MagLifeBwn, G4 MagLifePC, G5 cuatro archivos sin clase (entre ellos la
  máquina de guiones `unk/0020ED9C`), G6 los Tsk con `task/cmnitask.h`, G7
  `mnuBase.h` + MnuPBook. Falta G7 MnuDiary. Neon (Gemini 4 Neon) y Argon
  sin cuota semanal hasta el 29 y el 30.
- Permutadores: **Smoke** (cpp_permuter de CriminalRETeam, MIT, C++ sin
  traducir; `tools/cpp_perm.py`, `tools/cpp_perm_queue.py`, puntuación
  `tools/cpp_perm_score.py`) es el principal: 3 exactas en la primera
  noche, y su mejor variante sirvió a Codex para otra. Sektor retirado;
  Cyrax queda como segunda pasada rápida (tres mutaciones nuevas del kit de
  Xenosaga). La cola de Smoke quedó en la 20 de 118 (`build/workers/cpp-perm.log`).
- Codex (GPT-6.1-Sol): 13 exactas en tandas de "casi" de 1 a 11 ediciones.
- Investigación externa (`notes/research/external-2026-11-23-*.md`):
  alineación medida con el compilador (cadenas, arrays y structs a 8;
  tablas de saltos a 16); el compilador es el ee-gcc 2.96 de decompme sin
  los parches de Xenosaga (decimales truncados como en el juego; ningún
  "casi" por orden tiene la huella del parche LO_SUM, `tools/order_probe.py`).
- Herramientas nuevas: `tools/verify_change.py` y `tools/header_brief.py`
  (los workers comprueban sin el build completo), `tools/regalloc.py
  --compare`, `tools/map_pal_names.py` (nombres de RoR-Port, GPL, solo como
  pistas locales; el dueño hablará con su autor), ejecutable PAL extraído
  a `disc/pal/` (sin símbolos; clase propia `magSeqLoader`).

Pendiente: G7 MnuDiary; seguir la cola de Smoke; pasar a Smoke los trucos
propios de Cyrax (throw(), PS2_REG, inlines, retipos); unos 250 intentos
NON_MATCHING.

## Estado (2026-11-23, tarde): 40.33 %

462,772 de 1,147,560 bytes del código del juego (127 de 134 archivos).

- **G7 terminada** (`unk/MnuDiary` con los tipos de `mnuBase.h`/`MnuDiary.h`):
  9 funciones exactas pasadas a campos con nombre, 7 intentos con tipos
  (los accesos a mano bajaron de 229 a 33, el resto son de otras clases) y
  3 funciones nuevas exactas (`func_00198CA8`, `func_00199B3C` con
  Smoke; `func_00199714` quedó del tamaño exacto, de 136 a 63 cambios).
  G8–G14 (mcdman, TskEnemyMove, MnuRpk/0018BD94, gamsnd, TskMsgMan 2.ª
  pasada, sprtexture, msgman) quedan **reservadas para Neon/Argon**
  (Antigravity) cuando vuelva su cuota (29–30 nov), en
  `build/workers/fable-tasks.tsv`.
- **Reglas de legibilidad** (tras una carta abierta en Reddit y el skill de
  lemiur): tipos con nombre en vez de desplazamientos y una sola declaración
  por símbolo (`CLAUDE.md`, `docs/DECOMPILING.md`, con tabla de «fake
  matches» y el orden de diagnóstico). `tools/rules_check.py` cuenta la
  deuda en el código exacto (2,395 desplazamientos, 3,501 alias en
  `config/rules_check.tsv`) y la integración, `verify_change.py` y Smoke
  rechazan cualquier archivo que la aumente. `progress.py` la muestra.
- **Smoke** solo permuta intentos con tamaño exacto y referencias
  correctas (97 → 20 candidatos); lo demás necesita trabajo de fuente.
- **Licencia MIT** para nuestro trabajo (no cubre nada del juego).
- **PoPoLoCrois - Tsuki no Okite no Bouken** (SCPS-15063, disco del dueño):
  su ejecutable conserva `.symtab` (12,123 funciones), relocaciones y DWARF
  1; su código propio es Metrowerks, pero la RX Library es idéntica a la
  nuestra. `tools/donor_symbols.py` dio 586 nombres únicos (287 nuevos,
  procedencia `donor-popolo`): 313 de las 583 funciones de `mw/sound`.
  La Fan Gentei Disc y el «3 Title Special Disc» (Saru! Get You! 2, Boku no
  Natsuyasumi 2; PoPoLoCrois solo en vídeo) no tienen símbolos. Detalle en
  `notes/BUILDS.md`.
- Guardada para la etapa Vita: `notes/research/vita-porting-guide-reddit-2026-11-23.md`.

Pendiente: ver `notes/NEXT_SESSION.md`.

## Estado (2026-11-24): 45.10 %

517,524 de 1,147,560 bytes del `.text` del juego (de 40.33 % la noche
anterior). 115 de 127 archivos pasan g++ y clang++ modernos; deuda de
legibilidad 1,976 desplazamientos y 3,225 alias (de 2,385 y 3,501).

- Hydrogen (Gemini 4) hizo casi todo el avance del día, archivo por
  archivo (magscene, maglifepcmode, maglifebwn, Eff0, tsk_scene, emy_main,
  NorOutAttack, GrgMain, magscenecamera, 001A6830, EmyOut, 002039A4,
  001D1BEC, NorMain, TskSnd, maglifemenusp, EventTestTask, BdsMain...).
- Codex: G13 (`spr/sprtexture.h`), G14 (`msg/msgman.h`) y G11
  (`game/gamsnd.h`: tipos de sonido unificados en `SND_PARAM`; deuda de
  gamsnd 38/99 -> 2/0) y casi resueltas sueltas.
- `main` = 0x002045A8 (última llamada de crt0; RozuRecomp da el mismo
  nombre).
- Registro de técnicas: cada commit de función lleva `Technique:` o
  `Blocker:`; `tools/techniques.py` los agrupa por familia y modelo y lista
  los intentos que solo esperan alineación de datos (tres resueltos así).
  Primera promoción a `docs/EE_GCC_TECHNIQUES.md`: orden de lectura,
  forma real de las tablas, retornos tempranos, ayudantes por familia.
- `tools/merge_worker.sh`: acepta bajar `config/rules_check.tsv` (nunca
  subirlo) y revisa los archivos que incluyen una cabecera cambiada de
  forma indirecta (un `#include` nuevo en `mag/magscene.h` rompió el
  build a través de `magsystem.h` -> `msg/msgman`).
- Permutadores sin cuota: triage completo (253 casi), Smoke 1 de 10,
  Cyrax 0.
- Investigación: R29 (rule-of-rose-recomp, recompilación estática PAL,
  MIT: útil para el port) y R30 (nombres SDK de RozuRecomp por confirmar).

