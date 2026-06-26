# Mario Pro 2

Un juego de plataformas en 2D multijugador local desarrollado en **C++17** como proyecto académico. El motor del juego destaca por utilizar un **renderizador por software puro** (dibujando píxeles directamente sobre un búfer en memoria) y un sistema optimizado de **indexación espacial** para la gestión eficiente de colisiones y eventos físicos.

---

## 🚀 Características principales

* **Multijugador local (2 Jugadores):** Juega simultáneamente controlando a Mario y a Luigi en la misma pantalla.
* **Física avanzada:** Simulación realista de gravedad, aceleración horizontal, fricción y colisiones de estado sólido con plataformas.
* **Motor de renderizado por software:** Basado en la librería minimalista `fenster.h`, que permite dibujar formas y sprites de forma directa modificando un búfer de píxeles nativo conectado al servidor gráfico X11.
* **Optimización con Indexación Espacial (`Finder`):** Implementación de una estructura de cuadrícula 10x10 que distribuye los objetos del juego según su ubicación en pantalla. Reduce el coste computacional de las colisiones de $O(N^2)$ a casi $O(1)$.
* **Power-ups interactivos:**
  * 🧲 **Imán (Magnet):** Incrementa temporalmente el radio de atracción de las monedas hacia el jugador.
  * ⭐ **Estrella (Star):** Aumenta significativamente la velocidad de desplazamiento del personaje.
  * 🥾 **Botas de salto (Jumping Boots):** Permiten realizar saltos mucho más altos.
  * 🛑 **Parada (Stop):** Congela temporalmente las acciones y el movimiento del oponente.
  * 💰 **Súper Moneda (Super Coin):** Otorga instantáneamente un bonus de 10 monedas.
  * ❓ **Bloque de la suerte (Lucky Block):** Bloques rompibles que sueltan objetos aleatorios al ser golpeados por debajo.
* **Interfaz de Usuario Retro:** Un cronómetro dinámico en la parte superior que cuenta de forma regresiva y muestra números renderizados mediante sprites de píxeles diseñados a mano.

---

## 🎮 Controles del juego

| Acción | 🔴 Mario (Jugador 1) | 🟢 Luigi (Jugador 2) |
| :--- | :---: | :---: |
| **Mover a la izquierda** | ◀️ Flecha Izquierda | `A` |
| **Mover a la derecha** | ▶️ Flecha Derecha | `D` |
| **Saltar** | 🔼 Flecha Arriba | `W` |

* **Pausar / Reanudar:** Pulsa la tecla `P`.
* **Salir del juego:** Pulsa la tecla `Escape`.

---

## 🛠️ Compilación y ejecución

### Requisitos previos

El juego está diseñado para ejecutarse en sistemas **Linux** (u otros entornos Unix compatibles) y requiere las cabeceras de desarrollo de la librería **X11**.

Para instalar las dependencias en sistemas basados en Debian/Ubuntu:

```bash
sudo apt update
sudo apt install build-essential libx11-dev
```

### Instrucciones de compilación

El proyecto incluye un `Makefile` preconfigurado para compilar con `g++` en modo depuración (por defecto) o en modo optimizado.

1. **Compilar el proyecto:**
   ```bash
   make
   ```

2. **Ejecutar el juego:**
   ```bash
   ./mario_pro_2
   ```

3. **Limpiar archivos objeto y binarios compilados:**
   ```bash
   make clean
   ```

---

## 📂 Estructura del código

* **[main.cc](file:///home/carlos/lales/mario-pro-2/main.cc):** Punto de entrada del programa. Inicializa la ventana de juego, establece los FPS objetivos (48) y arranca el bucle principal.
* **[game.hh](file:///home/carlos/lales/mario-pro-2/game.hh) / [game.cc](file:///home/carlos/lales/mario-pro-2/game.cc):** Clase controladora principal. Orquesta la actualización de físicas, la captura de teclado de ambos jugadores, la cámara y el dibujado de cada escena.
* **[mario.hh](file:///home/carlos/lales/mario-pro-2/mario.hh) / [mario.cc](file:///home/carlos/lales/mario-pro-2/mario.cc):** Define el comportamiento, estado físico, controles específicos y sprites de píxeles para los personajes.
* **[finder.hh](file:///home/carlos/lales/mario-pro-2/finder.hh):** Implementación genérica del índice espacial para optimizar las consultas de proximidad y colisión de plataformas y coleccionables.
* **[window.hh](file:///home/carlos/lales/mario-pro-2/window.hh) / [window.cc](file:///home/carlos/lales/mario-pro-2/window.cc):** Abstracción de bajo nivel sobre `fenster.h` para el pintado del búfer de píxeles y gestión nativa de eventos del SO.
* **[contador.hh](file:///home/carlos/lales/mario-pro-2/contador.hh) / [contador.cc](file:///home/carlos/lales/mario-pro-2/contador.cc):** Clase encargada del temporizador de la partida y de renderizar los sprites de los dígitos.
* **Objetos y Entidades:** Cabeceras y archivos de implementación dedicados para cada mecánica del juego: `platform`, `coin`, `super_coin`, `lucky_block`, `magnet`, `star`, `stop` y `jumping_boots`.
