// La entrada de Top Gear en la Xbox (UWP): lo que el lanzador y el juego esperan de Windows y la consola no da.
// 1. Un solo programa. En el PC, el lanzador abre topgear.exe y se cierra. Aquí se turnan: el lanzador deja apuntado el juego
//    elegido, el juego se carga como biblioteca (topgear.dll) y, al salir de él, se descarga y vuelve el lanzador. Descargarla
//    pone a cero todas sus variables, que es lo que en el PC hace el abrir un programa nuevo.
// 2. Una sola ventana, un solo dibujo y una sola SDL, que duran lo que la aplicación (uwp.h).
// 3. Los archivos. La carpeta del paquete es de solo lectura: los ajustes, los tiempos y los fantasmas van a LocalState. Lo que
//    haya en «iniciales», dentro del paquete, se copia allí la primera vez. Las ROM se buscan en LocalState y en el paquete.
// 4. Los registros, en LocalState: arranque.txt cuenta el arranque, los mandos y las caídas; ritmo.txt, las imágenes por
//    segundo; salida.txt y errores.txt, lo que imprimen SDL y el juego. Se guardan los de la vez anterior.
// 5. Para probar sin mando ni volver a instalar: pruebas.txt y argumentos.txt, en LocalState (más abajo).
#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <string>
#include <vector>

#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.ApplicationModel.Core.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Security.ExchangeActiveSyncProvisioning.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.ViewManagement.h>

#include "uwp.h"
#include <SDL3/SDL_main.h>
#include "console.h"

extern "C" {
int tg_launcher_main(int argc, char **argv);  // el main() de launcher.c
// Las cabeceras las esconden a las aplicaciones de la Store, pero el sistema las tiene
__declspec(dllimport) PVOID WINAPI AddVectoredExceptionHandler(ULONG, PVECTORED_EXCEPTION_HANDLER);
__declspec(dllimport) USHORT WINAPI RtlCaptureStackBackTrace(ULONG, ULONG, PVOID *, PULONG);
}

static const ULONGLONG g_abierto = GetTickCount64();
static std::wstring g_datos, g_paquete;  // LocalState y la carpeta del paquete, con la barra al final

// ---------------------------------------------------------------- Los registros

static std::string Utf8(const std::wstring &t) {
  std::string s(WideCharToMultiByte(CP_UTF8, 0, t.data(), (int)t.size(), nullptr, 0, nullptr, nullptr), 0);
  WideCharToMultiByte(CP_UTF8, 0, t.data(), (int)t.size(), s.data(), (int)s.size(), nullptr, nullptr);
  return s;
}
static void Escribe(const wchar_t *archivo, const char *formato, va_list lista) {
  FILE *f = nullptr;
  if (g_datos.empty() || _wfopen_s(&f, (g_datos + archivo).c_str(), L"a") || !f) return;
  fprintf(f, "%7.1f s  ", (GetTickCount64() - g_abierto) / 1000.0);
  vfprintf(f, formato, lista);
  fputc('\n', f);
  fclose(f);
}
static void Apunta(const char *formato, ...) {
  va_list lista;
  va_start(lista, formato);
  Escribe(L"arranque.txt", formato, lista);
  va_end(lista);
}
static void Ritmo(const char *formato, ...) {
  va_list lista;
  va_start(lista, formato);
  Escribe(L"ritmo.txt", formato, lista);
  va_end(lista);
}

