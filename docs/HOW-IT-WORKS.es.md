# Cómo funciona

*(English: [HOW-IT-WORKS.md](HOW-IT-WORKS.md))*

## El camino, guion por guion

| Guion | Qué hace |
|---|---|
| `preparar.ps1` | Trae el código del juego y SDL3 para la consola, cada uno en su commit, y les pone los parches de `patches/` |
| `compilar.ps1` | Compila SDL3, y después el juego para la consola: los archivos de su autor, más los de `src/` |
| `empaquetar.ps1` | Junta el programa, SDL3, tus ROM y los primeros ajustes, con el nombre de tu certificado y la versión en el manifiesto; dibuja las imágenes que falten (`imagenes.ps1`), y empaqueta y firma |

Lo que comparten está en `comun.ps1`: dónde va cada cosa, cómo se encuentra Visual Studio, y cómo deja cada paso su registro.

## Las piezas

[Top Gear PC](https://github.com/thebradshaw/topgear-pc) es el programa de los tres juegos reescrito en C a partir de sus cartuchos. Los dibujos,
los circuitos y la música no están en él: los lee de tus ROM cada vez que se abre. Lo que hacían los chips de imagen y de sonido de la Super
Nintendo lo hace [LakeSnes](https://github.com/angelo-wf/LakeSnes), un emulador pequeño que va dentro. La ventana, los mandos y el altavoz son
de SDL3.

En un PC son dos programas: un lanzador, donde se elige el juego y sus opciones, y el juego. En la consola solo puede haber uno, con una sola
ventana. `src/main.cpp` hace de director, y `src/uwp.h`, que va delante de los dos al compilarlos, cambia siete funciones de SDL por las
nuestras. Así su código no se toca para eso.

| El juego espera | En la consola | Qué se hace |
|---|---|---|
| Que el lanzador abra otro programa y se cierre | Una aplicación no puede abrir programas | El lanzador deja apuntado el juego y termina. El juego se carga como biblioteca (`topgear.dll`), y se descarga al salir, con lo que todas sus variables vuelven a cero. Después vuelve el lanzador |
| Crear y destruir su ventana cada vez | Es siempre la misma | Se le da la que hay, como si fuera nueva, y se le anuncian otra vez los mandos |
| Escribir al lado del programa | Esa carpeta es de solo lectura | Trabaja en `LocalState`. Los primeros ajustes se copian ahí si faltan |
| Las ROM al lado del programa | Van dentro del paquete | Se buscan en `LocalState` y en el paquete |
| Que el botón B sea uno más | Puede sacarte de la aplicación | Se le dice a SDL3 que se lo quede (`SDL_HINT_WINRT_HANDLE_BACK_BUTTON`) |
| Que se vea lo que escribe | No hay dónde | Va a archivos: [Lo que deja en la consola](#lo-que-deja-en-la-consola) |

El compilador del juego y del emulador es clang, el que viene con Visual Studio. Dibuja exactamente las mismas imágenes que Visual C++, y cada
una cuesta un 27 % menos de trabajo, que es lo que necesita el avance rápido.

## Lo que cambia, parche a parche

Cada parche va encima del anterior.

| Parche | Qué hace | Vale para |
|---|---|---|
| `01-fibers.patch` | Las «fibras», los hilos con los que el juego se turna, se crean con las funciones que puede usar una aplicación de la Tienda. Y la comparación del autor entre el código en C y el cartucho deja de mirar un byte de relleno, que cambia con el compilador | Todos |
| `02-spanish.patch` | El español, en el lanzador y en el menú de opciones del juego, que estaba solo en inglés. Los textos están en `src/lang_es.h` | Todos |
| `03-fast-forward.patch` | [El avance rápido](#el-avance-rápido), sin dibujar lo que no se enseña | Todos |
| `04-console.patch` | Jugar sin nada más que un mando, menús para una tele y el contador de imágenes | La consola; el contador, también el PC |
| `05-auto-save.patch` | El guardado automático de *Top Gear* da un país por alcanzado cuando el juego enseña su contraseña. Antes esperaba a que se corriera una carrera en él: quien ganaba el país anterior y apagaba justo entonces, lo perdía | Todos |
| `06-top-gear-3000-dsp4.patch` | La carrera de *Top Gear 3000* [deja de ser una pantalla negra](#top-gear-3000) cuando se compila con Visual C++ | El PC |
| `07-top-gear-3000-auto-save.patch` | El guardado automático conserva también [la contraseña de *Top Gear 3000*](#top-gear-3000) | Todos |
| `08-top-gear-3000-pause.patch` | [La pausa de *Top Gear 3000*](#top-gear-3000) es tan ancha como la carrera | Todos |
| `09-sdl3-uwp.patch` | En SDL3: [el sonido al volver](#el-sonido-al-volver-de-la-pantalla-de-inicio), tres esperas que no tenían fin y ahora lo tienen, y el mando simulado, que usan las pruebas | Cualquier juego con SDL3 en la consola |

## El avance rápido

Ejecutaba cuatro cuadros enteros por cada uno que enseñaba, los dibujaba todos, y recuperaba los atrasos de golpe. Un cuadro cuesta 8 ms en la
consola. Cuatro no caben en los 16,7 que hay, los atrasos se sumaban, y la imagen caía a **7,9 por segundo**.

Dos tercios de ese tiempo se van en dibujar. Ahora los cuadros que nadie ve se ejecutan sin dibujarse, y un atraso no se recupera. El resultado:
59,94 por segundo, a cuatro veces la velocidad, en las dos consolas. *Top Gear 3000* se queda [un poco por debajo](#cómo-va) en su presentación.

No cambia nada más, y se comprobó con cuatro partidas grabadas, una de ellas de dos jugadores: la memoria y la última imagen son idénticas, y
las 5.625 imágenes que sí se enseñan, también. Se puede repetir con la herramienta del propio autor: `tg_headless --draw-every 4`.

## El sonido al volver de la pantalla de inicio

Al salir con el botón Xbox, la consola para el juego y anula su sonido. Al volver contesta `AUDCLNT_E_RESOURCES_INVALIDATED` (`0x88890026`).
SDL3 no conoce ese aviso y da el altavoz por muerto: el juego seguía, en silencio. El parche hace dos cosas:

- Trata el aviso como un dispositivo que se ha perdido, y lo abre otra vez.
- Si el sonido lleva un rato sin pedir datos, le pregunta. Uno anulado no vuelve a hablar, y SDL3 lo esperaba para siempre.

**Es de SDL3, y no de este juego**: le puede pasar a cualquier otro en la consola.

## Top Gear 3000

- **La carrera en negro.** Su cartucho lleva un chip más, el DSP-4, que calcula la carretera. El juego le lee los resultados byte a byte, y cada
  lectura pasa al siguiente. Los dos bytes de un número se leían en la misma expresión, y C no dice cuál va primero: gcc y clang empiezan por el
  bajo, y Visual C++, por el alto. Salían cambiados, y la carrera era una pantalla negra. Ahora cada lectura tiene su línea. En la consola no
  pasaba, porque aquí el juego se compila con clang.
- **La contraseña.** El cartucho no tiene memoria. Al llegar a cada sistema enseña una contraseña de 19 letras, que lleva la dificultad, el
  dinero, las piezas de los dos coches y la carrera siguiente. Ahora cada una se añade a `password3.txt`, y **PASSWORD** se abre con la última
  escrita y el cursor en **EXIT**. Si apagas el guardado automático, esa pantalla es la del cartucho.
- **La pausa.** La imagen volvía a 4:3, porque solo las carreras se dibujan a lo ancho y la pausa no decía que estaba en una. Ahora lo dice, con
  uno y con dos jugadores. De 602 imágenes de cinco partidas grabadas, solo cambian las de la pausa.

## Los mandos

- La consola puede enseñar un mando que no tiene nadie en la mano. Por eso el jugador 1 no es el primero de la lista, sino **quien pulsa** en el
  lanzador; y el 2, el siguiente que pulse.
- El botón Xbox no llega al juego. El menú de opciones, que en un PC se abre con él, está en **Vista**, y el SELECT de la Super Nintendo pasa a la
  palanca izquierda.
- Los demás botones van por su sitio: el de abajo es el de abajo. Se cambian en las opciones, en **Botones del mando...**.

## Cómo va

Medido el 2026-12-31, a 1920×1080. *Top Gear* y *Top Gear 2*:

| | Xbox Series X | Xbox Series S |
|---|---|---|
| Imágenes por segundo, en una carrera | 59,94 | 59,94 |
| La que más tarda | 17 ms; 23 al entrar en una carrera de dos | 17 ms |
| Trabajo por imagen, de los 16,7 ms que hay | De 7,3 a 8,9 ms | De 8,0 a 9,0 ms |
| Con el avance rápido, a cuatro veces la velocidad | 59,94; 11,4 ms de trabajo, 17 la peor | 59,94; 12,0 ms, 18 la peor |
| Al abrirlo | Una imagen de 0,08 a 0,16 s | Dos parones, de 0,3 a 0,5 s |

Los dos parones de la Series S son de la consola: el juego ya tiene la imagen hecha, y espera a que la pantalla la recoja. No vuelven a salir.

*Top Gear 3000* cuesta un poco más. En su primer sistema entero, tres carreras y casi 12 minutos:

| | Xbox Series X | Xbox Series S |
|---|---|---|
| Imágenes por segundo, una vez abierto | 59,94 | 59,94 |
| La que más tarda | 17 ms | 17 ms |
| Trabajo por imagen, de los 16,7 ms que hay | 8,5 ms de media, 12 la peor | 9,0 ms de media, 13 la peor |
| Con el avance rápido, en una carrera | 59,94; 14,9 ms de trabajo | 59,84; 16,2 ms |
| Con el avance rápido, en su presentación | De 58,5 a 59,1 | De 57,6 a 58,0 |

Sus carreras se mueven 30 veces por segundo dentro de esas 60 imágenes, y su programa no da más. En el cartucho se movían 20.

## Lo que deja en la consola

En `LocalState`, que enseña el **File explorer** del portal:

| | |
|---|---|
| `settings.txt`, `launcher.txt` y `controls.txt` | Las opciones, el idioma y el juego del lanzador, y los botones, si los cambias |
| `progress.txt`, `password2.txt` y `password3.txt` | Hasta dónde has llegado en *Top Gear*, la última contraseña de *Top Gear 2*, y las de *Top Gear 3000*, una por renglón: vale la última |
| `best-times.txt` y `ghosts*.bin` | Tus mejores tiempos, y las carreras que repite tu fantasma |
| `arranque.txt` y `arranque-anterior.txt` | El arranque paso a paso, los mandos, y las caídas, con su sitio en el código. El último, y el de antes |
| `ritmo.txt` y `ritmo-anterior.txt` | Cada 10 segundos, a cuántas imágenes por segundo iba y cuánto tardó la más larga |
| `salida.txt` y `errores.txt` | Lo que escriben el juego y SDL3 |

Los sitios que salen en `arranque.txt` (`topgear.dll+0x…`) se buscan en `compilado\topgear-dll.map` y `topgear-exe.map`.

## Interruptores para hacer pruebas

Dos archivos de texto en `LocalState`. Sin ellos, todo está como tiene que estar:

- `pruebas.txt` pulsa un mando simulado, una pulsación por renglón: el segundo, el mando (`m1` o `m2`), el botón o la palanca con su sentido, y
  cuántos milisegundos. Por ejemplo, `5 m1 a` o `20 m1 rightx+ 4000`.
- `argumentos.txt`, con una opción del juego en cada renglón.

## Cómo se verificó

**La receta.** Se siguió la guía desde una carpeta vacía, con la PowerShell que trae Windows, y su paso 9 sobre una carpeta que tenía la 1.0.0.
El paquete que salió se instaló en una Series S: allí se abrió el lanzador, y la primera carrera de *Top Gear 3000* corrió a 59,94. El programa es
el mismo que se probó antes en las dos consolas: enlazado en el mismo orden, las 5.583 entradas de los mapas del enlazador tienen el mismo nombre y
están en el mismo sitio.

**El juego contra el cartucho**, en un PC, con las pruebas de su autor y nuestros cambios puestos: las 18 de *Top Gear*, las 25 de *Top Gear 2*, las 7
de *Top Gear 3000*, tres de ellas nuevas, las de su contraseña, y las tres sesiones largas. Pasan las 53. Comparan la memoria y la imagen con las
del cartucho.

**En las consolas**, manejándolas desde un ordenador y con fotos de la pantalla:

| Prueba | Consolas |
|---|---|
| El lanzador: idioma, opciones, y pasar de un juego a otro | Las dos |
| Una carrera de *Top Gear 2* en pantalla ancha | Las dos |
| *Top Gear*: sus menús y el comienzo de una carrera, con la pantalla partida y entera | Las dos |
| *Top Gear*: ganar el primer país, con sus cuatro carreras hasta la meta, y correr en el segundo | Series S |
| Ganarlo y cerrar sin correr en el segundo: al volver, sale abierto y con su bandera | Series S |
| El coche fantasma de los dos, y los mejores tiempos de *Top Gear*, al volver a abrirlo | Series S |
| *Top Gear 2*: la contraseña de un país ganado, que al volver ya está escrita en **CONTINUE GAME** | Series S |
| *Top Gear 3000*: el primer sistema entero, con sus tres carreras hasta la meta | Las dos |
| *Top Gear 3000*: su contraseña, tecleada con el mando, guardada, y ya escrita al volver a abrirlo | Series S |
| *Top Gear 3000*: la pausa, a lo ancho, y seguir con la carrera | Series S |
| Dos jugadores, cada mando con su coche | *Top Gear*, Series S; *Top Gear 2*, Series X; *Top Gear 3000*, las dos |
| El menú de opciones y el contador de imágenes | Las dos |
| El avance rápido | Las dos |
| Volver al lanzador y abrir el otro juego | Las dos |
| Salir con el botón Xbox y volver, en un menú y en plena carrera: sigue donde estaba, con sonido | Series X; en una carrera de *Top Gear 3000*, las dos |
| Cerrarlo y abrirlo: las opciones cambiadas siguen | Series S |
| Un paquete más nuevo encima: se actualiza y conserva los ajustes | Las dos |
| Un paquete sin ROM: se copia una con el portal, sin cerrar el juego, y **X** la encuentra | Series S |

El ganador de ese primer país, y de ese primer sistema, es un programa: corrió antes en un PC, con el mismo código, y la consola repitió cada
pulsación. La contraseña de *Top Gear 2* se vio con una de las pruebas de su autor, que llega al final de un país sin correr sus cuatro carreras.
El juego no guarda nada mientras repite una partida, así que los guardados de los dos primeros se vieron con una compilación de prueba que sí lo hace.

**Con un mando**, una persona ha jugado los tres en la Series S: van bien, y el mando vibra.

**El sonido** se grabó en tres carreras en la Series X: ni un corte.

**Probado solo en un PC**, de *Top Gear 3000*: **1 PLAYER SPLIT**, **VS MODE** y el coche fantasma.

**Sin confirmar todavía:** llegar al final de alguno, dejar la consola en reposo con el juego abierto y, en *Top Gear 3000*, cambiar de arma y los
once sistemas que van después del primero.
