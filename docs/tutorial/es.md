# 3DS KOR Feature Unlock

[한국어](ko.md) · [English](en.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · **Español** · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

Las 3DS coreanas salieron a la venta sin temas, insignias, ID de Nintendo Network ni Miiverse. Esta aplicación activa estas funciones, en coreano, directamente en la consola.

![Turn everything on](../images/main-en.png) ![Done](../images/done-en.png)

- **Temas e insignias** en el menú HOME
- **Ajustes del ID de Nintendo Network** en la Configuración de la consola
- **Miiverse** en el menú HOME, con la opción de dibujar. Se conecta a Pretendo Network, una red gestionada por fans, no a Nintendo
- No hace falta un PC. La aplicación lo crea todo a partir de los archivos de tu propia consola y descarga del servidor oficial de actualizaciones de Nintendo las aplicaciones del sistema que faltan
- Puedes activar y desactivar cada función por separado, o quitar todos los parches con un solo botón

## 1. Qué necesitas

- Una 3DS o 2DS **coreana**. La aplicación no modifica consolas de otras regiones
- **Luma3DS 13 o posterior** (custom firmware). Si aún no lo tienes, sigue primero [3ds.hacks.guide](https://3ds.hacks.guide/)
- **GodMode9** en `luma/payloads`. Ya lo tienes si seguiste [3ds.hacks.guide](https://3ds.hacks.guide/)
- La última versión del sistema (11.16.0-42K)
- 24 MB libres en la tarjeta SD
- Para NNID y Miiverse, además: Wi-Fi, unos 36 MB libres en la memoria de la consola, [Nimbus](https://github.com/PretendoNetwork/nimbus/releases) y una cuenta de Pretendo

## 2. Quita primero otros mods del menú HOME

**¿Usas [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) u otro parche de temas para consolas coreanas? Quítalo antes de empezar.** Los dos usan la misma carpeta, `luma/titles/000400300000A902`. Si se usan juntos, entran en conflicto y el menú HOME podría dejar de arrancar.

1. Abre [How to uninstall ?](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-) en la página de ese proyecto.
2. Método habitual: borra la carpeta que copiaste, `luma/titles/000400300000A902`.
3. Si alguna vez lo instalaste como CIA, sigue la parte sobre CIA de esa página. En ese caso, solo un script de GodMode9 puede restaurar el menú HOME original.

Si se te olvida, la aplicación detecta los otros archivos y te avisa. Si continúas, los mueve a `3ds/kor-feature-unlock/backup` y desactiva ese mod. Con **Remove all patches**, el mod vuelve a su sitio.

![Quita primero otros mods del menú HOME](../images/warning-en.png)

## 3. Copia la aplicación y configura Luma3DS

1. Apaga la consola e inserta la tarjeta SD en el PC. Descarga `3ds-kor-feature-unlock-v1.4.zip` de la página Releases, descomprímelo y copia las carpetas `3ds` y `gm9` a la raíz de la tarjeta SD.
2. Vuelve a insertar la tarjeta SD en la consola. **Mantén pulsado SELECT** mientras la enciendes.
3. En el menú de Luma3DS, activa **Enable game patching** y **Enable loading external FIRMs and modules** y pulsa START para guardar.

## 4. La primera vez: aplicaciones del sistema y luego GodMode9

En una consola real, las aplicaciones no pueden leer los archivos de otras aplicaciones del sistema, como el menú HOME. Por eso, GodMode9 los copia una vez en la tarjeta SD. Hasta entonces, la aplicación solo muestra los botones de esta sección. Si sigues estos pasos en orden, solo tendrás que usar GodMode9 una vez.

![Step 1: Get the system apps](../images/prep-en.png)

1. Abre el Homebrew Launcher e inicia **3DS KOR Feature Unlock**. Para NNID y Miiverse, toca **Step 1: Get the system apps** y luego **Continue**: la aplicación descarga del servidor de Nintendo hasta 32 MB de aplicaciones del sistema y las instala (hace falta Wi-Fi). Si solo quieres temas e insignias, puedes saltarte este paso.
2. Cierra la aplicación. Apaga la consola. **Mantén pulsado START** mientras la enciendes y elige **GodMode9** en el menú de Luma3DS.
3. Pulsa el **botón HOME**, elige **Scripts...** y luego **kor-feature-unlock**. Confirma con A.
4. Si GodMode9 pide permiso para escribir en la tarjeta SD, pulsa los botones que muestra. El script nunca necesita permiso para escribir en la memoria de la consola (SysNAND): si te lo pide, cancela.
5. Cuando aparezca **Done.**, pulsa A. Pulsa otra vez el botón HOME y elige **Poweroff system**.
6. Enciende la consola y abre la aplicación. Ahora aparecen los botones de las secciones 5 y 6.

![La primera vez: aplicaciones del sistema y luego GodMode9](../images/gm9-en.png)

El script solo lee la memoria de la consola. Guarda unos 7 MB de copias en `3ds/kor-feature-unlock/source`, en la tarjeta SD. Antes de usar cada copia, la aplicación comprueba que coincide con el original.

Si te has saltado la descarga de las aplicaciones del sistema y activas NNID y Miiverse más adelante, la aplicación las instalará en ese momento y te pedirá que ejecutes el script otra vez. Si actualizas el sistema, vuelve a ejecutar el script. 

La aplicación y el script solo funcionan con el firmware coreano. Si usas una EmuNAND, abre la aplicación allí una vez antes de ejecutar el script; así el script copiará los archivos desde la EmuNAND. Una consola cambiada a la región coreana también debería funcionar. La SysNAND y la EmuNAND comparten la carpeta `luma`. Para NNID y Miiverse, mantén también la SysNAND en la última versión del sistema: una más antigua podría no arrancar con estos parches. La Configuración de la consola de EE. UU. no se instala: la aplicación solo la guarda como archivo en la tarjeta SD para usar su banner y borra ese archivo después de la copia.

## 5. Temas e insignias

1. Abre el Homebrew Launcher e inicia **3DS KOR Feature Unlock**.
2. Toca **Themes: Turn on** y luego **Continue**. Tarda unos segundos. Para las insignias, haz lo mismo con **Badges: Turn on**.
3. Toca **Restart the console**.
4. Abre la configuración del menú HOME (el botón de arriba a la izquierda). Ahora aparece el menú de temas.

La tienda de temas de Nintendo está cerrada. Instala tus propios temas con [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS/releases) y tus propias insignias con [GYTB](https://github.com/MechanicalDragon0687/GYTB/releases). Para usar GYTB hace falta tener vinculado un ID de Nintendo Network.

## 6. Todo, con NNID y Miiverse

> **En una consola coreana no se puede crear un ID nuevo.** Lo probamos en una consola real y dio los errores 022-5432 y 022-2402. Crea la cuenta en el sitio web [pretendo.network](https://pretendo.network/account/register) y, en la consola, limítate a vincularla.

1. Crea una cuenta de Pretendo en [pretendo.network](https://pretendo.network/account/register). Hazlo tú y no des tu contraseña a nadie.
2. Instala [Nimbus](https://github.com/PretendoNetwork/nimbus/releases), ábrelo una vez, elige **Pretendo** y deja que termine.
3. Inicia **3DS KOR Feature Unlock**, toca **Turn everything on** y luego **Continue**.
4. Espera. Tarda unos minutos. No apagues la consola.
5. Toca **Restart the console**.
6. Abre la Configuración de la consola, toca el botón del ID de Nintendo Network, elige `만들어 둔 ID 등록` (vincular un ID existente) e introduce los datos de tu cuenta.
7. Abre Miiverse desde su icono verde del menú HOME.

**Si aparece el error 022-5432 al vincular la cuenta o al abrir Miiverse,** prueba esto: cambia a **Nintendo** en Nimbus y abre una vez Nintendo eShop. No importa si la eShop muestra un error. Después vuelve a **Pretendo** en Nimbus e inicia sesión de nuevo. A un usuario le funcionó.

El acuerdo de usuario que aparece durante la configuración lo envía el servidor de Pretendo. Está disponible en English, Español y Français, pero todavía no en coreano. Si después de actualizar Nimbus la aplicación indica que hay que volver a activar NNID y Miiverse, toca **Turn everything on** otra vez. Para activar solo NNID y Miiverse, toca **NNID and Miiverse: Turn on** en lugar de **Turn everything on**.

## 7. Desactivar funciones o quitar todos los parches

Cuando una función está activada, su botón muestra **Turn off**. Tócalo, toca **Continue** y reinicia la consola: solo se desactivará esa función. **Remove all patches** lo desactiva todo y devuelve tus archivos anteriores a su sitio. Las aplicaciones del sistema descargadas del servidor de Nintendo se quedan en la consola. No aparecen en ningún sitio y no causan ningún problema.

Si desactivas las insignias y el NNID de la consola no es el mismo con el que se obtuvieron, el menú HOME retirará todas las insignias colocadas. Si quieres conservar su distribución, haz antes una copia de seguridad del ExtData `14D1` con Checkpoint.

## 8. Si algo va mal

**El menú HOME no arranca**  
Apaga la consola. Enciéndela manteniendo pulsado SELECT, desactiva Enable game patching y pulsa START. El menú HOME arrancará sin modificaciones. Después, usa Remove all patches en la aplicación.

**La consola ni siquiera llega al menú HOME**  
Inserta la tarjeta SD en un PC y borra `luma/sysmodules/0004013000008002.ips`.

**Todo está activado, pero nada ha cambiado**  
Comprueba los dos ajustes de Luma3DS. La aplicación muestra en la pantalla superior si están activados.

**La aplicación dice que el menú HOME no es el original**  
Se instaló un menú HOME personalizado como CIA. Quítalo primero (consulta la sección 2).

**La aplicación dice que un archivo copiado no es el original**  
Vuelve a ejecutar el script de GodMode9 (sección 4). Si el mensaje persiste, es que se ha sustituido una aplicación del sistema de la consola, por ejemplo por un menú HOME personalizado instalado como CIA. Consulta la sección 2.

**La aplicación dice que la fuente coreana no es la original**  
Se instaló otra fuente encima de la fuente coreana de la consola, por ejemplo una combinada de coreano y japonés. **Keep the current font** crea las letras para las páginas web con la fuente que hay y no toca la memoria de la consola. **Restore the original font** descarga la fuente de Nintendo de su servidor de actualizaciones y la instala en su lugar (requiere Wi-Fi, función de prueba). Antes haz una copia de la NAND y carga la consola; después, reiníciala. Si la aplicación dice que no se debe apagar, deja la consola encendida y pulsa el botón para instalar la fuente otra vez.

**La aplicación dice que ha descargado la fuente coreana original**  
La fuente coreana de la consola fue sustituida o no se puede leer. La aplicación guarda la original, del servidor de Nintendo, en la tarjeta SD. La fuente de la consola no se cambia. Ejecuta otra vez el script de GodMode9 (sección 4) y vuelve a tocar el mismo botón en la aplicación.

**GodMode9 muestra Not found in this console**  
Abre primero la aplicación y toca **NNID and Miiverse: Turn on**: así se instalan las aplicaciones del sistema que faltan. Después, vuelve a ejecutar el script.

**La descarga falla**  
Comprueba la conexión Wi-Fi y el espacio libre, y vuelve a tocar Turn everything on. La descarga continúa con lo que falta.

## 9. Consolas probadas

Las pruebas en consolas reales se hicieron solo con:

| Consola | Versión del sistema | Luma3DS | Qué se probó |
|---|---|---|---|
| 3DS antigua (Corea) | 11.16.0-42K | 13.5 | **Esta misma aplicación**, con el paso de copia de GodMode9 y Turn everything on: temas, insignias, configuración de NNID con un ID ya existente y Miiverse con dibujos. También se probó activar y desactivar cada función con su propio botón y Remove all patches. El uso de una EmuNAND no se ha probado en una consola real |

**No se ha probado nada más en una consola real.** Las demás regiones, modelos y versiones, como mucho, se han probado en un emulador o mediante simulación. Haz antes una copia de seguridad de la tarjeta SD y cuéntanos qué tal te ha ido abriendo una issue. La reparación automática añadida en la versión 1.1 solo se ha probado en un PC, no en una consola.
