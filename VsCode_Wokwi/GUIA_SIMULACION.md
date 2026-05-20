# Guía Paso a Paso: Simulación de Hogar Inteligente con ESP32

> **¡Hola! No te preocupes si nunca has programado antes.** Esta guía está escrita especialmente para ti. Iremos paso a paso, explicando cada clic y cada detalle. Si en algún momento algo no sale exactamente como se describe, respira tranquilo/a: es completamente normal y siempre hay solución. ¡Vamos allá!

---

## Antes de Empezar: ¿Qué vamos a hacer?

En pocas palabras: vamos a instalar un par de programas gratuitos en tu computadora para que puedas ver funcionar un circuito de hogar inteligente con ESP32 **sin necesitar ningún componente físico**. Todo ocurrirá en la pantalla, como si fuera un videojuego. El "tablero" mostrará sensores de temperatura, humedad, botones y más, todo simulado.

**Tiempo estimado:** Entre 30 y 60 minutos la primera vez (la mayor parte es esperar que los programas se instalen solos).

**Lo que necesitas:**
- Una computadora con Windows 10/11 o macOS (cualquier Mac relativamente reciente).
- Conexión a internet.
- ¡Muchas ganas de aprender!

---

## 1. Descargar los Programas Necesarios (Requisitos)

### 1.1 Instalar Visual Studio Code (VS Code)

VS Code es el programa principal que usaremos. Piénsalo como un "bloc de notas muy inteligente" para programadores. Es gratuito y lo hacen los mismos creadores de Windows (Microsoft).

**Paso 1 — Abrir el navegador**

Abre el navegador que normalmente usas (Chrome, Edge, Firefox, Safari, etc.).

**Paso 2 — Ir a la página oficial**

En la barra de dirección (la franja larga donde escribes las páginas web, arriba del todo), haz clic y escribe exactamente esto:

```
code.visualstudio.com
```

Presiona **Enter**. Verás una página con fondo azul oscuro o morado y el logo de VS Code (parece un escudo o un símbolo de "menos que" `<` hecho con dos piezas).

**Paso 3 — Descargar el instalador**

En el centro de esa página hay un botón grande azul que dice algo como **"Download for Windows"** (si estás en Windows) o **"Download for Mac"** (si estás en macOS). El botón reconoce automáticamente tu sistema operativo.

- **Haz clic en ese botón grande azul.**

Tu navegador comenzará a descargar un archivo. Dependiendo de tu navegador, verás una barra de descarga en la parte inferior de la pantalla o un ícono de descarga en la esquina superior derecha. Espera a que termine (el archivo pesa alrededor de 100 MB, así que puede tardar uno o dos minutos según tu internet).

**Paso 4 — Abrir el instalador**

Una vez descargado, busca el archivo descargado. Normalmente se llama algo como `VSCodeSetup-x64-1.xx.x.exe` (en Windows) o `VSCode-darwin-universal.zip` / `Visual Studio Code.app` (en Mac).

- **En Windows:** Ve a tu carpeta de **Descargas** (puedes abrirla presionando `Win + E` y luego haciendo clic en "Descargas" en la barra lateral izquierda). Busca el archivo con el ícono azul de VS Code y **haz doble clic sobre él**.
- **En macOS:** El archivo descargado aparecerá en la carpeta **Descargas** del Dock (el ícono de una carpeta). Haz doble clic para abrirlo y arrastra el ícono de "Visual Studio Code" a la carpeta **Aplicaciones**.

**Paso 5 — Seguir el asistente de instalación (solo Windows)**

Si estás en Windows, se abrirá una ventana del instalador. Sigue estos pasos:

1. Si aparece una ventana preguntando "¿Deseas permitir que esta aplicación haga cambios en tu dispositivo?", haz clic en **"Sí"**.
2. Aparecerá la pantalla de "Acuerdo de licencia". Haz clic en **"Acepto el acuerdo"** y luego en **"Siguiente"**.
3. La siguiente pantalla pregunta dónde instalar el programa. **No cambies nada**, simplemente haz clic en **"Siguiente"**.
4. La siguiente pantalla es sobre el menú de inicio. **No cambies nada**, haz clic en **"Siguiente"**.
5. Verás una lista de tareas adicionales con varias casillas. **Marca la casilla que dice "Agregar a PATH"** si está disponible (esto ayuda al programa a funcionar mejor). Las demás puedes dejarlas como están. Haz clic en **"Siguiente"**.
6. Finalmente, haz clic en **"Instalar"** y espera. Verás una barra de progreso. Cuando termine, haz clic en **"Finalizar"**.

**Paso 6 — Abrir VS Code por primera vez**

- **En Windows:** Busca VS Code en el menú de inicio (el botón de Windows en la esquina inferior izquierda). Escribe "Visual Studio Code" y haz clic en el resultado que aparece.
- **En macOS:** Ve a la carpeta **Aplicaciones** (desde el Finder, en la barra lateral izquierda), busca "Visual Studio Code" y haz doble clic.

Al abrirse, VS Code te mostrará una pantalla de bienvenida ("Welcome"). Puede verse algo intimidante con muchas opciones, pero no te preocupes: ¡no tienes que tocar nada de eso ahora mismo!

> ✅ **¡Listo! VS Code está instalado.**

---

## 2. Instalar las Extensiones en VS Code

Las "extensiones" son como aplicaciones adicionales que le agregamos a VS Code para que haga cosas extra. Es igual a cuando instalas una aplicación nueva en tu teléfono. Necesitamos instalar dos extensiones específicas.

### 2.1 Encontrar el Panel de Extensiones

Mira la barra vertical de íconos que está en el **lado izquierdo** de la pantalla de VS Code. Es una columna delgada con varios íconos apilados.

Busca el ícono que parece **cuatro cuadraditos pequeños**, donde uno de los cuadraditos está ligeramente separado del grupo (como si uno se estuviera saliendo del rompecabezas). Ese es el ícono de **Extensiones**.

**Haz clic en ese ícono de los cuatro cuadritos.**

Se abrirá un panel en el lado izquierdo con un buscador arriba que dice "Search Extensions in Marketplace" (Buscar extensiones en la tienda).

### 2.2 Instalar la Extensión PlatformIO IDE

PlatformIO es la herramienta que nos permite "compilar" el proyecto (más adelante te explicamos qué es compilar). Su ícono es una **hormiga con aspecto de extraterrestre o robot** (sí, ¡en serio! Es su logo oficial).

**Paso 1 — Buscar la extensión**

Haz clic dentro del buscador de extensiones (la cajita que dice "Search Extensions in Marketplace") y escribe:

```
PlatformIO IDE
```

**Paso 2 — Encontrar el resultado correcto**

Aparecerá una lista de resultados. El primero debería ser **"PlatformIO IDE"** y su descripción dice algo como "Professional embedded development tool". Tiene el ícono de esa hormiga extraterrestre.

**Paso 3 — Instalar**

**Haz clic en el botón azul que dice "Install"** (Instalar) que aparece junto a ese resultado, o haz clic en el nombre "PlatformIO IDE" para ver su página de detalles y luego haz clic en el botón **"Install"** verde/azul en esa página.

> ⏳ **¡Importante! Ten paciencia:** PlatformIO es una extensión grande y compleja. Después de hacer clic en "Install", descargará e instalará muchas cosas en segundo plano. Este proceso puede tardar **entre 5 y 15 minutos**. Verás mensajes en la esquina inferior derecha de VS Code diciendo cosas como "Installing PlatformIO..." o "Downloading...". **No cierres VS Code mientras esto sucede.**

**Paso 4 — Reiniciar VS Code cuando se lo pida**

