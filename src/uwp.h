// Va delante de main.c y de launcher.c (/FI). En la Xbox los dos programas son uno solo, con una sola ventana y un solo
// dibujo, y escriben en LocalState: aquí se cambian por eso las siete funciones de SDL que en el PC daban otra cosa.
// Lo que hay detrás está en main.cpp, que lo deja apuntado en las propiedades generales de SDL: así lo ve también el
// juego, que va en una biblioteca aparte (topgear.dll) para que cada partida empiece con todas sus variables a cero.
#pragma once
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>

typedef struct TgXbox {
  const char *carpeta;                                       // LocalState, con la barra al final
  bool (*ventana)(SDL_Window **ventana, SDL_Renderer **dibujo);  // la de siempre, como recién creada
  void (*presenta)(SDL_Renderer *dibujo);                    // presenta la imagen y apunta el ritmo
} TgXbox;
#define TG_XBOX "topgear.xbox"

#ifndef __cplusplus
#define TG_CONSOLE 1
static inline const TgXbox *tg_xbox(void) { return (const TgXbox *) SDL_GetPointerProperty(SDL_GetGlobalProperties(), TG_XBOX, NULL); }
#define SDL_GetBasePath() (tg_xbox()->carpeta)
#define SDL_CreateWindowAndRenderer(titulo, ancho, alto, opciones, ventana_, dibujo) (tg_xbox()->ventana((ventana_), (dibujo)))
#define SDL_RenderPresent(dibujo) (tg_xbox()->presenta(dibujo))
#define SDL_DestroyRenderer(dibujo) ((void) 0)
#define SDL_DestroyWindow(ventana_) ((void) 0)
#define SDL_Quit() ((void) 0)
#endif