static std::string Donde(const void *direccion) {
  HMODULE m = nullptr;
  wchar_t ruta[512] = L"(sin módulo)";
  if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)direccion, &m) && m) GetModuleFileNameW(m, ruta, 512);
  const wchar_t *nombre = wcsrchr(ruta, L'\\');
  char texto[600];
  snprintf(texto, sizeof(texto), "%s+0x%llX", Utf8(nombre ? nombre + 1 : ruta).c_str(), (unsigned long long)((const char *)direccion - (const char *)m));
  return texto;
}
static void Pila() {
  void *pila[24];
  const USHORT n = RtlCaptureStackBackTrace(2, 24, pila, nullptr);
  for (USHORT i = 0; i < n; i++) Apunta("    %s", Donde(pila[i]).c_str());
}
static LONG CALLBACK Caida(EXCEPTION_POINTERS *e) {
  static long cuantas;
  const EXCEPTION_RECORD *r = e->ExceptionRecord;
  if (r->ExceptionCode < 0xC0000000 || r->ExceptionCode == 0xE06D7363 || InterlockedIncrement(&cuantas) > 12) return EXCEPTION_CONTINUE_SEARCH;
  Apunta("EXCEPCIÓN 0x%08lX en %s", r->ExceptionCode, Donde(r->ExceptionAddress).c_str());
  Pila();
  return EXCEPTION_CONTINUE_SEARCH;
}
static void Invalido(const wchar_t *, const wchar_t *, const wchar_t *, unsigned, uintptr_t) {
  static long cuantas;
  if (InterlockedIncrement(&cuantas) > 12) return;
  Apunta("argumento inválido en el CRT");
  Pila();
}

// ---------------------------------------------------------------- Probar sin mando

// pruebas.txt, un renglón por pulsación:   <segundos desde que se abrió> <m1 | m2> <botón o palanca> [<ms que dura>]
//   5 m1 a · 6.5 m1 dpdown 300 · 20 m1 rightx+ 4000 · 30 m2 start
// Los botones, con el nombre que les da SDL (a, b, x, y, back, start, leftshoulder, dpup…); las palancas y gatillos, con su
// nombre y su sentido (leftx-, lefty+, righttrigger+). Las pulsa un mando de mentira de SDL, que para el juego es uno más.
struct Pulsa {
  double cuando;
  int mando, boton, eje;
  Sint16 valor;
};
static void Pruebas() {
  static std::vector<Pulsa> cola;
  static size_t va;
  static bool leido;
  static SDL_Joystick *mandos[2];
  if (!leido) {
    leido = true;
    FILE *f = nullptr;
    if (_wfopen_s(&f, (g_datos + L"pruebas.txt").c_str(), L"r") || !f) return;
    char renglon[200], quien[16], que[64];
    while (fgets(renglon, sizeof(renglon), f)) {
      double s = 0;
      int ms = 100;
      if (sscanf_s(renglon, "%lf %15s %63s %d", &s, quien, (unsigned)sizeof(quien), que, (unsigned)sizeof(que), &ms) < 3 || quien[0] != 'm') continue;
      Pulsa p = {s, quien[1] == '2' ? 1 : 0, -1, -1, 0};
      const char signo = que[strlen(que) - 1];
      if (signo == '+' || signo == '-') {
        que[strlen(que) - 1] = 0;
        p.eje = (int)SDL_GetGamepadAxisFromString(que);
        p.valor = signo == '+' ? 32767 : -32767;
      } else {
        p.boton = (int)SDL_GetGamepadButtonFromString(que);
        p.valor = 1;
      }
      if (p.boton < 0 && p.eje < 0) {
        Apunta("pruebas: no entiendo «%s»", que);
        continue;
      }
      cola.push_back(p);
      p.cuando += ms / 1000.0, p.valor = 0;
      cola.push_back(p);
    }
    fclose(f);
    std::stable_sort(cola.begin(), cola.end(), [](const Pulsa &a, const Pulsa &b) { return a.cuando < b.cuando; });
    for (int i = 0; i < 2; i++) {
      if (std::none_of(cola.begin(), cola.end(), [i](const Pulsa &p) { return p.mando == i; })) continue;
      SDL_VirtualJoystickDesc d;
      SDL_INIT_INTERFACE(&d);
      d.type = SDL_JOYSTICK_TYPE_GAMEPAD;
      d.naxes = SDL_GAMEPAD_AXIS_COUNT;
      d.nbuttons = SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1;
      d.name = i ? "Mando de prueba 2" : "Mando de prueba 1";
      mandos[i] = SDL_OpenJoystick(SDL_AttachVirtualJoystick(&d));
      if (!mandos[i]) {
        Apunta("no hay mando de prueba: %s", SDL_GetError());
        cola.clear();
        return;
      }
      for (int e : {SDL_GAMEPAD_AXIS_LEFT_TRIGGER, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER}) SDL_SetJoystickVirtualAxis(mandos[i], e, SDL_JOYSTICK_AXIS_MIN);
    }
    Apunta("pulsaciones de prueba: %u", (unsigned)cola.size() / 2);
  }
  const double s = (GetTickCount64() - g_abierto) / 1000.0;
  for (; va < cola.size() && cola[va].cuando <= s; va++) {
    const Pulsa &p = cola[va];
    const bool gatillo = p.eje >= SDL_GAMEPAD_AXIS_LEFT_TRIGGER;
    if (p.eje >= 0) SDL_SetJoystickVirtualAxis(mandos[p.mando], p.eje, p.valor || !gatillo ? p.valor : SDL_JOYSTICK_AXIS_MIN);
    else SDL_SetJoystickVirtualButton(mandos[p.mando], p.boton, p.valor != 0);
    if (p.valor) {  // apretar y soltar, nunca en la misma imagen: tras un parón no llegaría a verse
      va++;
      break;
    }
  }
}

