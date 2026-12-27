[English](../../README.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · **Español** · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

# 3DS KOR Feature Unlock

Las 3DS coreanas salieron a la venta sin temas, insignias, ID de Nintendo Network ni Miiverse. Esta aplicación activa estas funciones, en coreano, directamente en la consola.

**[Guía paso a paso](../tutorial/es.md)**: instalación y uso, con imágenes. La aplicación está en coreano y en inglés.

| Página principal | Listo |
|---|---|
| ![Main page](../images/main-en.png) | ![Done](../images/done-en.png) |

Capturas hechas en una 3DS coreana real. El ID y el apodo están tapados:

| Miiverse en el menú HOME | Ajustes de temas e insignias | Inicio de Miiverse |
|---|---|---|
| ![Miiverse in the HOME Menu](../images/real-home.png) | ![Themes and badges](../images/real-home-settings.png) | ![Miiverse](../images/real-miiverse.png) |
| **Botón NNID en la Configuración de la consola** | **Ajustes de NNID** | **Comunidades de Miiverse** |
| ![System Settings](../images/real-settings.png) | ![NNID settings](../images/real-nnid.png) | ![Miiverse communities](../images/real-miiverse-communities.png) |

> [!IMPORTANT]
> **Quita primero [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) y cualquier otro mod del menú HOME o parche de temas.** Usan la misma carpeta (`luma/titles/000400300000A902`), así que entran en conflicto y el menú HOME podría dejar de arrancar. Sigue [las instrucciones de desinstalación de ese proyecto](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-), también si alguna vez lo instalaste como CIA.

> [!IMPORTANT]
> **En una consola coreana no se puede crear un ID nuevo.** En nuestra consola dio los errores 022-5432 y 022-2402. Crea primero una cuenta de Pretendo en [pretendo.network](https://pretendo.network/account/register) y después vincúlala en la consola.

> [!NOTE]
> **Al principio hay que usar GodMode9, una sola vez.** En una consola real, las aplicaciones no pueden leer los archivos de otras aplicaciones del sistema, como el menú HOME. Por eso la aplicación empieza con dos pasos: **Step 1: Get the system apps** (para NNID y Miiverse) y **Step 2: GodMode9**, que muestra cómo copiar los archivos con el script incluido. El script solo lee la memoria de la consola y escribe las copias en la tarjeta SD. En este orden, GodMode9 solo hace falta una vez. Consulta la sección 4 de la guía.

## Qué hace

- **Temas e insignias** en el menú HOME
- **Ajustes del ID de Nintendo Network** dentro de la Configuración de la consola
- **Miiverse** en el menú HOME, con dibujos. Se conecta a [Pretendo Network](https://pretendo.network), gestionada por fans, y no a Nintendo
- Todo se crea en tu consola a partir de sus propios archivos, que se copian una sola vez con GodMode9. Las aplicaciones del sistema que faltan vienen directamente del servidor oficial de actualizaciones de Nintendo
- Cada función tiene su propio botón para activarla y desactivarla: **Themes**, **Badges**, **NNID and Miiverse**. **Turn everything on** activa las tres
- **Remove all patches** quita todos los parches con un solo botón. Si otro mod estorbaba, se guarda en una carpeta de copia de seguridad y en ese momento vuelve a su sitio

## Instalación en resumen

1. Necesitas una consola **coreana** con el firmware coreano 11.16.0-42K, [Luma3DS](https://github.com/LumaTeam/Luma3DS) 13 o posterior y [GodMode9](https://github.com/d0k3/GodMode9) 2.1.1 o posterior. (SysNAND o una EmuNAND de Luma3DS: la aplicación y el script de GodMode9 usan la NAND en la que se inició la aplicación por última vez y se detienen con cualquier otro firmware. Una consola cambiada a la región coreana también debería funcionar.)
2. Quita los demás mods del menú HOME (ver más arriba).
3. Descarga el zip desde **Releases** y copia `3ds` y `gm9` en la raíz de la tarjeta SD.
4. Enciende la consola manteniendo pulsado SELECT, activa **Enable game patching** y **Enable loading external FIRMs and modules** y pulsa START.
5. Para NNID y Miiverse: crea una cuenta de Pretendo en el sitio web, instala [Nimbus](https://github.com/PretendoNetwork/nimbus) e inícialo una vez.
6. Abre **3DS KOR Feature Unlock** desde el Homebrew Launcher. Para NNID y Miiverse, toca **Step 1: Get the system apps**: la aplicación descarga hasta 32 MB del servidor de actualizaciones de Nintendo (incluida la Configuración de la consola de EE. UU., que solo se guarda como archivo en la tarjeta SD por su banner de la pantalla superior con el botón de NNID: nunca se instala y el archivo se borra después de la copia). Si solo quieres temas e insignias, sáltate este paso.
7. Copia una vez los archivos de la consola: enciéndela manteniendo pulsado START, elige GodMode9, pulsa HOME y luego **Scripts...** › **kor-feature-unlock**. Apaga la consola.
8. Vuelve a abrir la aplicación y elige **Turn everything on**, o activa funciones sueltas con los botones **Themes: Turn on**, **Badges: Turn on** y **NNID and Miiverse: Turn on**. Después reinicia la consola.

## Qué cambia

| Dónde | Qué | Después de **Remove all patches** |
|---|---|---|
| Tarjeta SD, `luma/` | parches y textos en coreano para el menú HOME, la Configuración de la consola y Miiverse | se quitan y tus archivos anteriores vuelven a su sitio |
| Tarjeta SD, `3ds/kor-feature-unlock/source` | copias de los archivos de la propia consola, hechas por el script de GodMode9 | se quedan. Puedes borrar la carpeta si quieres |
| Memoria de la consola (NAND), solo con NNID y Miiverse | hasta siete pequeñas aplicaciones del sistema de la consola de EE. UU., sin modificar y firmadas por Nintendo | se quedan. No aparecen en ningún sitio ni causan problemas |

Si el menú HOME no arranca: enciende la consola manteniendo pulsado SELECT, desactiva **Enable game patching** y pulsa START. Si la consola ni siquiera llega al menú HOME, borra `luma/sysmodules/0004013000008002.ips` en un PC.

## Consolas probadas

| Consola | Versión del sistema | Luma3DS | Qué se probó |
|---|---|---|---|
| 3DS antigua (Corea) | 11.16.0-42K | 13.5 | **Esta misma aplicación** en la SysNAND: Step 1, el paso de copia en GodMode9 2.1.1 y **Turn everything on**; temas, insignias, configuración de NNID con un ID ya existente y Miiverse con dibujos (con Nimbus 2.2.0 y GYTB 1.0). También se probó activar y desactivar cada función con su propio botón y **Remove all patches** |

Los textos de la aplicación se revisaron después de estas pruebas. Los textos nuevos solo se han comprobado en un emulador.

**No se ha probado nada más en una consola real.** Esto incluye:

- una EmuNAND, una consola cambiada a la región coreana y que la aplicación se detenga con un firmware que no sea coreano. Para estos tres casos solo se ejecutó el script de GodMode9, en una simulación en un PC
- los modelos New 3DS y 2DS, y otras versiones del sistema o de Luma3DS
- publicar en Miiverse desde dentro de un juego

Haz una copia de seguridad de la tarjeta SD y, si puedes, también de la NAND. Si la pruebas, abre una issue y cuéntanos qué tal te ha ido.

## Sin archivos de Nintendo

Ni este repositorio ni la descarga contienen programas, imágenes o fuentes de Nintendo. (Las capturas solo muestran cómo se ve en una consola). `data/kit.bin` contiene nuestros textos en coreano, nuestros cambios de código y una lista de las partes que hay que copiar de los archivos de la propia consola. Cada archivo original se comprueba antes de usarlo y cada resultado, después. No compartas los archivos que crea la aplicación ni las copias de `3ds/kor-feature-unlock/source`, y no los adjuntes a ninguna issue.

## Cómo funciona

Por qué estas funciones están ocultas en las consolas coreanas, qué cambia cada parche y cómo se crean los archivos sin incluir ninguno de Nintendo.

**[Leer cómo funciona](../how-it-works/es.md)**

## Para desarrolladores

Consulta [docs/BUILD.md](../BUILD.md) (en inglés).

| Carpeta | Contenido |
|---|---|
| `source/` | la aplicación |
| `data/` | las reglas para crear los archivos, con los textos en coreano |
| `gm9/` | el script de GodMode9 que copia los archivos de la consola, creado con `tools/make_gm9.py` |
| `tools/` | crea las reglas y prepara el paquete que se publica |
| `tests/` | pruebas que se ejecutan en un PC |

## Licencia

[MIT License](../../LICENSE). Las bibliotecas tienen sus propias licencias: [THIRD_PARTY.md](../../THIRD_PARTY.md).

Este es un proyecto de fans no oficial. No está hecho ni respaldado por Nintendo ni por Pretendo. Nintendo 3DS y Miiverse son marcas de Nintendo. Úsalo bajo tu propia responsabilidad y guarda una copia de seguridad.
