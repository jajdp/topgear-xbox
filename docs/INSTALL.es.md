# Compilarlo e instalarlo

*(English: [INSTALL.md](INSTALL.md))*

De una carpeta vacía al juego en la consola. Se siguió así, con las órdenes de esta página, antes de publicarla. Los pasos 2, 3 y 6
tardan un par de minutos, y descargan unos 20 MB.

## 1. Lo que necesita el PC

| | |
|---|---|
| **Windows** | 10 u 11, de 64 bits, y unos 500 MB libres en la unidad donde se compila, además de lo que ocupa Visual Studio |
| **[Git](https://git-scm.com/downloads/win)** | Cualquier versión reciente |
| **[Visual Studio 2022](https://visualstudio.microsoft.com/vs/older-downloads/)** | Basta el Community, que es gratis. En su instalador: la carga de trabajo **Desarrollo para el escritorio con C++** (*Desktop development with C++*) y, en **Componentes individuales**, estos dos, que su buscador encuentra por el nombre: **Universal Windows Platform tools** (`Microsoft.VisualStudio.ComponentGroup.UWP.Support`) y **C++ Clang Compiler for Windows** (`Microsoft.VisualStudio.Component.VC.Llvm.Clang`) |
| **Tus propias ROM** | *Top Gear*, *Top Gear 2* y *Top Gear 3000* de Super Nintendo, las americanas: las que tengas, porque con una basta. De ellas salen los dibujos, los circuitos y la música. [Cuáles valen](DEPENDENCIES.es.md#las-rom-que-admite) |

Si falta algo, los guiones se paran enseguida y dicen qué.

**Todas las órdenes de esta página van en el mismo sitio:**

> **Dónde se escribe:** en **PowerShell** —pulsa la tecla **Windows**, escribe `powershell` y pulsa **Enter**—, en una
> ventana **normal**, no «como administrador». Desde la carpeta que se crea para esto, `C:\tg`.

## 2. Bajarlo todo

> **Dónde se escribe:** en **PowerShell** —pulsa la tecla **Windows**, escribe `powershell` y pulsa **Enter**—, en una
> ventana **normal**, no «como administrador». Estas líneas crean la carpeta, `C:\tg`, y entran en ella.

```powershell
mkdir C:\tg
cd C:\tg
git clone https://github.com/jajdp/topgear-xbox
powershell -ExecutionPolicy Bypass -File topgear-xbox\tools\preparar.ps1
```

La carpeta puede ser otra, siempre que su ruta sea corta y **no lleve espacios, eñes ni acentos**.

`preparar.ps1` trae el código del juego y SDL3 para la consola, y les pone nuestros cambios.

**Ha ido bien si** termina con una línea verde, `todo listo en C:\tg`. Si se corta a medias, vuelve a ejecutarlo: lo que ya está se
queda como está.

## 3. Compilar el juego

> **Dónde se escribe:** en **PowerShell** —pulsa la tecla **Windows**, escribe `powershell` y pulsa **Enter**—, en una
> ventana **normal**, no «como administrador». Desde `C:\tg` (escribe antes `cd C:\tg`).

```powershell
powershell -ExecutionPolicy Bypass -File topgear-xbox\tools\compilar.ps1
```

**Ha ido bien si** la última línea empieza por `listo: C:\tg\compilado`.

## 4. Tus ROM

Abre la carpeta `C:\tg\roms`, que el paso 2 dejó vacía, y copia en ella tus ROM: una, dos o las tres. Tienen que acabar en `.sfc` o
`.smc`. El resto del nombre da igual, porque se reconocen por lo que llevan dentro.

También puedes dejarla vacía y [copiarlas después a la consola](#copiar-las-rom-después).

## 5. El certificado

Una consola solo instala paquetes firmados, y la firma es tuya. **Una vez y nunca más**, crea un certificado:

> **Dónde se escribe:** en **PowerShell** —pulsa la tecla **Windows**, escribe `powershell` y pulsa **Enter**—, en una
> ventana **normal**, no «como administrador». Desde cualquier carpeta.

```powershell
New-SelfSignedCertificate -Type Custom -Subject 'CN=My Xbox packages' -FriendlyName 'My Xbox packages' `
    -KeyUsage DigitalSignature -CertStoreLocation 'Cert:\CurrentUser\My' -NotAfter (Get-Date).AddYears(5) `
    -TextExtension @('2.5.29.37={text}1.3.6.1.5.5.7.3.3', '2.5.29.19={text}')
```

Se queda en tu usuario de Windows, y la consola no necesita una copia.

## 6. El paquete

> **Dónde se escribe:** en **PowerShell** —pulsa la tecla **Windows**, escribe `powershell` y pulsa **Enter**—, en una
> ventana **normal**, no «como administrador». Desde `C:\tg` (escribe antes `cd C:\tg`).

```powershell
powershell -ExecutionPolicy Bypass -File topgear-xbox\tools\empaquetar.ps1 -Version 1.0.0.0
```

**Ha ido bien si** dice qué juegos lleva, `con Top Gear, Top Gear 2`, y termina con
`listo: C:\tg\paquetes\TopGearXbox_1.0.0.0_x64.msix`. Al lado deja `Microsoft.VCLibs.x64.14.00.appx`, las bibliotecas de C++ de
Microsoft, que la consola pide. Si ya tenías otros certificados tuyos, se para y los enumera: elige uno con
`-Certificado 'CN=My Xbox packages'`.

⚠ Ese paquete lleva dentro tus ROM: es para tus consolas, no para compartirlo.

El paquete sale con unas imágenes sencillas: las letras TG sobre un fondo azul oscuro. Para poner las tuyas, mira
[ASSETS.es.md](ASSETS.es.md).

## 7. Instalarlo

La consola tiene que estar en **modo desarrollador** ([cómo se activa](https://learn.microsoft.com/es-es/windows/uwp/xbox-apps/devkit-activation)),
**con un perfil iniciado** y con su portal encendido: en **Dev Home**, pestaña **Home**, **Remote Access Settings**, marca
**Enable Xbox Device Portal** y pon un usuario y una contraseña. La dirección la enseña ahí el propio Dev Home.

1. En el PC, abre esa dirección en un navegador: `https://`, los números de la consola y `:11443` al final. El navegador avisa de
   que el sitio no es de confianza, porque el certificado es de la propia consola: sigue adelante y escribe ese usuario y esa
   contraseña.
2. En **Home**, dentro de **My games & apps**, pulsa **Add**.
3. Elige `C:\tg\paquetes\TopGearXbox_1.0.0.0_x64.msix` y pulsa **Next**.
4. Como dependencia, elige `C:\tg\paquetes\Microsoft.VCLibs.x64.14.00.appx`, y pulsa **Start**.

**Ha ido bien si** **Top Gear** aparece en esa lista. Si la consola dice que no hay sitio, mira
[ese apartado](#si-la-consola-dice-que-no-hay-sitio).

## 8. Jugar

Se abre en el lanzador, con una página para cada juego: **LB** y **RB** pasan de una a otra, **Menú** empieza el de la página en la que
estás, e **Y** cambia el idioma entre inglés, portugués y español.

| Qué | Mando de Xbox |
|---|---|
| Girar | La cruceta o la palanca izquierda |
| Acelerar | **Y** |
| Frenar | **X** |
| Nitro | **B** |
| Bajar y subir de marcha. *Top Gear 3000* no tiene marchas: ahí cambian de arma | **LB** y **RB** |
| Pausa, y aceptar en los menús de *Top Gear* y de *Top Gear 2* | **Menú** |
| Aceptar en los menús de *Top Gear 3000* | **A** |
| Las opciones, mientras juegas | **Vista** |
| Avance rápido, para los menús y las esperas | Mantener la palanca derecha a la derecha |
| Contador de imágenes | Pulsar la palanca derecha. Empieza encendido, arriba |
| El SELECT de la Super Nintendo | Pulsar la palanca izquierda |

- **Para empezar *Top Gear 3000*:** en su portada, **CHAMPIONSHIP**, **1 PLAYER FULL** y **RACE**. Después de la pista sale la tienda, con las
  piezas del coche: **EXIT**, abajo del todo, te lleva a la carrera. Su presentación dura casi un minuto y no se puede saltar: pásala con el avance
  rápido.
- **Para acelerar con la A** en *Top Gear*: **OPTIONS**, **1 PLAYER** y, después del nombre y las marchas, en **CONTROL METHOD**, elige
  **TYPE D**. En *Top Gear 3000*, antes de correr: en **CONTROL**, sube hasta **Accelerate**, pulsa la **A** y sal con **EXIT**.
  Los juegos vienen como eran: cada botón está donde estaba en el mando de Super Nintendo, y allí se aceleraba con el de arriba.
- **Dos jugadores:** en *Top Gear*, en **OPTIONS**, izquierda y derecha cambian **1 PLAYER** por **2 PLAYERS**. En *Top Gear 2* es lo mismo con
  **1P GAME**, en la portada. En *Top Gear 3000*, **CHAMPIONSHIP** y **2 PLAYERS**. El jugador 1 es quien pulsó en el lanzador, y el 2, el siguiente
  que pulse un botón.
- **Con un jugador, *Top Gear* parte la pantalla en dos**, con tu rival abajo, como en el cartucho. Para tenerla entera: **1J a pantalla
  completa** en el lanzador, o **Vista completa** en las opciones que abre el botón **Vista**.
- **Los avances se guardan solos.** En *Top Gear*, los países a los que has llegado salen con su bandera y no piden contraseña. En
  *Top Gear 2*, **CONTINUE GAME** ya trae escrita la última: se acepta con **A**. En *Top Gear 3000* pasa lo mismo con **PASSWORD**, dentro de
  **CHAMPIONSHIP**: se acepta con **A** y se sigue con **RACE**, con tu dinero y tus piezas.
- **Salir con el botón Xbox:** el juego se para, y al volver sigue ahí. Si entretanto lo cierra la consola, se empieza por el lanzador, con
  tus avances, tus tiempos y tus ajustes, y sin la carrera que estabas corriendo.
- **B no cierra el lanzador.** Se sale con el botón Xbox.

## 9. Actualizarlo o quitarlo

**Un paquete nuevo**, con otra ROM, con otras imágenes o porque esta receta ha cambiado: `git -C topgear-xbox pull`, y después otra vez los
pasos 2 (solo su última línea), 3 y 6, subiendo la versión cada vez: la consola no admite un paquete distinto con el mismo número, ni uno
más bajo. Cierra el juego e instálalo encima, como en el paso 7: los avances y los ajustes se quedan.

**Quitarlo de la consola**: en Dev Home, sobre el juego, el botón **Vista** y **Uninstall**. ⚠ Se lleva **tus avances**: están en
`LocalState`, y el **File explorer** del portal deja bajarlos antes, archivo por archivo.

**Del PC**: borra `C:\tg`. Y el certificado, si no lo quieres para nada más: en `certmgr.msc`, dentro de **Personal**, y la copia que
Windows deja en **Entidades de certificación intermedias**.

## Copiar las ROM después

Si el paquete fue sin ROM, o encuentras otra más tarde, no hace falta volver a hacerlo:

1. **Abre el juego una vez** en la consola: hasta entonces, la carpeta donde van no existe.
2. En el portal: **File explorer** → **LocalAppData** → la carpeta que empieza por `TopGearXbox` → `LocalState`. Súbelas ahí.
3. En el lanzador, en la página de ese juego, pulsa **X** (**Buscar otra vez**).

## Si la consola dice que no hay sitio

La primera instalación de un programa pasa por una zona de la consola de solo 5 GB, que comparten todos los que instales. Si está casi
llena contesta `There is not enough space on the disk` (`0x80070070`), aunque quede sitio de sobra en el resto. Las actualizaciones
van a otro lado. Así que se instala primero un paquete mínimo, la **semilla**, y después el de verdad, que ya es una actualización:

> **Dónde se escribe:** en **PowerShell** —pulsa la tecla **Windows**, escribe `powershell` y pulsa **Enter**—, en una
> ventana **normal**, no «como administrador». Desde `C:\tg` (escribe antes `cd C:\tg`).

```powershell
powershell -ExecutionPolicy Bypass -File topgear-xbox\tools\empaquetar.ps1 -Version 0.9.0.0 -Semilla
```

Instala `C:\tg\paquetes\TopGearXbox_0.9.0.0_x64-semilla.msix` como en el paso 7, no lo abras, y repite el paso 7 con el paquete de verdad.

## Cuando algo sale mal

| Lo que ves | Lo que es |
|---|---|
| `A Visual Studio 2022 le falta: …` | Ese componente no está instalado: añádelo con el instalador de Visual Studio |
| `La carpeta … lleva espacios, eñes o acentos` | Usa otra carpeta, como `C:\tg` |
| Falla un paso que empieza por `preparar-` | No hay conexión, o se ha cortado. Vuelve a ejecutarlo |
| `… no es ninguna de las tres que admite el juego` | Esa ROM no es la americana, o está modificada: [cuáles valen](DEPENDENCIES.es.md#las-rom-que-admite) |
| En la consola, `Falta la ROM de este juego` | El paquete no la llevaba: [cópiala](#copiar-las-rom-después), o ponla en `C:\tg\roms` y repite los pasos 6 y 7 con una versión más alta |
| La consola rechaza el paquete, o lo instala y sigue siendo el de antes | La versión no ha subido: el paso 6 con un `-Version` más alto |
| El juego está instalado, y al abrirlo no hace nada | No hay ningún perfil iniciado en la consola: pasa después de cada reinicio |
| En una carrera, la **A** no hace nada | Se acelera con la **Y**: el [paso 8](#8-jugar) dice cómo cambiarlo |
| En los menús de *Top Gear 3000*, **Menú** no hace nada | Ahí se acepta con la **A** |

Lo que el juego cuenta de sí mismo está en `LocalState\arranque.txt`, y lo de la vez anterior, en `arranque-anterior.txt`.