Cuando PlatformIO termine de instalarse, aparecerá un mensaje (normalmente en la esquina inferior derecha) preguntando si deseas **recargar o reiniciar VS Code** ("Reload Now" o "Restart"). **Haz clic en ese botón para reiniciar VS Code.** Esto es necesario para que la extensión funcione correctamente.

Al reiniciar, VS Code puede mostrarte la pantalla de bienvenida de PlatformIO (con el logo de la hormiga extraterrestre). Puedes simplemente ignorarla o cerrar esa pestaña.

### 2.3 Instalar la Extensión Wokwi Simulator

Wokwi es el simulador mágico que nos permitirá ver el circuito electrónico funcionar en pantalla sin necesitar los componentes físicos.

**Paso 1 — Volver al panel de extensiones**

Haz clic nuevamente en el **ícono de los cuatro cuadritos** en la barra izquierda para volver al panel de extensiones.

**Paso 2 — Buscar Wokwi**

Borra lo que había en el buscador y escribe:

```
Wokwi Simulator
```

**Paso 3 — Instalar**

Busca el resultado que dice **"Wokwi Simulator"** (su ícono es un chip o circuito integrado de color verde/teal). **Haz clic en "Install".**

Esta extensión es más pequeña y se instalará en menos de un minuto.

> ✅ **¡Perfecto! Ya tienes las dos extensiones instaladas.**

---

## 3. Descargar Este Proyecto en Tu Computadora

El "proyecto" es el conjunto de archivos que contienen todo el código y la configuración del hogar inteligente. Están guardados en una página de internet llamada GitHub (es como un Google Drive para código). No te preocupes, no necesitas saber nada de GitHub para esto.

**Paso 1 — Abrir la página del proyecto en GitHub**

En tu navegador, ve a la página del repositorio del proyecto en GitHub (el enlace te lo habrá proporcionado quien te compartió esta guía).

Verás una página con muchos archivos listados, texto técnico y un botón verde destacado.

**Paso 2 — Hacer clic en el botón verde "Code"**

Busca en esa página un **botón verde** que dice **"<> Code"** (tiene el símbolo de `<>` que parece unas flechas o signos de mayor/menor que). Está en la zona superior derecha de la lista de archivos.

**Haz clic en ese botón verde "<> Code".**

Se abrirá un pequeño menú desplegable con varias opciones.

**Paso 3 — Descargar el ZIP**

En ese menú desplegable que se acaba de abrir, busca la opción que dice **"Download ZIP"** (Descargar ZIP) con un ícono de flecha apuntando hacia abajo.

**Haz clic en "Download ZIP".**

Tu navegador empezará a descargar un archivo comprimido (terminado en `.zip`). Espera a que termine.

**Paso 4 — Descomprimir (extraer) el archivo ZIP**

Un archivo ZIP es como una caja comprimida que contiene todos los archivos del proyecto. Necesitas "abrirla" antes de poder usarla.

- **En Windows:**
  1. Ve a tu carpeta de **Descargas**.
  2. Busca el archivo que termina en `.zip` (por ejemplo, `smart-home-dashboard-thingsboard-main.zip`).
  3. **Haz clic derecho** sobre ese archivo (es decir, haz clic con el botón del lado derecho del ratón).
  4. En el menú que aparece, busca la opción **"Extraer todo..."** (o "Extract All...") y **haz clic en ella**.
  5. Aparecerá una ventana preguntando dónde guardar los archivos extraídos. Puedes dejarlo como está (normalmente crea una carpeta con el mismo nombre en la misma ubicación) y hacer clic en **"Extraer"** (o "Extract").
  6. Se creará una nueva carpeta. **Recuerda dónde está esta carpeta** (en tu carpeta de Descargas).

- **En macOS:**
  1. Ve a tu carpeta de **Descargas** (desde el Finder, en la barra lateral).
  2. Busca el archivo `.zip`.
  3. **Haz doble clic** sobre él. macOS lo descomprimirá automáticamente y creará una nueva carpeta junto al ZIP.
  4. **Recuerda dónde está esa nueva carpeta.**