// ---------------------------------------------------------------- La ventana y la imagen

static bool Ventana(SDL_Window **ventana, SDL_Renderer **dibujo) {
  static SDL_Window *v;
  static SDL_Renderer *d;
  if (!v) {
    if (!SDL_CreateWindowAndRenderer("Top Gear", 1920, 1080, SDL_WINDOW_HIGH_PIXEL_DENSITY, &v, &d)) {
      Apunta("no hay ventana: %s", SDL_GetError());
      return false;
    }
    int ancho = 0, alto = 0;
    SDL_GetCurrentRenderOutputSize(d, &ancho, &alto);
    Apunta("dibuja %s a %d×%d", SDL_GetRendererName(d), ancho, alto);
    SDL_HideCursor();
  }
  // Como recién creada: quien la pide no sabe que la usaba otro
  SDL_SetRenderTarget(d, nullptr);
  SDL_SetRenderLogicalPresentation(d, 0, 0, SDL_LOGICAL_PRESENTATION_DISABLED);
  SDL_SetRenderViewport(d, nullptr);
  SDL_SetRenderClipRect(d, nullptr);
  SDL_SetRenderScale(d, 1, 1);
  SDL_SetRenderDrawBlendMode(d, SDL_BLENDMODE_NONE);
  SDL_SetRenderVSync(d, 0);
  // Los mandos ya estaban conectados: se le anuncian otra vez, y lo que quedara pulsado para el otro no cuenta
  SDL_FlushEvents(SDL_EVENT_KEY_DOWN, SDL_EVENT_GAMEPAD_STEAM_HANDLE_UPDATED);
  int cuantos = 0;
  SDL_JoystickID *cuales = SDL_GetGamepads(&cuantos);
  for (int i = 0; cuales && i < cuantos; i++) {
    SDL_Event e = {};
    e.type = SDL_EVENT_GAMEPAD_ADDED;
    e.gdevice.which = cuales[i];
    SDL_PushEvent(&e);
    Apunta("mando %u: %s", (unsigned)cuales[i], SDL_GetGamepadNameForID(cuales[i]) ? SDL_GetGamepadNameForID(cuales[i]) : "(sin nombre)");
  }
  SDL_free(cuales);
  *ventana = v, *dibujo = d;
  return true;
}

static std::atomic<bool> g_devuelta;  // el rato en la pantalla de inicio no es un tirón: se empieza a contar otra vez

