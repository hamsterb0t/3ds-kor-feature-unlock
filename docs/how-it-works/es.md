# Cómo funciona 3DS KOR Feature Unlock

[English](en.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · **Español** · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

Esta página explica qué cambia realmente la aplicación y por qué hace falta cada cambio. No necesitas leerla para usar la aplicación. Para eso está la [guía](../tutorial/es.md).

Términos que se usan aquí:

- **ID de título**: el número de un programa de la consola. El del menú HOME coreano es `000400300000A902`.
- **RomFS**: los archivos de datos de un programa, como textos, imágenes y diseños de pantalla.
- Las **direcciones**, como `0x00280BDC`, son lugares del código del programa (`code.bin`) tal como está en la memoria, donde empieza en `0x00100000`. En un archivo de parche (`code.ips`), el mismo lugar tiene esa dirección menos `0x100000`.

## 1. La idea en pocas palabras

El firmware coreano se hizo a partir del mismo código fuente que los demás. La mayor parte del código y las pantallas de los temas, las insignias, el ID de Nintendo Network (NNID) y Miiverse siguen dentro. Están desactivados de tres maneras:

1. **Una comprobación de la región.** El número de región de Corea es el 5. El código dice «si la región es 5, oculta este botón».
2. **Textos vacíos.** Los archivos de texto coreanos tienen las entradas de estas funciones, pero no hay nada escrito en ellas.
3. **Aplicaciones del sistema que faltan.** Los ajustes del NNID y Miiverse son programas aparte que nunca se publicaron para Corea.

Por tanto, la aplicación no añade funciones nuevas. Invierte las comprobaciones, rellena los textos vacíos e instala los programas que faltan.

## 2. Cómo se cambia un programa sin escribir en él

El menú HOME y la Configuración de la consola que están en la memoria de la consola (NAND) **no se modifican nunca**. [Luma3DS](https://github.com/LumaTeam/Luma3DS) aplica los cambios cada vez que se carga un programa:

| Archivo en la tarjeta SD | Qué hace Luma3DS con él | Ajuste de Luma3DS |
|---|---|---|
| `luma/titles/<ID de título>/code.ips` | cambia unos pocos bytes del código en la memoria | Enable game patching |
| `luma/titles/<ID de título>/romfs/...` | entrega este archivo al programa cuando pide su propio archivo con ese nombre (LayeredFS) | Enable game patching |
| `luma/sysmodules/<ID de título>.ips` | lo mismo que `code.ips`, para un módulo del sistema que arranca con la consola | Enable loading external FIRMs and modules |

Si se borran los archivos o se desactiva el ajuste, vuelve a ejecutarse el programa original.

Un parche solo sirve para una versión concreta de un programa, porque las direcciones cambian en cada versión. Por eso, la aplicación comprueba primero las versiones y se detiene si alguna es distinta:

| Programa | ID de título | Versión |
|---|---|---|
| Menú HOME | `000400300000A902` | 15361 |
| Configuración de la consola | `0004001000027000` | 7168 |
| la pantalla de inicio de sesión de Miiverse | `000400300000E302` | 22530 |
| NS, el módulo que inicia los programas | `0004013000008002` | 23553 |

## 3. Temas

Se cambian cuatro instrucciones del menú HOME.

**El botón.** La ventana de configuración del menú HOME tiene un grupo que contiene el botón de los temas. En una consola coreana, una animación oculta ese grupo: el fotograma 1 significa oculto y el fotograma 0, visible. En `0x00280BDC`, el número 1 pasa a ser 0.

**El lugar de los temas.** Los temas se guardan en la tarjeta SD, en una carpeta «ExtData» que lleva un número. La función de `0x00220944` da el número de cada región: `2CC` para Japón, `2CD` para EE. UU., `2CE` para Europa y 0 para todas las demás. Con 0, el menú de temas funciona, pero usa una carpeta que ningún otro programa conoce. Tres instrucciones (`0x00220948`, `0x0022094C`, `0x0022095C`) hacen que sea `2CF`. Es el número que usa [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS) para las consolas coreanas, así que los temas que instales con él aparecen en el menú HOME.

**Los textos.** De los 589 textos del menú HOME coreano, 147 están vacíos. La aplicación los rellena en coreano.

## 4. Insignias

La pantalla de insignias está completa en el menú HOME coreano, y su botón aparece cuando hay datos de insignias en la tarjeta SD (ExtData `14D1`). Lo que falla es una comprobación en `0x0026F524`: compara el NNID del archivo de insignias con el NNID de la consola. Si son distintos, **se retiran todas las insignias**. Una consola sin NNID tiene el número 0, así que las insignias con otro número nunca coinciden.

Se cambia una instrucción (`0x0026F54C`) para que el resultado sea siempre «iguales».

Por eso mismo la guía te advierte de lo que ocurre al desactivar las insignias: el menú HOME original vuelve entonces a hacer esta comprobación y retira las insignias si los números son distintos.

## 5. NNID y Miiverse

Esta es la parte más grande. Se cambian cuatro programas de la consola coreana y cuatro de la consola de EE. UU.

### 5.1 Las aplicaciones del sistema que faltan

A una consola coreana le faltan siete títulos del sistema. La aplicación obtiene los de EE. UU. del servidor de actualizaciones de Nintendo, el mismo del que las consolas reciben sus actualizaciones:

| ID de título | Qué es | Tamaño |
|---|---|---|
| `000400100002C000` | ajustes del NNID | 5,0 MB |
| `0004001B00018002` | páginas de los ajustes del NNID | 3,1 MB |
| `0004001B00018102` | páginas que Miiverse muestra sin conexión | 0,9 MB |
| `0004001B00018202` | caracteres (fuentes) que usan los dos | 12,0 MB |
| `000400300000BD02` | Miiverse | 4,9 MB |
| `0004003000008B02` | publicar en Miiverse desde un juego | 1,2 MB |
| `000400300000F602` | el panel de dibujo | 0,8 MB |

- Se instalan **sin cambios**. Están firmados por Nintendo, y la consola comprueba las firmas igual que en una actualización.
- La aplicación conoce el SHA-256 de la lista de contenidos (TMD) de cada título. Cualquier otra cosa se rechaza antes de instalarla.
- La aplicación se comunica con el servidor con su propio código HTTP, muy pequeño, en lugar de usar el servicio HTTP de la consola. [Nimbus](https://github.com/PretendoNetwork/nimbus) modifica ese servicio para que las direcciones de Nintendo lleven a Pretendo, así que no se encontraría el servidor de actualizaciones.
- También se descarga la Configuración de la consola de EE. UU. (`0004001000021000`), pero solo se guarda como archivo. Se toma de ella una imagen (consulta 5.3) y después se borra el archivo. Nunca se instala.

### 5.2 Menú HOME: el botón de Miiverse

Con todas las funciones activadas, el parche del menú HOME tiene 233 registros de 4 bytes: 4 para los temas, 1 para las insignias y 228 para Miiverse. Hacen falta tantos porque, para Corea, no solo hay una comprobación, sino que también faltan pequeños fragmentos de código:

- El botón de la parte inferior y su equivalente en la ventana que aparece sobre un juego en pausa están ocultos. Se invierten estas comprobaciones.
- Dos tablas indican qué programa corresponde a cada botón (`0x002254CC` y `0x0021E0CC`). En la columna de Corea se ponen los números de los programas de EE. UU. para Miiverse, las publicaciones y los ajustes del NNID.
- No había código para tocar el botón, pulsar A sobre él, llegar a él con la cruceta ni mostrar la imagen de la pantalla superior. La aplicación pone fragmentos cortos de código nuevo encima de funciones que nunca se llaman en el menú HOME coreano (entre `0x00221F34` y `0x002222F0`). El espacio libre del final del programa no se puede usar: Luma3DS pone ahí su propio código.
- El menú HOME guarda un número que indica qué está abriendo. El número usado para Miiverse (`0xD8`) también lo usa el acceso directo a la **configuración de la consola** de los ajustes del menú HOME. Por eso el botón de Miiverse deja una marca en la memoria, y el código nuevo solo se ejecuta si está esa marca. Sin ella, se ejecuta el código original sin cambios.

### 5.3 Configuración de la consola: el quinto botón

La Configuración de la consola tiene un diseño de pantalla con cuatro botones y otro con cinco. El archivo que describe la primera página dice cinco, pero, para Corea, el código lo vuelve a cambiar a cuatro. La aplicación lo deshace:

| Dirección | Antes | Después |
|---|---|---|
| `0x00231C54` | 4 botones | 5 botones |
| `0x00231D34` | diseño `Top_D_01` | diseño `Top_D_02` |
| `0x00270D78` | quinto botón sin nombre | su nombre |
| `0x001D0F18` | abre el título `2C200`, que nunca se publicó | abre `2C000`, los ajustes del NNID de EE. UU. |
| `0x0019C058` | necesita un acuerdo más reciente | consulta 5.5 |

La pantalla superior del menú HOME también muestra un pequeño modelo de la Configuración de la consola con sus botones. Luma3DS no puede sustituir esta imagen (está en una parte llamada ExeFS). Por eso se cambia el menú HOME para que, solo con este programa, abra `banner_mset.bin` desde la tarjeta SD. Si el archivo no está, usa el original. La aplicación crea el archivo a partir del modelo de EE. UU., con cinco botones, y de la imagen del título en coreano de tu propia consola.

### 5.4 NS: iniciar el programa correcto

Los programas se llaman entre sí con un número corto (AppID), por ejemplo `117` para Miiverse. Cuando la consola arranca, el módulo NS crea una tabla que indica qué título corresponde a cada número. En Corea, los números de Miiverse y de las publicaciones llevan a los títulos japoneses, que no están en la consola. Se cambian cuatro instrucciones para que se lea en su lugar la columna de EE. UU. (`luma/sysmodules/0004013000008002.ips`).

### 5.5 Los programas de EE. UU.: idioma coreano

Los programas de EE. UU. esperan una consola de EE. UU. Si se ejecutan en una coreana, buscan archivos en coreano que no tienen. Sus parches son pequeños:

- **De dónde salen las páginas.** Las páginas están en títulos de datos aparte que Luma3DS no puede modificar. Se indica a los programas que busquen en su propio RomFS (`file:///rom:/`), donde LayeredFS sí puede añadir archivos. Se cambia del mismo modo una lista de direcciones permitidas que hay en el programa. Después, la aplicación pone ahí las páginas, con textos en coreano.
- **El acuerdo.** Los programas piden la versión 1.2 o 1.3 del acuerdo de red de Nintendo. Una consola coreana solo puede guardar «aceptado hasta la 1.0». Sin cambios, volverían a preguntar cada vez y no se conectarían. Ahora los programas piden la 1.0. Si nunca has aceptado el acuerdo, te lo siguen preguntando.
- **El tipo de teclado.** Para un ID y una contraseña, los programas piden los tipos de teclado 4 y 5, que el teclado coreano rechaza. Reciben el tipo 3, el de las direcciones de correo electrónico. Las comprobaciones del ID y de la contraseña se mantienen, y la contraseña sigue oculta.
- **La fecha de la parte superior.** La fuente de EE. UU. no tiene caracteres coreanos, así que el día de la semana quedaba vacío. Ahora los programas usan la fuente coreana de tu consola.

**Dos programas sin LayeredFS.** En el panel de dibujo (`F602`) y en la pantalla de inicio de sesión (`E302`, que ya está en la consola coreana), Luma3DS no encuentra los lugares que necesita para LayeredFS, y estos programas se detienen si hay una carpeta `romfs`. En estos dos, los textos en coreano van dentro del propio `code.ips`, con un fragmento corto de código que los pone en lugar de los que están vacíos o en inglés.

### 5.6 Nimbus

Miiverse se cerró en 2017. [Pretendo Network](https://pretendo.network), gestionada por fans, ofrece un sustituto, y Nimbus hace que la consola se conecte a él. Nimbus también tiene un `code.ips` para Miiverse, pero Luma3DS solo lee uno por título. Por eso, la aplicación **combina** los dos:

- Los registros iguales se guardan una sola vez.
- Si los dos quieren cambiar el mismo lugar de forma distinta, la aplicación se detiene y te avisa.
- El archivo de Nimbus se conserva como `nimbus_original.ips`, y **Remove all patches** lo devuelve a su sitio.
- Si una versión posterior de Nimbus sobrescribe el archivo combinado, la aplicación lo detecta y te pide que vuelvas a activar la función.

### 5.7 Caracteres coreanos para páginas web

Miiverse y los ajustes del NNID son en parte páginas web, y su navegador solo lee fuentes TrueType. La fuente de EE. UU. no tiene caracteres coreanos, y no nos está permitido incluir una que los tenga. La fuente coreana del sistema de la consola es una fuente de imágenes: cada carácter es una pequeña imagen de 24 × 26 puntos en 16 tonos de gris.

La aplicación convierte estas imágenes en contornos. Un punto gris se convierte en un cuadrado relleno en parte, por el lado de su vecino más oscuro, y se traza el borde de la zona rellena. El resultado es una fuente TrueType de 1,6 MB. (Las páginas rechazan las fuentes de más de unos 2,6 MB). Todas las consolas con la misma fuente del sistema obtienen exactamente el mismo archivo, así que también se comprueba su SHA-256.

## 6. Sin archivos de Nintendo: las reglas de construcción

Los archivos terminados contienen textos y diseños de Nintendo, así que no se pueden compartir. En su lugar, la aplicación lleva `data/kit.bin` (149 KB), una lista de reglas de construcción para 276 archivos. Cada regla es una serie de pasos de dos tipos:

```
copiar    200 bytes del archivo A de tu consola, desde la posición 1000
insertar  "테마 변경"                                (texto nuestro)
copiar    el resto del archivo A
```

La aplicación lee el original de tu consola, comprueba su SHA-256, sigue los pasos y comprueba el SHA-256 del resultado. Así, cada consola obtiene exactamente los archivos que se probaron, o un error claro. `tools/make_kit.py` describe el formato.

## 7. Por qué hace falta GodMode9 una vez

Una consola real solo deja que una aplicación lea sus propios archivos. Si una aplicación pide el RomFS del menú HOME, la respuesta es el error `D9004676`. (Los emuladores no comprueban esto). [GodMode9](https://github.com/d0k3/GodMode9) se ejecuta antes de que arranque el sistema y puede leerlo todo.

Por eso, el script `gm9/kor-feature-unlock.gm9` copia unos 7 MB en `3ds/kor-feature-unlock/source/`. Solo lee la NAND y solo escribe en esa carpeta. Antes comprueba que está el menú HOME coreano.

Una consola puede tener dos sistemas, SysNAND y EmuNAND. La aplicación deja un pequeño archivo (`emunand`) si se inició en una EmuNAND. El script lo busca y lee de ese mismo sistema. Si allí no está el menú HOME coreano, lo busca en el otro sistema y en las demás EmuNAND. No mira la región de `SecureInfo_A`: una consola cambiada a la región coreana conserva ahí la antigua, y Luma3DS hace que el sistema lea `SecureInfo_C`.

## 8. Orden del trabajo

1. Comprobar las versiones, el espacio libre y Nimbus.
2. Instalar los títulos del sistema que faltan (solo para NNID y Miiverse).
3. Crear todos los archivos en `3ds/kor-feature-unlock/new/` y comprobar cada uno. Si algo falla aquí, no ha cambiado nada en `luma/`.
4. Mover lo que estorbe en `luma/` a `3ds/kor-feature-unlock/backup/` y después poner en su sitio las carpetas nuevas.
5. Si falla un movimiento, retirar lo que ya se había movido y devolver los archivos anteriores a su sitio.

Todas las carpetas que crea la aplicación contienen `kor-feature-unlock.txt`. El único archivo que queda fuera de una carpeta así, el parche de NS, se reconoce por su contenido. Al quitar los parches solo se borra esto, nunca los archivos de otro mod. `log.txt` indica lo que se ha hecho.

**Por qué el menú HOME tiene siete parches.** Un título solo puede tener un `code.ips`, pero hay tres funciones, cada una con su propio botón. Por eso, el kit tiene un parche ya terminado para cada una de las siete combinaciones.

## 9. Qué se queda y cómo volver atrás

**Remove all patches** quita todo lo que la aplicación creó en `luma/` y devuelve a su sitio lo que había antes. Los siete títulos de EE. UU. se quedan en la NAND, pero ya nada lleva a ellos.

Si el menú HOME no arranca, mantén pulsado SELECT mientras enciendes la consola y desactiva **Enable game patching**. Los cambios solo están en la tarjeta SD, así que los programas originales vuelven a ejecutarse de inmediato.

## 10. Límites

- Solo sirve para el firmware coreano 11.16.0-42K. Otra versión tiene otras direcciones.
- En una consola coreana no se puede crear un NNID nuevo. La aplicación solo permite vincular uno que ya exista.
- Lo que se ha probado en una consola real, y lo que no, está en el [README](../../README.md#what-has-been-tested).