> 📁 **Nota importante:** La carpeta que acabas de extraer puede tener un nombre largo como `smart-home-dashboard-thingsboard-main`. Dentro de ella hay otra carpeta llamada `esp32`. **Esa carpeta interior `esp32` es la que necesitamos.** Anota mentalmente su ubicación.

> ✅ **¡El proyecto ya está en tu computadora!**

---

## 4. Abrir el Proyecto en VS Code

Ahora le vamos a decir a VS Code "mira, el proyecto está aquí, en esta carpeta".

**Paso 1 — Ir al menú "Archivo"**

En VS Code, mira la barra de menús en la parte **superior** de la ventana. Verás opciones de texto como: **File** (Archivo), Edit, Selection, View, etc.

**Haz clic en "File"** (o "Archivo" si tu VS Code está en español).

Se abrirá un menú desplegable.

**Paso 2 — Seleccionar "Abrir Carpeta"**

En ese menú, busca y **haz clic en "Open Folder..."** (Abrir Carpeta...). Esta opción generalmente tiene tres puntos `...` al final.

Se abrirá una ventana del explorador de archivos de tu sistema (igual a cuando buscas un archivo para adjuntar en un correo).

**Paso 3 — Navegar hasta la carpeta del proyecto**

En esa ventana del explorador:
1. Navega hasta tu carpeta de **Descargas**.
2. Entra a la carpeta que extrajiste del ZIP (por ejemplo, `smart-home-dashboard-thingsboard-main`).
3. Verás dentro de ella la carpeta **`esp32`**.
4. **Haz clic UNA sola vez** sobre la carpeta `esp32` para seleccionarla (que quede resaltada en azul).
5. Luego **haz clic en el botón "Seleccionar carpeta"** (o "Open" en inglés), que suele estar en la parte inferior de esa ventana.

**Paso 4 — Confiar en los archivos del proyecto**

Es muy probable que VS Code muestre inmediatamente un mensaje en el centro de la pantalla que dice (en inglés o español):

> *"Do you trust the authors of the files in this folder?"*
> *(¿Confías en los autores de los archivos de esta carpeta?)*

Esta es una medida de seguridad normal. Como el proyecto lo descargaste tú misma/o y sabes de dónde viene, puedes confiar en él.

1. **Marca la casilla** que dice algo como "Trust the authors of all files in the parent folder..." (Confiar en todos los archivos...) para no tener que repetir este paso.
2. **Haz clic en el botón azul** que dice **"Yes, I trust the authors"** (Sí, confío en los autores).

Ahora VS Code cargará el proyecto. Verás que en el panel izquierdo aparece un árbol de archivos y carpetas: eso es el contenido del proyecto.

> ✅ **¡El proyecto está abierto en VS Code!**

---

## 5. Configurar las Credenciales Ocultas (¡Paso Muy Importante!)

Por motivos de seguridad, el proyecto **no incluye** un archivo con las "contraseñas" o configuraciones privadas. Tenemos que crearlo nosotros manualmente. Es como ponerle las pilas a un control remoto: sin este paso, el proyecto no puede funcionar.

**Paso 1 — Encontrar la carpeta `include` en el explorador de archivos**

Mira el panel de la izquierda en VS Code. Ahí verás el árbol de archivos del proyecto `esp32`. Busca una carpeta que se llama **`include`** (es una de las carpetas de la lista).

**Haz clic en el nombre de la carpeta `include`** para seleccionarla (una sola vez, no doble clic).

**Paso 2 — Crear un nuevo archivo**

Con la carpeta `include` seleccionada, **haz clic derecho** sobre el nombre "`include`" (clic con el botón derecho del ratón).

Aparecerá un menú contextual con varias opciones.