static void Presenta(SDL_Renderer *d) {
  static LARGE_INTEGER frecuencia, antes, desde;
  static unsigned imagenes, largas, renglones;
  static double peor, trabajo, pico;  // lo que se tarda en hacer una imagen, sin contar la espera a la tele
  Pruebas();
  LARGE_INTEGER hecha, ahora;
  QueryPerformanceCounter(&hecha);
  if (!frecuencia.QuadPart) QueryPerformanceFrequency(&frecuencia), antes = desde = hecha;
  SDL_RenderPresent(d);
  QueryPerformanceCounter(&ahora);
  const double k = 1000.0 / frecuencia.QuadPart, ms = (ahora.QuadPart - antes.QuadPart) * k, suyo = (hecha.QuadPart - antes.QuadPart) * k;
  if (g_devuelta.exchange(false)) {
    antes = desde = ahora, imagenes = largas = 0, peor = trabajo = pico = 0;
    return;
  }
  if (ms > 200) Ritmo("un parón de %.0f ms, %.0f de ellos esperando a la pantalla", ms, ms - suyo);
  antes = ahora, imagenes++, largas += ms > 25, peor = ms > peor ? ms : peor, trabajo += suyo, pico = suyo > pico ? suyo : pico;
  const double total = (ahora.QuadPart - desde.QuadPart) * k;
  if (total < 10000) return;
  if (++renglones <= 3000)
    Ritmo("%6.2f imágenes por segundo, la más larga %.0f ms, %u de más de 25 ms; hacer cada una, %.1f ms (%.0f la peor)", imagenes * 1000 / total, peor, largas, trabajo / imagenes, pico);
  desde = ahora, imagenes = largas = 0, peor = trabajo = pico = 0;
}

static int g_pulsadas;

static bool SDLCALL Atento(void *, SDL_Event *e) {
  if (e->type == SDL_EVENT_DID_ENTER_BACKGROUND) Apunta("a la pantalla de inicio");
  else if (e->type == SDL_EVENT_DID_ENTER_FOREGROUND) Apunta("de vuelta"), g_devuelta = true;
  else if (e->type == SDL_EVENT_WINDOW_FOCUS_GAINED) Apunta("con el foco");
  else if (e->type == SDL_EVENT_WINDOW_FOCUS_LOST) Apunta("sin el foco");
  else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && ++g_pulsadas <= 40) Apunta("mando %d, botón %d", (int)e->gbutton.which, e->gbutton.button);
  return true;
}

// ---------------------------------------------------------------- El turno del lanzador y el del juego

// argumentos.txt, con una opción por renglón, se las pasa al juego: --replay y una grabación, --original…
static std::vector<std::string> Argumentos() {
  std::vector<std::string> a;
  FILE *f = nullptr;
  if (_wfopen_s(&f, (g_datos + L"argumentos.txt").c_str(), L"r") || !f) return a;
  char renglon[600];
  while (fgets(renglon, sizeof(renglon), f)) {
    std::string t = renglon;
    while (!t.empty() && (t.back() == '\n' || t.back() == '\r' || t.back() == ' ')) t.pop_back();
    if (!t.empty()) a.push_back(t);
  }
  fclose(f);
  return a;
}

static bool Juega(const std::string &rom, const std::string &dsp) {
  std::vector<std::string> a = {"topgear", rom};
  if (!dsp.empty()) a.push_back("--dsp"), a.push_back(dsp);
  for (const std::string &x : Argumentos()) a.push_back(x);
  std::vector<char *> argv;
  for (std::string &x : a) argv.push_back(x.data());
  argv.push_back(nullptr);
  const HMODULE m = LoadPackagedLibrary(L"topgear.dll", 0);
  const auto juego = m ? (int (*)(int, char **))GetProcAddress(m, "tg_game_main") : nullptr;
  if (!juego) {
    Apunta("no se puede cargar el juego: error %lu", GetLastError());
    return false;
  }
  Apunta("juega: %s", rom.c_str());
  const int r = juego((int)a.size(), argv.data());
  Apunta("vuelve al lanzador (%d)", r);
  FreeLibrary(m);
  return true;
}

// Lo que viene en «iniciales» se copia a LocalState si allí no está: los ajustes de fábrica, que después son del jugador
static void Iniciales() {
  WIN32_FIND_DATAW d;
  const HANDLE h = FindFirstFileExW((g_paquete + L"iniciales\\*").c_str(), FindExInfoBasic, &d, FindExSearchNameMatch, nullptr, 0);
  if (h == INVALID_HANDLE_VALUE) return;
  do {
    if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
    const std::wstring a = g_datos + d.cFileName;
    if (!CopyFileW((g_paquete + L"iniciales\\" + d.cFileName).c_str(), a.c_str(), TRUE)) continue;
    SetFileAttributesW(a.c_str(), FILE_ATTRIBUTE_NORMAL);
    Apunta("de fábrica: %s", Utf8(d.cFileName).c_str());
  } while (FindNextFileW(h, &d));
  FindClose(h);
}

