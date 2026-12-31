# Top Gear en Xbox — un port UWP

Cómo coger [Top Gear PC](https://github.com/thebradshaw/topgear-pc) 2.4.0, que tiene *Top Gear* (1992), *Top Gear 2* (1993) y *Top Gear
3000* (1995), de Super Nintendo, reescritos en C, y ejecutarlo **en una Xbox Series X o Series S en modo desarrollador**.

*(English: [README.md](README.md))*

Lo que hacen los juegos es código en C compilado para la consola, y los dibujos, los circuitos y la música salen de tus propias ROM. Los
chips de imagen y de sonido de la Super Nintendo son los de un emulador pequeño que va dentro. Va a 60 FPS a 1080p en las dos, en pantalla
ancha y con uno o dos jugadores. *Top Gear 3000* también enseña 60, pero sus carreras se mueven 30 veces por segundo: su programa no da más.

**Para compilarlo e instalarlo: [docs/INSTALL.es.md](docs/INSTALL.es.md)**, de una carpeta vacía al juego en la consola.

## En qué consola se probó

**En una Xbox Series X y en una Xbox Series S**, las dos en modo desarrollador, manejándolas desde un ordenador: el lanzador, carreras de
los tres juegos con uno y con dos jugadores, el primer país de *Top Gear* entero, el primer sistema de *Top Gear 3000* entero, lo que se
guarda, las opciones, el avance rápido, y salir a la pantalla de inicio y volver. **Los tres se han jugado también con un mando, en la
Series S: van bien, y el mando vibra.** Lo que está probado y lo que no, en [cómo se verificó](docs/HOW-IT-WORKS.es.md#cómo-se-verificó).

Si lo juegas, [di aquí cómo te ha ido](https://github.com/jajdp/topgear-xbox/issues).

## Qué hay aquí

| | |
|---|---|
| `tools/` | Tres guiones que van de una carpeta vacía a un paquete firmado: descargan, compilan y empaquetan, con todo en la versión exacta con la que esto se probó. Y los dos que usan ellos |
| `patches/` | Lo que cambia en el juego, en ocho parches que van uno encima de otro, y en SDL3, en otro más. [Siete de ellos valen también para el PC](docs/HOW-IT-WORKS.es.md#lo-que-cambia-parche-a-parche) |
| `src/` | La entrada para la consola: lo que hace que el lanzador y el juego se turnen en una sola aplicación |
| `package/` | El manifiesto, y los ajustes con los que viene. No hay nada que editar en él |
| `docs/` | [El paso a paso](docs/INSTALL.es.md), [cómo funciona](docs/HOW-IT-WORKS.es.md), [las versiones exactas](docs/DEPENDENCIES.es.md) y [las imágenes del paquete](docs/ASSETS.es.md), en inglés y en español |

## Qué **no** hay aquí

Ni ROM, ni nada sacado de una, ni programa compilado, ni paquete, ni arte, ni certificado de firma, ni ninguna de las bibliotecas que van en el
paquete: los guiones las traen de donde las publican sus autores. Mira [`NOTICE.es.md`](NOTICE.es.md).

## Lo que hace falta antes

| | |
|---|---|
| Un PC | Con Windows 10 u 11, Git y Visual Studio 2022. [INSTALL.es.md](docs/INSTALL.es.md) dice qué partes de él |
| Tus propias ROM | Las americanas de los juegos que quieras jugar. Con una basta |
| Una Xbox | Series X o Series S, en modo desarrollador |

## Lo que hubo que resolver

Esto es lo que costó tiempo. La receta ya se ocupa de todo:

| | Síntoma | Arreglo |
|---|---|---|
| 1 | En un PC, el lanzador abre otro programa y se cierra. La consola solo abre aplicaciones UWP, y una no puede abrir otro programa | Los dos van en una sola aplicación y se turnan. El juego es una biblioteca que se carga para jugar y se descarga al salir, así que siempre empieza de cero |
| 2 | El avance rápido baja a 8 imágenes por segundo | Dibujaba cuatro imágenes por cada una que enseñaba. Las que nadie ve ya no se dibujan, y se queda en 60. **Vale también para el PC** |
| 3 | Al volver de la pantalla de inicio, el juego sigue sin sonido | La consola da un aviso que SDL3 no conoce (`0x88890026`), y SDL3 da el altavoz por muerto. Ahora lo abre otra vez. **Le puede pasar a cualquier juego con SDL3** |
| 4 | No funciona ningún mando | SDL3 trae apagado el lector de la consola, y hay que decírselo (`SDL_HINT_JOYSTICK_WGI`) |
| 5 | El jugador 1 es un mando que no tiene nadie en la mano | La consola puede enseñarlos. Aquí el jugador 1 es quien pulsa, y el 2, el siguiente |
| 6 | El menú de opciones no se abre, y no se lee desde el sofá | Se abría con el botón Xbox, que la consola se queda para ella. Ahora es **Vista**, con la letra más grande |
| 7 | Se instala, y no se abre: `0x8027025B` | Las bibliotecas de C++ van como dependencia, y no dentro del paquete |
| 8 | El paquete no cabe, aunque hay sitio | La primera instalación pasa por una zona pequeña de la consola. Entra primero un paquete mínimo, y el de verdad después, como actualización |
| 9 | Ganas un país de *Top Gear*, apagas la consola, y al volver no está abierto | El juego no lo daba por alcanzado hasta acabar una carrera en él. Ahora se guarda en cuanto enseña su contraseña. **Vale también para el PC** |
| 10 | *Top Gear 3000* no recuerda hasta dónde llegaste | Su cartucho no tenía memoria: daba una contraseña al llegar a cada sistema. Ahora se conserva la última, y sale ya escrita. **Vale también para el PC** |
| 11 | Al pausar *Top Gear 3000*, la imagen se encoge a 4:3 | Solo las carreras se dibujan a lo ancho, y la pausa no decía que estaba en una. Ahora lo dice. **Vale también para el PC** |
| 12 | La carrera de *Top Gear 3000* es una pantalla negra, si se compila para el PC con Visual C++ | Su cartucho lleva un chip más, que se lee byte a byte. Dos lecturas iban en una misma expresión, y cada compilador elige cuál va primero. Ahora cada una tiene su línea. A la consola no le pasaba: aquí se compila con clang |

[HOW-IT-WORKS.es.md](docs/HOW-IT-WORKS.es.md) tiene el detalle.

## Créditos y licencia

**Casi nada de lo que hace que esto funcione es nuestro.** Este repositorio es una receta que junta el trabajo de otras personas; sin
cualquiera de estas piezas no habría port.

| Qué hace | Quién lo hizo | Licencia |
|---|---|---|
| **[Top Gear PC](https://github.com/thebradshaw/topgear-pc)** — los tres juegos reescritos en C, el lanzador, la pantalla ancha, el movimiento suave, los fantasmas: lo que se compila aquí | **thebradshaw** (Vibe Slop Studios) | GPL-3.0 |
| **[LakeSnes](https://github.com/angelo-wf/LakeSnes)** — dentro de él, la imagen y el sonido de la Super Nintendo, y con qué se comprueba su código en C | **angelo_wf** y colaboradores | MIT |
| **[SDL3](https://github.com/libsdl-org/SDL)** — la ventana, la imagen, el sonido y los mandos | **Sam Lantinga** y colaboradores | zlib |
| **[SDL3-uwp](https://github.com/XboxEmulationHub/SDL3-uwp)** — SDL3 en la Xbox | **SternXD** y **worleydl**, de Xbox Emulation Hub | zlib |

**La entrada para la consola, los cambios, el español, los guiones y esta documentación** son de **Recompilaciones**, bajo la misma licencia
que el juego, la [GNU GPL-3.0](LICENSE). Lo que `patches/09-sdl3-uwp.patch` añade a SDL3 se puede usar también bajo la de SDL3.

Ninguna de estas personas hizo esta versión para la Xbox. Si algo falla en la consola,
[dilo aquí](https://github.com/jajdp/topgear-xbox/issues), y no a ellas.

*Top Gear*, *Top Gear 2* y *Top Gear 3000* son de sus dueños: los hicieron Kemco y Gremlin, para la consola de Nintendo. Este proyecto no está
afiliado con ellos, ni con Microsoft, ni con los autores de los proyectos de arriba, y no distribuye nada que les pertenezca: mira
[`NOTICE.es.md`](NOTICE.es.md). Los titulares de derechos pueden escribir a **jajdpmail@gmail.com**.