Busca y **haz clic en "New File..."** (Nuevo Archivo...).

**Paso 3 — Nombrar el archivo**

Aparecerá un pequeño campo de texto dentro del árbol de archivos donde puedes escribir el nombre. Es muy importante escribirlo exactamente así, sin errores y sin espacios:

```
secrets.h
```

> ⚠️ **¡Atención!** El nombre debe ser exactamente `secrets.h`. La letra `h` al final y el punto en el medio son parte del nombre. Si lo escribes diferente, el proyecto no funcionará.

Después de escribir el nombre, presiona **Enter** en tu teclado.

Se creará el archivo y se abrirá automáticamente como una pestaña nueva en el área central de VS Code (estará completamente vacío y en blanco).

**Paso 4 — Escribir el contenido del archivo**

Haz clic dentro del área blanca (el cuerpo del archivo abierto) para asegurarte de que el cursor está ahí. Luego **copia y pega** exactamente el siguiente texto:

> 💡 **¿Cómo copiar y pegar?** Selecciona todo el texto del bloque de abajo, haz clic derecho y elige "Copiar" (o presiona `Ctrl+C` en Windows / `Cmd+C` en Mac). Luego haz clic en el área blanca de VS Code y presiona `Ctrl+V` en Windows / `Cmd+V` en Mac.

```cpp
#pragma once
#define SECRET_WIFI_SSID     "Wokwi-GUEST"
#define SECRET_WIFI_PASSWORD ""
#define SECRET_TB_TOKEN      "TU_TOKEN_AQUI"
#define SECRET_TB_SERVER     "thingsboard.cloud"
#define SECRET_TB_PORT       1883U
```

**Paso 5 — Guardar el archivo**

Después de pegar el texto, guarda el archivo presionando:
- **Windows:** `Ctrl + S`
- **macOS:** `Cmd + S`

Verás que el puntito blanco que indicaba "cambios sin guardar" en la pestaña del archivo desaparece. ¡El archivo está guardado!

> 💡 **Nota sobre el WiFi:** No necesitas cambiar `"Wokwi-GUEST"` ni la contraseña vacía `""`. Esas son las credenciales del WiFi **virtual** del simulador Wokwi. El simulador se conecta solo a esa red imaginaria. En el mundo real necesitarías poner tu WiFi real, pero aquí todo es simulado.

> 💡 **Nota sobre el Token:** La línea que dice `"TU_TOKEN_AQUI"` es para conectarse a un servidor en internet. Para la simulación básica no es estrictamente necesario cambiarlo, aunque si quieres ver los datos en el tablero en línea de ThingsBoard, necesitarías un token real (eso es un paso avanzado para después).

> ✅ **¡El archivo de credenciales está listo!**

---

## 6. Preparar y Compilar el Proyecto

"Compilar" suena a palabra técnica complicada, pero en realidad es simplemente decirle a la computadora: **"toma todo este código que escribí y conviértelo en instrucciones que la placa electrónica pueda entender"**. Es como traducir un libro del español al inglés, pero automáticamente.

**Paso 1 — Encontrar la barra inferior de PlatformIO**

Mira la parte **inferior** de la ventana de VS Code. Hay una barra delgada de color azul (o gris oscuro, dependiendo del tema de colores). Esa es la barra de estado de PlatformIO.

En esa barra busca un ícono que parece una **palomita de verificación** (✔) o un símbolo de "check" (una marca de correcto). También puede verse como un ícono de **llave inglesa** o **martillo** con flechas.

> 🔍 **¿No ves la barra de PlatformIO?** Si PlatformIO terminó de instalarse correctamente, la barra debería aparecer. Si no la ves, intenta cerrar y volver a abrir VS Code. Si sigue sin aparecer, asegúrate de haber abierto la carpeta `esp32` (no la carpeta exterior).

**Paso 2 — Hacer clic en el ícono de "Build" (Compilar)**

