---

# Parte II. Ampliación del PIA: ESP32 y pantalla TFT ILI9341

Esta segunda implementación complementa el PIA original sin sustituirlo. En la primera parte se utiliza una planta con cuatro modos seleccionables; en la segunda se utilizan cuatro plantas independientes con control simultáneo.

| Característica | Arduino UNO | ESP32 |
|---|---|---|
| Plantas físicas | 1 | 4 |
| Controladores | Seleccionables | Simultáneos |
| Pantalla | LCD 16x2 | TFT ILI9341 2.8 pulgadas |
| Periodo nominal | 20 ms | 50 ms |
| Actuación nominal | 0–5 V | 0–3.3 V |
| Visualización gráfica local | No | Sí |

## 16. Descripción de la ampliación

Proyecto académico de la unidad de aprendizaje Control Óptimo, desarrollado en la Facultad de Ingeniería Mecánica y Eléctrica (FIME) de la Universidad Autónoma de Nuevo León (UANL).

El sistema implementa cuatro estrategias de control sobre cuatro plantas eléctricas RC de segundo orden, utilizando un ESP32 y una pantalla TFT ILI9341 de 2.8 pulgadas.

Esta implementación permite comparar simultáneamente las respuestas físicas de los cuatro controladores sin depender de una computadora para visualizar las gráficas.

Las estrategias implementadas son:

1. Control mediante asignación de polos.
2. Control integral.
3. Regulador lineal cuadrático (LQR).
4. Regulador lineal cuadrático con acción integral (LQI).

### 16.1 Origen del proyecto y aportación

Esta ampliación toma como referencia el proyecto desarrollado por Gabriel González Álvarez, en el cual se implementaron cuatro estrategias de control mediante un ESP32.

Repositorio de referencia:

[Proyecto Control Óptimo - Gabriel González Álvarez](https://github.com/gabrielgonal-hub/Control-Optimo)

La aportación de esta versión consiste en incorporar una pantalla TFT ILI9341 y desarrollar una interfaz gráfica local que permite visualizar simultáneamente las cuatro respuestas del sistema.

Entre las características de la ampliación se encuentran:

- Visualización gráfica sin depender de una computadora.
- Comparación simultánea de los cuatro controladores.
- Representación de la referencia y las salidas experimentales.
- Visualización numérica de los voltajes.
- Control mediante pulsadores START y STOP.
- Registro experimental mediante comunicación serial.
- Implementación de una herramienta didáctica para la materia de Control Óptimo.

---

## 17. Objetivos

### Objetivo general

Implementar y comparar cuatro estrategias de control moderno sobre plantas eléctricas RC de segundo orden mediante un ESP32, incorporando una interfaz gráfica en una pantalla TFT.

### Objetivos específicos

- Implementar asignación de polos, control integral, LQR y LQI.
- Modelar las plantas mediante ecuaciones diferenciales y espacio de estados.
- Adquirir voltajes mediante las entradas ADC del ESP32.
- Aplicar acciones de control mediante señales PWM.
- Implementar observadores de estado.
- Visualizar las cuatro salidas y la referencia en tiempo real.
- Comparar los controladores mediante registros experimentales.
- Evaluar el desempeño mediante un criterio cuadrático común.

---

## 18. Materiales utilizados

| Cantidad | Componente |
|---:|---|
| 1 | ESP32 |
| 1 | Pantalla TFT SPI ILI9341 de 2.8 pulgadas |
| 12 | Resistencias de 1 MΩ |
| 8 | Capacitores de 1 µF |
| 1 | Potenciómetro para referencia |
| 2 | Pulsadores START y STOP |
| 1 | Protoboard |
| 1 | Cable USB |
| Varios | Cables de conexión |

Cada planta utiliza tres resistencias y dos capacitores.

Las cuatro plantas tienen la misma topología y los mismos valores nominales de componentes.

---

## 19. Planta RC de segundo orden

Cada planta eléctrica se encuentra constituida por tres resistencias y dos capacitores.

Los capacitores representan los elementos de almacenamiento de energía y permiten definir dos variables de estado independientes.

### 19.1 Diagrama eléctrico

```text
PWM (u) --- R1 ---+--- R2 ---+--- X2 (y)
                  |          |    |
                 X1         C2   R3
                  |          |    |
                 C1          |    |
                  |          |    |
                 GND        GND  GND
```

### Valores de los componentes

| Componente | Valor |
|---|---|
| R1 | 1 MΩ |
| R2 | 1 MΩ |
| R3 | 1 MΩ |
| C1 | 1 µF |
| C2 | 1 µF |

Las cuatro plantas son eléctricamente independientes y comparten una referencia común de tierra con el ESP32.

En caso de utilizar capacitores polarizados, su terminal negativo debe conectarse a GND.

---

## 20. Modelo matemático

Para obtener el modelo matemático de la planta se utiliza la ley de Ohm y la ley de corrientes de Kirchhoff.

La ley de Ohm se expresa como:

$$
I=\frac{V}{R}
$$

La corriente de un capacitor está definida por:

$$
i_C=C\frac{dv}{dt}
$$

### 20.1 Ecuación del primer nodo

Aplicando la ley de corrientes de Kirchhoff en el nodo X1:

$$
\frac{u-x_1}{R_1}
=
\frac{x_1-x_2}{R_2}
+
C_1\dot{x}_1
$$

Despejando:

$$
\dot{x}_1=
\frac{u-x_1}{R_1C_1}
-
\frac{x_1-x_2}{R_2C_1}
$$

Considerando los valores nominales:

$$
RC=(10^6)(10^{-6})=1\text{ s}
$$

Se obtiene:

$$
\dot{x}_1=-2x_1+x_2+u
$$

### 20.2 Ecuación del segundo nodo

Aplicando la ley de corrientes de Kirchhoff en el nodo X2:

$$
\frac{x_1-x_2}{R_2}
=
\frac{x_2}{R_3}
+
C_2\dot{x}_2
$$

Despejando:

$$
\dot{x}_2=
\frac{x_1-x_2}{R_2C_2}
-
\frac{x_2}{R_3C_2}
$$

Sustituyendo los valores nominales:

$$
\dot{x}_2=x_1-2x_2
$$

La salida controlada es:

$$
y=x_2
$$

### 20.3 Significado de las variables

| Variable | Descripción |
|---|---|
| x1 | Voltaje del primer capacitor |
| x2 | Voltaje del segundo capacitor |
| u | Voltaje promedio aplicado mediante PWM |
| r | Referencia establecida mediante el potenciómetro |
| y | Salida controlada |
| z | Integral del error de seguimiento |
| t | Tiempo en segundos |
| e | Error de seguimiento |
| K | Ganancia de realimentación |
| Ki | Ganancia integral |
| J | Índice de desempeño |

Las derivadas de los estados representan la velocidad de cambio de los voltajes de los capacitores respecto al tiempo.

---

## 21. Representación en espacio de estados

El modelo general se representa mediante:

$$
\dot{x}=Ax+Bu
$$

$$
y=Cx+Du
$$

El vector de estados es:

$$
x=
\begin{bmatrix}
x_1\\
x_2
\end{bmatrix}
$$

Las matrices del sistema son:

$$
A=
\begin{bmatrix}
-2&1\\
1&-2
\end{bmatrix}
$$

$$
B=
\begin{bmatrix}
1\\
0
\end{bmatrix}
$$

$$
C=
\begin{bmatrix}
0&1
\end{bmatrix}
$$

$$
D=0
$$

### Significado de las matrices

| Matriz | Descripción |
|---|---|
| A | Dinámica interna del sistema |
| B | Influencia de la entrada de control |
| C | Selección de la salida |
| D | Transmisión directa entre entrada y salida |

### 21.1 Función de transferencia

La función de transferencia nominal de la planta es:

$$
G(s)=C(sI-A)^{-1}B+D
$$

Por lo tanto:

$$
G(s)=\frac{1}{s^2+4s+3}
$$

Los polos del sistema en lazo abierto son:

$$
s_1=-1
$$

$$
s_2=-3
$$

El sistema nominal es asintóticamente estable.

### 21.2 Controlabilidad

La matriz de controlabilidad está definida por:

$$
\mathcal{C}=
\begin{bmatrix}
B&AB
\end{bmatrix}
$$

Sustituyendo:

$$
\mathcal{C}=
\begin{bmatrix}
1&-2\\
0&1
\end{bmatrix}
$$

El rango de la matriz es:

$$
\operatorname{rank}(\mathcal{C})=2
$$

Por lo tanto, el sistema es completamente controlable.

### 21.3 Observabilidad

La matriz de observabilidad está definida por:

$$
\mathcal{O}=
\begin{bmatrix}
C\\
CA
\end{bmatrix}
$$

Sustituyendo:

$$
\mathcal{O}=
\begin{bmatrix}
0&1\\
1&-2
\end{bmatrix}
$$

El rango de la matriz es:

$$
\operatorname{rank}(\mathcal{O})=2
$$

Por lo tanto, el sistema es completamente observable.

### 21.4 Estado estacionario

En estado estacionario las derivadas son iguales a cero:

$$
\dot{x}_1=0
$$

$$
\dot{x}_2=0
$$

Considerando que la salida alcanza la referencia:

$$
x_2=r
$$

Se obtienen las condiciones de equilibrio:

$$
x_{1,eq}=2r
$$

$$
x_{2,eq}=r
$$

$$
u_{eq}=3r
$$

Por ejemplo, para una referencia de 0.5 V:

| Variable | Valor teórico |
|---|---:|
| Referencia | 0.50 V |
| X1 | 1.00 V |
| X2 | 0.50 V |
| U | 1.50 V |

Estos valores corresponden al modelo nominal en equilibrio y no necesariamente coinciden exactamente con las mediciones físicas.

---

## 22. Controladores implementados

### 22.1 Control mediante asignación de polos

La asignación de polos permite modificar la dinámica del sistema mediante realimentación de estados.

La ley de control utilizada es:

$$
u=K_pr-K_1\hat{x}_1-K_2\hat{x}_2
$$

Donde:

- Kp es la ganancia de compensación de referencia.
- K1 y K2 son las ganancias de realimentación.
- r es la referencia.
- Los estados con sombrero representan valores estimados.

La dinámica en lazo cerrado con realimentación de estados está definida por:

$$
A_{LC}=A-BK
$$

Mediante la selección de las ganancias es posible modificar la ubicación de los polos del sistema.

### Observador de Luenberger

En esta implementación solamente se mide físicamente X2.

Para obtener una estimación de los estados se utiliza un observador de Luenberger:

$$
\dot{\hat{x}}=
A\hat{x}+Bu+L(y-C\hat{x})
$$

Donde:

- A representa la dinámica de la planta.
- B representa la influencia de la entrada.
- L es la ganancia del observador.
- y es la salida medida.
- C representa la matriz de salida.
- El término de innovación corrige la estimación mediante la diferencia entre la salida medida y estimada.

---

### 22.2 Control integral

El controlador integral incorpora un estado adicional que acumula el error de seguimiento.

El error se define como:

$$
e(t)=r(t)-x_2(t)
$$

El estado integral está definido por:

$$
\dot{z}=r-x_2
$$

$$
z(t)=\int_0^t(r-x_2)d\tau
$$

La ley de control es:

$$
u=K_iz-K_1\hat{x}_1-K_2\hat{x}_2
$$

En el programa, la integral se aproxima mediante el método de Euler:

$$
z[k+1]=z[k]+T_s(r[k]-x_2[k])
$$

La acción integral permite reducir errores persistentes de seguimiento, siempre que el sistema sea estable y no permanezca saturado.

Este controlador también utiliza un observador de estados.

---

### 22.3 Control LQR

El regulador lineal cuadrático, conocido como LQR (Linear Quadratic Regulator), busca determinar una ley de control que minimice un índice de desempeño cuadrático.

La función de costo nominal de regulación es:

$$
J=\int_0^\infty
(x^TQx+u^TRu)dt
$$

Donde:

- J representa el índice de desempeño.
- x representa el vector de estados.
- Q representa la ponderación de los estados.
- R representa la ponderación del esfuerzo de control.
- u representa la entrada de control.

Para el modelo nominal se consideran:

$$
Q=
\begin{bmatrix}
1&0\\
0&5
\end{bmatrix}
$$

$$
R=1
$$

La ecuación algebraica de Riccati es:

$$
A^TP+PA-PBR^{-1}B^TP+Q=0
$$

Una vez obtenida la matriz P, se calcula la ganancia:

$$
K=R^{-1}B^TP
$$

Las ganancias de realimentación implementadas son:

$$
K_{LQR}=
\begin{bmatrix}
0.41421356&0.41421356
\end{bmatrix}
$$

Para realizar seguimiento de referencia se utiliza:

$$
u=K_pr-K_1x_1-K_2x_2
$$

A diferencia de los primeros dos controladores, en esta planta se miden físicamente los estados X1 y X2.

---

### 22.4 Control LQI

El regulador lineal cuadrático con acción integral, conocido como LQI (Linear Quadratic Integral), incorpora un estado integral al diseño cuadrático.

El vector aumentado de estados es:

$$
x_a=
\begin{bmatrix}
z\\
x_1\\
x_2
\end{bmatrix}
$$

La dinámica del estado integral es:

$$
\dot{z}=r-x_2
$$

La representación aumentada del sistema es:

$$
A_a=
\begin{bmatrix}
0&0&-1\\
0&-2&1\\
0&1&-2
\end{bmatrix}
$$

$$
B_a=
\begin{bmatrix}
0\\
1\\
0
\end{bmatrix}
$$

$$
E_a=
\begin{bmatrix}
1\\
0\\
0
\end{bmatrix}
$$

Por lo tanto:

$$
\dot{x}_a=A_ax_a+B_au+E_ar
$$

La ley de control implementada es:

$$
u=K_iz-K_1x_1-K_2x_2
$$

Las ganancias cargadas en el firmware son:

| Ganancia | Valor |
|---|---:|
| Ki | 3.16227766 |
| K1 | 0.41495869 |
| K2 | 0.41601274 |

Estos valores documentan las ganancias implementadas en el programa. Su optimalidad respecto a un criterio cuadrático aumentado requiere una validación independiente.

### 22.5 Comparación de los controladores

| Controlador | Principio | Acción integral | Observador |
|---|---|---|---|
| Polos | Selección de dinámica | No | Sí |
| Integral | Asignación de polos con integral | Sí | Sí |
| LQR | Optimización cuadrática | No | No |
| LQI | Diseño cuadrático aumentado | Sí | No |

---

## 23. Conexiones del ESP32

### 23.1 Conexiones de las cuatro plantas

| Controlador | PWM | X1 | X2 |
|---|---:|---|---:|
| Asignación de polos | GPIO 13 | Estimado | GPIO 33 |
| Integral | GPIO 14 | Estimado | GPIO 32 |
| LQR | GPIO 27 | GPIO 35 | GPIO 34 |
| LQI | GPIO 26 | GPIO 39 | GPIO 36 |

Las cuatro plantas deben compartir tierra con el ESP32.

Los nodos X1 y X2 de diferentes plantas no deben conectarse entre sí.

### 23.2 Conexiones de la pantalla TFT ILI9341

La pantalla utiliza comunicación SPI.

| Pin TFT | ESP32 |
|---|---|
| CS | GPIO 15 |
| DC | GPIO 2 |
| MOSI | GPIO 23 |
| SCK | GPIO 18 |
| RESET | GPIO 4 |
| MISO | GPIO 19 |
| GND | GND |
| VCC | Según especificación del módulo |
| LED | Según especificación del módulo |

### 23.3 Potenciómetro

| Terminal | Conexión |
|---|---|
| Terminal 1 | 3.3 V |
| Terminal central | GPIO 25 |
| Terminal 3 | GND |

El potenciómetro establece una referencia común para los cuatro controladores.

### 23.4 Pulsadores

| Pulsador | Conexión | Función |
|---|---|---|
| START | GPIO 16 a GND | Iniciar sistema |
| STOP | GPIO 17 a GND | Detener sistema |

Los pulsadores se configuran mediante resistencias internas INPUT_PULLUP.

> **Importante:** No aplicar señales de 5 V directamente a las entradas del ESP32. Verificar la alimentación y retroiluminación del módulo TFT antes de realizar las conexiones.

---

## 24. Configuración del firmware

| Parámetro | Valor |
|---|---|
| Microcontrolador | ESP32 |
| Periodo nominal de control | 50 ms |
| Frecuencia nominal de muestreo | 20 Hz |
| Frecuencia PWM | 5 kHz |
| Resolución PWM | 8 bits |
| Resolución ADC | 12 bits |
| Comunicación serial | 115200 baudios |
| Controladores | 4 simultáneos |
| Pantalla | TFT ILI9341 |
| Escala gráfica | 0–0.65 V |

### 24.1 Frecuencia de muestreo

La frecuencia nominal de muestreo se calcula mediante:

$$
f_s=\frac{1}{T_s}
$$

Considerando:

$$
T_s=0.05\text{ s}
$$

Se obtiene:

$$
f_s=20\text{ Hz}
$$

El programa tiene como objetivo ejecutar los algoritmos de control veinte veces por segundo. La frecuencia efectiva puede verse afectada por la adquisición y actualización gráfica.

### 24.2 Conversión PWM

El ESP32 genera señales PWM con una resolución de ocho bits.

El intervalo digital disponible es:

$$
0\leq PWM\leq255
$$

La conversión del voltaje de control se realiza mediante:

$$
PWM=\operatorname{round}
\left(
255\frac{u}{3.3}
\right)
$$

El voltaje promedio nominal está definido por:

$$
u=3.3\frac{PWM}{255}
$$

Por ejemplo:

| PWM | Voltaje promedio nominal |
|---:|---:|
| 0 | 0 V |
| 64 | 0.83 V |
| 128 | 1.66 V |
| 192 | 2.48 V |
| 255 | 3.30 V |

La acción de control se limita al intervalo de 0 a 3.3 V.

La salida máxima teórica de la planta en equilibrio es:

$$
x_{2,max}=\frac{3.3}{3}=1.1\text{ V}
$$

---

## 25. Instalación de bibliotecas

Para realizar la programación del ESP32 se utilizó Arduino IDE.

### Software necesario

- Arduino IDE.
- Paquete de placas ESP32 de Espressif Systems.
- Adafruit GFX Library.
- Adafruit ILI9341.
- Dependencias requeridas por las bibliotecas.

### Bibliotecas utilizadas

```cpp
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <math.h>
```

### Configuración de la pantalla

```cpp
Adafruit_ILI9341 tft(15, 2, 23, 18, 4, 19);
```

### Configuración de las salidas PWM

```cpp
const int PWM_FREQ = 5000;
const int PWM_RES = 8;
```

La implementación utiliza las funciones PWM disponibles en Arduino ESP32 Core 3.x.

```cpp
ledcAttach(pin, PWM_FREQ, PWM_RES);
ledcWrite(pin, duty);
```

### Procedimiento de instalación

1. Descargar e instalar Arduino IDE.
2. Instalar el paquete ESP32 de Espressif Systems.
3. Instalar las bibliotecas Adafruit GFX y Adafruit ILI9341.
4. Abrir el archivo PIA_ESP32_TFT.ino.
5. Seleccionar la placa ESP32 correspondiente.
6. Seleccionar el puerto de comunicación.
7. Verificar las conexiones eléctricas.
8. Compilar y cargar el programa.
9. Presionar START para iniciar el sistema.

---

## 26. Interfaz gráfica TFT

La pantalla TFT constituye la principal aportación de esta ampliación.

La interfaz gráfica permite visualizar simultáneamente las respuestas experimentales de las cuatro plantas.

### Identificación de colores

| Color | Controlador |
|---|---|
| Cian | Asignación de polos |
| Amarillo | Control integral |
| Verde | LQR |
| Magenta | LQI |
| Rojo | Referencia |

La pantalla muestra:

- Referencia establecida mediante el potenciómetro.
- Salida X2 de asignación de polos.
- Salida X2 del controlador integral.
- Salida X2 del controlador LQR.
- Salida X2 del controlador LQI.
- Estado de funcionamiento.
- Gráficas comparativas.

La escala vertical utilizada es de 0 a 0.65 V.

Esta escala corresponde únicamente a la representación gráfica y no modifica las leyes de control.

### Funcionamiento general

```mermaid
flowchart TD
    A[Inicio] --> B[Configuracion del ESP32]
    B --> C[Inicializar pantalla TFT]
    C --> D[Esperar START]
    D --> E[Leer referencia]
    E --> F[Adquirir estados]
    F --> G[Calcular cuatro controladores]
    G --> H[Aplicar PWM]
    H --> I[Actualizar pantalla TFT]
    I --> J[Enviar datos seriales]
    J --> K{STOP presionado}
    K -->|No| E
    K -->|Si| L[Desactivar PWM]
    L --> D
```

---

## 27. Evidencia fotográfica del prototipo ESP32

Las fotografías del montaje experimental documentan:

- Implementación de las cuatro plantas RC.
- Conexiones del ESP32.
- Integración de la pantalla TFT.
- Funcionamiento de los controladores.
- Visualización simultánea de las respuestas.
- Pruebas realizadas mediante cambios de referencia.

<!--
Agregar las fotografías una vez que se encuentren
disponibles dentro del repositorio.

Ejemplo:

![Montaje ESP32](PIA_ESP32_TFT/images/Montaje_ESP32.jpg)

![Pantalla TFT](PIA_ESP32_TFT/images/Pantalla_TFT.jpg)

![Pruebas experimentales](PIA_ESP32_TFT/images/Pruebas.jpg)
-->

---

## 28. Adquisición de datos experimentales

El programa permite registrar las variables mediante comunicación serial.

La velocidad de comunicación utilizada es:

```text
115200 baudios
```

Cada registro comienza con el identificador DATA y contiene el tiempo, la referencia y los estados y acciones de control de las cuatro plantas.

### Formato de los registros

```csv
DATA,time_s,R,Xe1_1,Y1,U1,Xe1_2,Y2,U2,X13,Y3,U3,X14,Y4,U4
```

### Descripción de las variables

| Variable | Descripción |
|---|---|
| time_s | Tiempo en segundos |
| R | Referencia común |
| Xe1_1 | X1 estimado de asignación de polos |
| Y1 | Salida de asignación de polos |
| U1 | Acción de control de asignación de polos |
| Xe1_2 | X1 estimado del controlador integral |
| Y2 | Salida del controlador integral |
| U2 | Acción de control integral |
| X13 | X1 medido del LQR |
| Y3 | Salida del LQR |
| U3 | Acción de control del LQR |
| X14 | X1 medido del LQI |
| Y4 | Salida del LQI |
| U4 | Acción de control del LQI |

Los datos permiten realizar un análisis posterior de las respuestas experimentales.

---

## 29. Evaluación de la función de costo

Para comparar experimentalmente los cuatro controladores se utilizó un criterio cuadrático común.

La función de costo evaluada fue:

$$
J=\int_0^{t_f}
(x_1^2+5x_2^2+u^2)dt
$$

Donde:

- J representa el costo acumulado.
- X1 representa el primer estado.
- X2 representa el segundo estado.
- U representa la acción de control.
- El factor 5 asigna una ponderación mayor al segundo estado.
- tf representa la duración del registro.

El cálculo numérico se realizó mediante integración trapezoidal.

$$
J\approx
\sum_{k=0}^{N-2}
\frac{q_k+q_{k+1}}{2}
(t_{k+1}-t_k)
$$

Donde:

$$
q_k=x_{1,k}^2+5x_{2,k}^2+u_k^2
$$

### 29.1 Características del registro experimental

| Parámetro | Resultado |
|---|---:|
| Número de muestras | 88 |
| Duración del registro | 141.025 s |
| Intervalo medio entre muestras | 1.621 s |
| Intervalo máximo entre muestras | 1.713 s |
| Número de controladores | 4 |

El intervalo real del registro experimental fue mayor que el periodo nominal del algoritmo de control.

Por esta razón se utilizaron los tiempos registrados para realizar la integración numérica.

### 29.2 Resultados experimentales

| Controlador | Costo experimental J |
|---|---:|
| Asignación de polos | 384.958960 |
| Control integral | 184.074137 |
| LQR | 320.575984 |
| LQI | **140.964600** |

### 29.3 Reducción relativa del costo

Tomando como referencia el controlador de asignación de polos:

$$
Reduccion=
\frac{J_{polos}-J_i}{J_{polos}}
\times100
$$

| Controlador | Reducción relativa |
|---|---:|
| Asignación de polos | 0.0 % |
| Integral | 52.2 % |
| LQR | 16.7 % |
| LQI | 63.4 % |

### 29.4 Comparación de métodos de integración

| Controlador | Suma izquierda | Trapecios | Suma derecha |
|---|---:|---:|---:|
| Polos | 388.166656 | 384.958960 | 381.751263 |
| Integral | 183.019607 | 184.074137 | 185.128667 |
| LQR | 322.359151 | 320.575984 | 318.792816 |
| LQI | 139.766057 | 140.964600 | 142.163142 |

Los tres métodos de integración conservan el mismo orden de los controladores respecto al costo experimental.

### 29.5 Interpretación de resultados

El controlador LQI presentó el menor costo acumulado durante el registro experimental, seguido del controlador integral, LQR y asignación de polos.

Estos resultados corresponden a mediciones obtenidas mediante el prototipo físico y no únicamente mediante simulación.

Sin embargo, el criterio utilizado considera los estados absolutos y el esfuerzo de control, por lo que no representa directamente el error de seguimiento.

El menor costo experimental no demuestra por sí solo que un controlador tenga menor sobreimpulso, menor tiempo de asentamiento o mejor seguimiento de referencia.

---

## 30. Comparación entre Arduino UNO y ESP32

| Característica | Arduino UNO | ESP32 |
|---|---|---|
| Número de plantas | 1 | 4 |
| Controladores | 4 | 4 |
| Ejecución | Individual | Simultánea |
| Pantalla | LCD 16x2 | TFT ILI9341 |
| Resolución ADC | 10 bits | 12 bits |
| Resolución PWM | 8 bits | 8 bits |
| Voltaje nominal de actuación | 5 V | 3.3 V |
| Periodo nominal de control | 20 ms | 50 ms |
| Visualización gráfica local | No | Sí |
| Comunicación serial | Sí | Sí |
| Procesamiento experimental | Scilab | Registro y análisis numérico |

### Diferencia entre las funciones de costo

En el proyecto con Arduino UNO se utilizó una función de costo basada en las desviaciones respecto al equilibrio:

$$
J_{UNO}=
\int_{t_0}^{t_0+15}
\left[
(x_1-2r)^2+
5(x_2-r)^2+
(u-3r)^2
\right]dt
$$

En la implementación con ESP32 se evaluó:

$$
J_{ESP32}=
\int_0^{t_f}
(x_1^2+5x_2^2+u^2)dt
$$

Debido a las diferencias entre los criterios y las duraciones experimentales, los valores de costo de ambos proyectos no deben compararse directamente.

---

## 31. Demostración del funcionamiento

Para realizar una demostración del prototipo se recomienda:

1. Conectar el ESP32 mediante USB.
2. Verificar el funcionamiento de la pantalla TFT.
3. Presionar el botón START.
4. Establecer una referencia de aproximadamente 0.2 V.
5. Observar las cuatro respuestas.
6. Incrementar la referencia a aproximadamente 0.5 V.
7. Comparar el comportamiento de los controladores.
8. Disminuir la referencia.
9. Presionar STOP para finalizar la prueba.

Se recomienda utilizar referencias dentro de la escala gráfica durante la demostración.

<!--
Agregar el enlace del video demostrativo del ESP32
cuando se encuentre disponible en YouTube.
-->

---

## 32. Limitaciones y mejoras futuras

Durante el desarrollo experimental se identificaron aspectos que pueden mejorarse:

- Verificar la temporización efectiva del lazo de control.
- Separar la actualización gráfica de la ejecución de los controladores.
- Implementar protección anti-windup.
- Analizar la influencia de las tolerancias de los componentes.
- Evaluar el efecto de la impedancia de entrada del ADC.
- Validar las ganancias y polos implementados.
- Incrementar la frecuencia efectiva de adquisición de datos.
- Incorporar almacenamiento mediante tarjeta microSD.
- Realizar pruebas repetidas bajo condiciones equivalentes.
- Calcular indicadores de error de seguimiento, sobreimpulso y tiempo de asentamiento.

Estas mejoras permitirían incrementar la precisión de las mediciones y realizar una comparación experimental más completa.

---

## 33. Organización del repositorio

La siguiente estructura se propone para integrar ambas implementaciones dentro del mismo repositorio:

```text
PIA-Control-Optimo-Arduino-UNO/
│
├── README.md
│
├── PIA_Control_Optimo/
│   ├── Fotografia/
│   ├── Graficas/
│   ├── Codigo/
│   ├── Scilab/
│   └── Reporte/
│
└── PIA_ESP32_TFT/
    ├── PIA_ESP32_TFT.ino
    ├── docs/
    ├── images/
    └── data/
```

La organización de la ampliación ESP32 puede adaptarse a los archivos disponibles dentro del repositorio.

---

## 34. Herramientas utilizadas en la ampliación

### Hardware

- ESP32.
- Pantalla TFT ILI9341.
- Protoboard.
- Resistencias.
- Capacitores.
- Potenciómetro.
- Pulsadores.
- Multímetro.
- Cables de conexión.

### Software

- Arduino IDE.
- Bibliotecas Adafruit GFX e ILI9341.
- Scilab.
- Python para procesamiento de datos.
- LaTeX.
- Overleaf.
- Microsoft PowerPoint.
- GitHub.

---

## 35. Conclusiones generales

El desarrollo de ambas implementaciones permitió aplicar los conocimientos adquiridos durante la unidad de aprendizaje Control Óptimo, desde el modelado matemático hasta la implementación física de diferentes estrategias de control.

En la primera implementación se utilizó Arduino UNO para controlar una planta RC de segundo orden mediante cuatro estrategias seleccionables.

Posteriormente, mediante el ESP32, se amplió el proyecto para ejecutar simultáneamente los cuatro controladores sobre plantas independientes.

La incorporación de la pantalla TFT ILI9341 permitió visualizar directamente las respuestas experimentales, facilitando la comparación de los controladores sin depender de una computadora.

Los resultados experimentales del ESP32 mostraron que el controlador LQI presentó el menor costo acumulado bajo el criterio evaluado. Sin embargo, el desempeño depende de las condiciones experimentales, las ponderaciones utilizadas y las características físicas de la planta.

El proyecto permitió integrar conocimientos de electrónica, programación de microcontroladores, sistemas dinámicos, control moderno, observadores de estado y procesamiento de señales.

Además, el prototipo constituye una herramienta didáctica para comprender y demostrar experimentalmente los principios del control moderno y óptimo.

---

## Referencias y agradecimientos

- González Álvarez, Gabriel. Proyecto Integrador de Aprendizaje de Control Óptimo, FIME-UANL, 2026.
- Ogata, Katsuhiko. Ingeniería de control moderna.
- Dorf, Richard C. y Bishop, Robert H. Sistemas de control moderno.
- Documentación oficial de Arduino.
- Documentación oficial de Espressif Systems.
- Documentación de las bibliotecas Adafruit GFX e ILI9341.

### Repositorio de referencia

[Control Óptimo - Gabriel González Álvarez](https://github.com/gabrielgonal-hub/Control-Optimo)

Se reconoce el trabajo de Gabriel González Álvarez como referencia para el modelo y la implementación simultánea de las cuatro estrategias de control.

La integración de la pantalla TFT y el desarrollo de la interfaz gráfica local constituyen la aportación de esta ampliación.

Antes de redistribuir código derivado, deben verificarse las condiciones de licencia del proyecto de referencia.

---

## Autor

**Marco Alexis Sánchez Hernández**

**Matrícula:** 1917797

**Carrera:** Ingeniería en Electrónica y Automatización

**Facultad:** Facultad de Ingeniería Mecánica y Eléctrica (FIME)

**Universidad:** Universidad Autónoma de Nuevo León (UANL)

**Unidad de aprendizaje:** Control Óptimo

**Profesor:** M. C. Miguel Cabrera Quiroz

**Periodo académico:** Agosto - Diciembre 2026

---

*Proyecto Integrador de Aprendizaje — Control Óptimo — FIME UANL.*

*Implementación experimental mediante Arduino UNO y ESP32 con pantalla TFT ILI9341.*

**2026**