static int SDLCALL Arranca(int, char **) {
  using namespace winrt::Windows;
  g_datos = std::wstring(Storage::ApplicationData::Current().LocalFolder().Path()) + L"\\";
  g_paquete = std::wstring(ApplicationModel::Package::Current().InstalledLocation().Path()) + L"\\";
  for (const wchar_t *n : {L"arranque", L"ritmo", L"salida", L"errores"})
    MoveFileExW((g_datos + n + L".txt").c_str(), (g_datos + n + L"-anterior.txt").c_str(), MOVEFILE_REPLACE_EXISTING);
  const auto v = ApplicationModel::Package::Current().Id().Version();
  const Security::ExchangeActiveSyncProvisioning::EasClientDeviceInformation equipo;
  Apunta("versión %u.%u.%u.%u en %s", v.Major, v.Minor, v.Build, v.Revision, winrt::to_string(equipo.SystemProductName()).c_str());
  AddVectoredExceptionHandler(1, Caida);
  _set_invalid_parameter_handler(Invalido);
  // Cada uno en su archivo: sin esto, el primer mensaje de error cierra el programa
  FILE *f;
  if (!_wfreopen_s(&f, (g_datos + L"salida.txt").c_str(), L"w", stdout)) setvbuf(stdout, nullptr, _IONBF, 0);
  if (!_wfreopen_s(&f, (g_datos + L"errores.txt").c_str(), L"w", stderr)) setvbuf(stderr, nullptr, _IONBF, 0);
  try {
    // La imagen, hasta el borde de la tele
    UI::ViewManagement::ApplicationView::GetForCurrentView().SetDesiredBoundsMode(UI::ViewManagement::ApplicationViewBoundsMode::UseCoreWindow);
  } catch (const winrt::hresult_error &e) {
    Apunta("la vista: 0x%08X", (unsigned)e.code());
  }
  Iniciales();
  SetCurrentDirectoryW(g_datos.c_str());

  SDL_SetHintWithPriority(SDL_HINT_JOYSTICK_WGI, "1", SDL_HINT_OVERRIDE);  // apagado de fábrica: sin él no hay mandos
  SDL_SetHint(SDL_HINT_WINRT_HANDLE_BACK_BUTTON, "1");                     // si no, el botón B puede sacar del juego
  SDL_SetHint(SDL_HINT_RENDER_DRIVER, "direct3d11");
  SDL_AddEventWatch(Atento, nullptr);
  const std::string carpeta = Utf8(g_datos), roms = Utf8(g_paquete) + "roms\\";
  const TgXbox xbox = {carpeta.c_str(), Ventana, Presenta};
  const SDL_PropertiesID p = SDL_GetGlobalProperties();
  SDL_SetPointerProperty(p, TG_XBOX, (void *)&xbox);
  SDL_SetStringProperty(p, TG_PROP_ROMS, roms.c_str());

  int r = 0;
  try {
    for (;;) {
      SDL_ClearProperty(p, TG_PROP_ROM);
      r = tg_launcher_main(0, nullptr);
      const std::string rom = SDL_GetStringProperty(p, TG_PROP_ROM, ""), dsp = SDL_GetStringProperty(p, TG_PROP_DSP, "");
      if (rom.empty()) {
        Apunta("el lanzador terminó sin elegir juego (%d): %s", r, SDL_GetError());
        break;
      }
      if (!Juega(rom, dsp)) break;
    }
  } catch (const std::exception &e) {
    Apunta("excepción sin recoger: %s", e.what());
  } catch (const winrt::hresult_error &e) {
    Apunta("excepción sin recoger: 0x%08X", (unsigned)e.code());
  }
  return r;
}

int CALLBACK WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
  winrt::init_apartment();
  return SDL_RunApp(0, nullptr, Arranca, nullptr);
}