**Haz clic en ese ícono de la palomita ✔** en la barra inferior. Su función se llama "Build" (Construir/Compilar).

> 💡 **Alternativa:** También puedes usar el menú de PlatformIO. Haz clic en el ícono de la **hormiga extraterrestre** en la barra lateral izquierda (aparece después de instalar PlatformIO). Se abrirá un menú. Busca "esp32" → "General" → "Build" y **haz clic en "Build"**.

**Paso 3 — Esperar y observar el proceso**

Al hacer clic en Build, pasarán estas cosas:

1. En la parte inferior de VS Code se abrirá un **panel de terminal** (una ventana negra con texto blanco, como la consola de una película de hackers).
2. Empezarán a aparecer **muchas líneas de texto** muy rápido. Dirán cosas como "Compiling...", nombres de archivos, porcentajes, etc.
3. **¡No te asustes! Esto es completamente normal.** La computadora está trabajando sola.
4. El proceso puede tardar entre **3 y 10 minutos** la primera vez, porque PlatformIO también descarga las herramientas y librerías necesarias en segundo plano.

**Paso 4 — Verificar que terminó correctamente**

Cuando el proceso termine, busca al final de todo ese texto las palabras:

```
SUCCESS
```

o

```
===== [SUCCESS] Took X.XX seconds =====
```

Aparecerán resaltadas en **color verde o blanco brillante**. ¡Eso significa que todo salió bien!

> ⚠️ **¿Salió un error en ROJO?** No te desesperes. Los errores más comunes son:
> - **El archivo `secrets.h` tiene un error tipográfico:** Revisa que el contenido esté exactamente como se indicó en el Paso 5.
> - **PlatformIO aún se está instalando:** Si acabas de instalarlo, espera unos minutos y vuelve a intentarlo.
> - **El archivo `secrets.h` no se creó en la carpeta correcta:** Verifica que esté dentro de la carpeta `include` y no en otra parte.

> ✅ **¡El proyecto compiló exitosamente! Ya está listo para simular.**

---

## 7. ¡Iniciar la Simulación en Wokwi!

Este es el momento emocionante. Vamos a encender el simulador y ver el circuito funcionar en tu pantalla.

**Paso 1 — Abrir el archivo `diagram.json`**

En el panel izquierdo de archivos de VS Code, busca un archivo llamado **`diagram.json`**. Es el "archivo de configuración" que le dice a Wokwi cómo se ve el circuito: qué componentes tiene, cómo están conectados, sus posiciones en pantalla, etc.

**Haz clic en `diagram.json`** para abrirlo.

Verás que se abre una nueva pestaña en el área central. Puede que veas texto con llaves `{` y corchetes `[` y mucho texto técnico, o puede que Wokwi lo abra directamente como un diagrama visual. Ambas cosas son normales.

**Paso 2 — Iniciar el simulador con el comando de Wokwi**

Ahora usaremos algo llamado la **"Paleta de Comandos"** de VS Code. Es una barra de búsqueda especial donde puedes pedirle a VS Code que haga cualquier cosa con palabras.

Presiona la siguiente combinación de teclas en tu teclado:
- **Windows:** `F1`
- **macOS:** `F1` (o también `Cmd + Shift + P`)

Aparecerá una barra de búsqueda en la parte superior central de la pantalla.

En esa barra, escribe exactamente:

```
Wokwi: Start Simulator
```

Mientras escribes, verás sugerencias apareciendo abajo. Cuando veas **"Wokwi: Start Simulator"** en la lista, **haz clic en ella** (o usa las flechas del teclado para seleccionarla y presiona Enter).

**Paso 3 — Activar la licencia gratuita de Wokwi (solo la primera vez)**

La primera vez que uses Wokwi en VS Code, el programa necesita que **actives una licencia gratuita**. Es completamente gratis, solo necesitas una cuenta.

Aparecerá un mensaje o ventana que dice algo como:
- **"Get your free license"**
- **"Activate License"**
- **"Wokwi requires a license"**

