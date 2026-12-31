# Aviso

*(English: [NOTICE.md](NOTICE.md))*

## Sin afiliación

Proyecto de aficionados, no oficial y sin ánimo de lucro. **No está afiliado, respaldado ni relacionado con** Kemco, Gremlin, Nintendo,
Microsoft ni los autores de los proyectos en los que se apoya. *Top Gear*, *Super Nintendo*, *Xbox* y los demás nombres y marcas son de sus
respectivos dueños. Aquí no se vende nada.

## Lo que este repositorio no distribuye

Ni ROM, ni nada sacado de una. Ni el juego. Ni programa ni paquete compilados. Ni ninguna de las bibliotecas que van en el paquete. Ni avances
guardados. Ni imágenes para el paquete: las que se usan en las consolas llevan arte que no es nuestro. Ni certificado de firma, ni la huella de
ninguno. El `.gitignore` lo bloquea todo por extensión.

Los guiones descargan los demás proyectos de donde los publican sus autores, en tu PC, cuando los ejecutas. Las ROM son tuyas, y nunca pasan
por aquí.

## Lo que sí contiene del trabajo de otras personas

| | Líneas | Qué es | Licencia |
|---|---|---|---|
| De `patches/01-fibers.patch` a `05-auto-save.patch` | 243 quitadas, y 731 alrededor de las nuestras, en 17 archivos | De [Top Gear PC](https://github.com/thebradshaw/topgear-pc) y, en dos de esos archivos, de [LakeSnes](https://github.com/angelo-wf/LakeSnes). Los parches las necesitan para encontrar su sitio. De las 838 que añaden, algunas son esas mismas con un cambio | GPL-3.0; LakeSnes, MIT |
| `patches/06-sdl3-uwp.patch` | 7 quitadas, y 72 alrededor de las nuestras, en 3 archivos | De [SDL3](https://github.com/libsdl-org/SDL) y de [SDL3-uwp](https://github.com/XboxEmulationHub/SDL3-uwp). Las 49 que añade son nuestras, y se pueden usar bajo la misma licencia | zlib |
| `patches/LICENSE-LakeSnes.txt`, `patches/LICENSE-SDL3.txt` y `LICENSE` | 21, 18 y 674 | Las licencias de LakeSnes y de SDL3, y la GNU GPL-3.0, que es la de Top Gear PC y la de este repositorio | — |

Lo demás es nuestro: `src/`, los guiones, el manifiesto y la documentación.

## El paquete que compilas es tuyo, y solo tuyo

Lleva dentro tus ROM, y los logotipos de los tres juegos, que enseña el lanzador y que no están bajo la GPL: todo eso es de sus dueños. No se lo
pases a nadie.

## Retirada

Escribe a **jajdpmail@gmail.com** y se retira. Sin discusión y sin demora.