**Haz clic en el botón que dice "GET YOUR LICENSE"** o **"Get Free License"** o similar.

Esto te llevará a tu navegador de internet y abrirá la página de Wokwi. Sigue estos pasos en tu navegador:

1. Busca el botón para **iniciar sesión** ("Sign In" o "Log In").
2. Podrás iniciar sesión con tu cuenta de **Google** (recomendado, es el más fácil) o con una cuenta de **GitHub** si tienes una.
3. **Haz clic en "Sign in with Google"** (Iniciar sesión con Google), selecciona tu cuenta de Google y autoriza.
4. Una vez que inicies sesión en la página web, Wokwi activará automáticamente tu licencia gratuita y te dirá que ya puedes volver a VS Code.

Vuelve a VS Code. Puede que necesites repetir el comando `F1` → "Wokwi: Start Simulator" una vez más.

**Paso 4 — ¡Ver la simulación en acción!**

Una vez iniciado el simulador, se abrirá una nueva área o pestaña dentro de VS Code que mostrará el **diagrama del circuito** con todos los componentes: la placa ESP32 (un chip rectangular verde), sensores, LEDs, pantallas y más.

Verás cómo:
- La placa ESP32 "enciende" (algunos LEDs parpadean).
- Los sensores de temperatura y humedad empiezan a mostrar valores (simulados).
- Los botones y otros componentes reaccionan si los haces clic con el ratón.
- En el panel de texto (terminal) de abajo, aparecen mensajes que la placa está "enviando".

> 🎉 **¡FELICITACIONES!** Has logrado simular un proyecto de hogar inteligente con ESP32 completamente desde cero. ¡Eso es algo de lo que puedes estar muy orgulloso/a!

**Para detener la simulación**, busca el botón de **pausa o stop** (un cuadrado ■ o botón de "Stop") dentro del panel de Wokwi, o simplemente cierra esa pestaña.

---

## Resumen Rápido: ¿Qué hiciste hoy?

| Paso | ¿Qué hiciste? | ¿Para qué sirve? |
|------|--------------|------------------|
| 1 | Instalaste VS Code | El programa principal para programar |
| 2 | Instalaste PlatformIO y Wokwi | Herramientas para compilar y simular |
| 3 | Descargaste el proyecto | Los archivos del hogar inteligente |
| 4 | Abriste el proyecto en VS Code | Para poder trabajar con él |
| 5 | Creaste `secrets.h` | Las "credenciales" que faltaban |
| 6 | Compilaste el proyecto | Tradujiste el código a lenguaje de máquina |
| 7 | Iniciaste la simulación | ¡Viste el proyecto funcionar! |

---

## Preguntas Frecuentes (FAQ)

**¿Puedo cerrar VS Code y volver después?**
¡Sí! La próxima vez que abras VS Code, puedes ir a Archivo → "Abrir carpeta reciente" y seleccionar la carpeta `esp32`. No necesitarás repetir los pasos 1 al 5.

**¿Necesito compilar siempre que quiera simular?**
Sí, pero solo si cambiaste algo en el código. Si no cambiaste nada desde la última compilación exitosa, puedes saltar el paso 6 y ir directo a iniciar Wokwi.

**El simulador va muy lento, ¿qué hago?**
Cierra otros programas que tengas abiertos. La simulación requiere bastantes recursos de la computadora. Si tienes una computadora con pocos recursos, puede ir más lento.

**¿Puedo usar esto en una computadora sin internet?**
La instalación inicial requiere internet. Una vez instalado todo, la simulación puede funcionar sin internet, aunque algunas funciones de Wokwi pueden requerir conexión.

---

> 💬 **¿Tienes algún problema o duda?** No dudes en preguntar. Todo problema tiene solución, y lo que importa es que seguiste intentándolo. ¡Muy bien hecho! 🚀
