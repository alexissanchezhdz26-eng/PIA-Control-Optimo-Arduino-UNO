# PIA - Control Óptimo

## Implementación y comparación de controladores en plantas RC de segundo orden mediante Arduino UNO y ESP32 con pantalla TFT

![Arduino](https://img.shields.io/badge/Arduino-UNO-00979D?logo=arduino&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-Espressif-E7352C)
![Scilab](https://img.shields.io/badge/Scilab-Simulacion-blue)
![Control](https://img.shields.io/badge/Control-LQR%20%7C%20LQI-green)
![FIME](https://img.shields.io/badge/UANL-FIME-006633)
![Periodo](https://img.shields.io/badge/Periodo-2026-orange)

**Universidad Autónoma de Nuevo León (UANL)**  
**Facultad de Ingeniería Mecánica y Eléctrica (FIME)**  
**Carrera:** Ingeniería en Electrónica y Automatización  
**Unidad de aprendizaje:** Control Óptimo  
**Profesor:** M. C. Miguel Cabrera Quiroz  
**Periodo:** Agosto - Diciembre 2026  

**Alumno:** Marco Alexis Sánchez Hernández  
**Matrícula:** 1917797  

---

## Índice

- [Descripción general](#1-descripción-general)
- [Objetivos](#2-objetivos)
- [Modelo matemático](#3-modelo-matemático)
- [Controlabilidad y observabilidad](#4-controlabilidad-y-observabilidad)
- [Condiciones de equilibrio](#5-condiciones-de-equilibrio)
- [Parte I: Arduino UNO](#parte-i-implementación-con-arduino-uno)
- [Parte II: ESP32 y TFT](#parte-ii-implementación-con-esp32-y-pantalla-tft)
- [Comparación de implementaciones](#25-comparación-de-implementaciones)
- [Limitaciones y mejoras futuras](#26-limitaciones-y-mejoras-futuras)
- [Conclusiones generales](#29-conclusiones-generales)
- [Autor](#autor)

---

## 1. Descripción general

El presente Producto Integrador de Aprendizaje consiste en el diseño, simulación, implementación física y evaluación experimental de diferentes estrategias de control aplicadas a plantas eléctricas RC de segundo orden.

El proyecto se divide en dos implementaciones principales.

### Primera implementación: Arduino UNO

Se desarrolló un sistema de control utilizando una planta RC de segundo orden, un Arduino UNO y una pantalla LCD de 16x2 caracteres.

El sistema permite seleccionar individualmente cuatro estrategias de control:

1. Regulador lineal cuadrático (LQR).
2. Asignación de polos.
3. Control con acción integral.
4. Regulador lineal cuadrático con acción integral (LQI).

Se realizaron simulaciones en Scilab y pruebas experimentales sobre el circuito físico.

### Segunda implementación: ESP32

Como ampliación del proyecto se desarrolló un sistema utilizando cuatro plantas RC independientes, un ESP32 y una pantalla TFT ILI9341 de 2.8 pulgadas.

Esta implementación permite ejecutar simultáneamente los cuatro controladores y visualizar gráficamente sus respuestas sin depender de una computadora.

La finalidad es comparar el comportamiento dinámico, el seguimiento de referencia y el esfuerzo de control de las diferentes estrategias.

---

## 2. Objetivos

### Objetivo general

Diseñar, implementar y evaluar diferentes estrategias de control moderno aplicadas a plantas RC de segundo orden, utilizando Arduino UNO y ESP32 como plataformas de adquisición y control.

### Objetivos específicos

- Obtener el modelo matemático de la planta RC.
- Representar el sistema mediante ecuaciones de estado.
- Analizar la controlabilidad y observabilidad.
- Diseñar controladores mediante asignación de polos.
- Implementar controladores con acción integral.
- Implementar los controladores LQR y LQI.
- Realizar simulaciones mediante Scilab.
- Implementar físicamente las plantas eléctricas.
- Adquirir experimentalmente las variables de estado.
- Generar acciones de control mediante PWM.
- Evaluar diferentes indicadores de desempeño.
- Desarrollar una interfaz gráfica mediante una pantalla TFT.
- Comparar simultáneamente las cuatro estrategias de control.

---

## 3. Modelo matemático

### 3.1 Planta RC de segundo orden

La planta está constituida por tres resistencias y dos capacitores.

Los capacitores representan elementos independientes de almacenamiento de energía, por lo que el circuito cuenta con dos variables de estado.

### Diagrama eléctrico

```text
                 R1                R2
PWM (u) ------/\/\/\/----+------/\/\/\/----+---- X2
                         |                |
                        X1                +---- R3 ---- GND
                         |                |
                        C1               C2
                         |                |
                        GND              GND
```

### Componentes nominales por planta

| Componente | Valor |
|---|---|
| R1 | 1 MΩ |
| R2 | 1 MΩ |
| R3 | 1 MΩ |
| C1 | 1 µF |
| C2 | 1 µF |

### Variables del sistema

| Variable | Descripción |
|---|---|
| x1 | Voltaje del primer capacitor |
| x2 | Voltaje del segundo capacitor |
| u | Voltaje promedio de actuación PWM |
| y | Salida controlada |
| r | Referencia deseada |
| e | Error de seguimiento |
| z | Integral del error |
| t | Tiempo |
| K | Ganancia de realimentación |
| Ki | Ganancia integral |
| J | Índice de desempeño |

La salida que se desea controlar corresponde al voltaje del segundo capacitor.

$$
y=x_2
$$

### 3.2 Ley de Ohm

$$
I=\frac{V}{R}
$$

### 3.3 Corriente de un capacitor

$$
i_C=C\frac{dv}{dt}
$$

### 3.4 Aplicación de Kirchhoff en el nodo X1

Aplicando la ley de corrientes de Kirchhoff:

$$
\frac{u-x_1}{R_1}
=
\frac{x_1-x_2}{R_2}
+
C_1\dot{x}_1
$$

Despejando la derivada:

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

### 3.5 Aplicación de Kirchhoff en el nodo X2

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

### 3.6 Ecuaciones diferenciales

El modelo matemático nominal de la planta queda definido por:

$$
\dot{x}_1=-2x_1+x_2+u
$$

$$
\dot{x}_2=x_1-2x_2
$$

$$
y=x_2
$$

Las derivadas representan la velocidad de cambio de los voltajes de los capacitores respecto al tiempo.

### 3.7 Representación en espacio de estados

$$
\dot{x}=Ax+Bu
$$

$$
y=Cx+Du
$$

Donde:

$$
x=
\begin{bmatrix}
x_1\\
x_2
\end{bmatrix}
$$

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
| D | Transmisión directa de la entrada a la salida |

### 3.8 Función de transferencia

$$
G(s)=C(sI-A)^{-1}B+D
$$

Sustituyendo las matrices:

$$
G(s)=\frac{1}{s^2+4s+3}
$$

Los polos en lazo abierto son:

$$
s_1=-1
$$

$$
s_2=-3
$$

Debido a que ambos polos se encuentran en el semiplano izquierdo, el sistema nominal continuo es asintóticamente estable.

---

## 4. Controlabilidad y observabilidad

### 4.1 Controlabilidad

La matriz de controlabilidad se define mediante:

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

$$
\operatorname{rank}(\mathcal{C})=2
$$

Por lo tanto, el sistema es completamente controlable.

### 4.2 Observabilidad

La matriz de observabilidad se define mediante:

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

$$
\operatorname{rank}(\mathcal{O})=2
$$

Por lo tanto, el sistema es completamente observable.

| Propiedad | Rango | Resultado |
|---|---:|---|
| Controlabilidad | 2 | Controlable |
| Observabilidad | 2 | Observable |

---

## 5. Condiciones de equilibrio

En estado estacionario, las derivadas de los estados son iguales a cero.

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

De la segunda ecuación diferencial:

$$
0=x_1-2x_2
$$

Se obtiene:

$$
x_{1,eq}=2r
$$

Sustituyendo en la primera ecuación:

$$
0=-2(2r)+r+u
$$

Por lo tanto:

$$
u_{eq}=3r
$$

Las condiciones nominales de equilibrio son:

$$
x_{1,eq}=2r
$$

$$
x_{2,eq}=r
$$

$$
u_{eq}=3r
$$

### Ejemplo práctico

Para una referencia de 0.50 V:

| Variable | Valor teórico |
|---|---:|
| Referencia | 0.50 V |
| X1 | 1.00 V |
| X2 | 0.50 V |
| U | 1.50 V |

Estos valores corresponden al modelo nominal en estado estacionario.

---

# Parte I. Implementación con Arduino UNO

## 6. Descripción del sistema

La primera implementación consiste en una planta RC de segundo orden controlada mediante Arduino UNO.

El microcontrolador adquiere los estados de la planta, calcula la acción de control y genera una señal PWM.

Una pantalla LCD de 16x2 caracteres permite visualizar las variables del sistema.

### 6.1 Materiales utilizados

| Cantidad | Componente |
|---:|---|
| 1 | Arduino UNO |
| 3 | Resistencias de 1 MΩ |
| 2 | Capacitores de 1 µF |
| 1 | Resistencia de 1 kΩ |
| 1 | Capacitor de 10 µF |
| 1 | Pantalla LCD 1602A |
| 1 | Potenciómetro de referencia |
| 1 | Potenciómetro para contraste LCD |
| 3 | Pulsadores |
| 1 | Protoboard |
| Varios | Cables de conexión |

La resistencia de 1 kΩ y el capacitor de 10 µF corresponden al filtro PWM utilizado en esta implementación.

---

## 7. Controladores implementados en Arduino UNO

### 7.1 Control LQR

El regulador lineal cuadrático permite obtener una ley de control mediante la minimización de una función de costo.

Para seguimiento de referencia se consideran las desviaciones respecto al equilibrio.

$$
\tilde{x}=x-x_{eq}
$$

$$
\tilde{u}=u-u_{eq}
$$

La función de costo está definida por:

$$
J=\int_0^\infty
\left(
\tilde{x}^{T}Q\tilde{x}
+
\tilde{u}^{T}R\tilde{u}
\right)dt
$$

Las matrices de ponderación utilizadas son:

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

La ganancia óptima se calcula mediante:

$$
K=R^{-1}B^TP
$$

La ganancia implementada es:

$$
K_{LQR}=
\begin{bmatrix}
0.41421356&0.41421356
\end{bmatrix}
$$

### 7.2 Asignación de polos

Este método permite modificar la ubicación de los polos del sistema en lazo cerrado mediante realimentación de estados.

$$
A_{LC}=A-BK
$$

La ganancia utilizada es:

$$
K_P=
\begin{bmatrix}
1&1
\end{bmatrix}
$$

### 7.3 Control con acción integral

La acción integral permite reducir errores persistentes de seguimiento.

$$
e=r-x_2
$$

$$
\dot{z}=r-x_2
$$

Las ganancias implementadas son:

$$
K_I=
\begin{bmatrix}
0.8&2.35
\end{bmatrix}
$$

$$
k_i=3
$$

### 7.4 Control LQI

El controlador LQI combina el diseño cuadrático con una acción integral del error.

Las ganancias implementadas son:

$$
K_{LQI}=
\begin{bmatrix}
0.71101988&1.17481439
\end{bmatrix}
$$

$$
k_i=1.41421356
$$

### 7.5 Comparación de ganancias

| Controlador | K1 | K2 | Ki |
|---|---:|---:|---:|
| LQR | 0.4142 | 0.4142 | 0 |
| Polos | 1.0000 | 1.0000 | 0 |
| Integral | 0.8000 | 2.3500 | 3.0000 |
| LQI | 0.7110 | 1.1748 | 1.4142 |

### 7.6 Ley de control

La ley de control implementada considera las condiciones de equilibrio.

$$
u=3r-k_1(x_1-2r)-k_2(x_2-r)+k_iI
$$

Donde:

$$
I(t)=\int_0^t(r-x_2)d\tau
$$

La acción de control se limita al intervalo de 0 a 5 V y se convierte en una señal PWM de ocho bits.

---

## 8. Conexiones del Arduino UNO

### 8.1 Conexiones principales

| Elemento | Pin Arduino |
|---|---|
| Salida PWM | D5 |
| Estado X1 | A0 |
| Estado X2 | A1 |
| Referencia | A2 |
| Botón START | D7 |
| Botón STOP | D8 |
| Botón RESET | D9 |

### 8.2 Pantalla LCD 1602A

| Pin LCD | Arduino |
|---|---|
| RS | D12 |
| E | D11 |
| D4 | D6 |
| D5 | D4 |
| D6 | D3 |
| D7 | D2 |
| RW | GND |
| VSS | GND |
| VDD | 5 V |
| VO | Potenciómetro de contraste |

Todas las conexiones deben compartir una referencia común de tierra.

### 8.3 Configuración del sistema

| Parámetro | Valor |
|---|---|
| Periodo nominal de muestreo | 20 ms |
| Resolución ADC | 10 bits |
| Resolución PWM | 8 bits |
| Comunicación serial | 115200 baudios |
| Referencia de trabajo | 0 a 1 V |
| Actuación nominal | 0 a 5 V |

---

## 9. Evidencia fotográfica del prototipo Arduino UNO

### 9.1 Montaje completo

![Montaje completo del sistema](PIA_Control_Optimo/Fotografia/01_Montaje_Completo.jpg.jpeg)

**Figura 1.** Montaje del sistema con Arduino UNO, protoboard y componentes electrónicos.

### 9.2 Circuito RC de segundo orden

![Circuito RC](PIA_Control_Optimo/Fotografia/02_Circuito_RC.jpg.jpeg)

**Figura 2.** Implementación física de la planta RC.

### 9.3 Pantalla LCD funcionando

![Pantalla LCD](PIA_Control_Optimo/Fotografia/03_LCD_Funcionando.jpg.jpeg)

**Figura 3.** Visualización de las variables de operación mediante la pantalla LCD.

### 9.4 Implementación experimental

![Implementación experimental](PIA_Control_Optimo/Fotografia/04_Implementacion.jpg.jpeg)

**Figura 4.** Evidencia del prototipo utilizado durante las pruebas experimentales.

---

## 10. Adquisición de datos experimentales

El programa de Arduino permite registrar las variables del sistema mediante comunicación serial.

### Formato CSV

```csv
t_ms,modo,r,x1,x2,u,pwm
```

| Variable | Descripción |
|---|---|
| t_ms | Tiempo en milisegundos |
| modo | Controlador seleccionado |
| r | Referencia |
| x1 | Estado intermedio |
| x2 | Salida de la planta |
| u | Acción de control |
| pwm | Valor PWM |

### Comandos disponibles

| Comando | Función |
|---|---|
| 1 | Seleccionar LQR |
| 2 | Seleccionar polos |
| 3 | Seleccionar integral |
| 4 | Seleccionar LQI |
| s | Iniciar sistema |
| x | Detener sistema |
| z | Reiniciar sistema |
| p | Visualización PLOT |
| c | Registro CSV |

---

## 11. Simulación y procesamiento mediante Scilab

Scilab fue utilizado para analizar el modelo matemático, verificar las propiedades del sistema, diseñar los controladores y procesar las señales experimentales.

Las actividades realizadas incluyen:

- Representación en espacio de estados.
- Cálculo de controlabilidad.
- Cálculo de observabilidad.
- Diseño de ganancias de realimentación.
- Resolución de la ecuación de Riccati.
- Simulación de las respuestas.
- Comparación de acciones de control.
- Procesamiento de datos experimentales.
- Cálculo de indicadores de desempeño.

Las referencias utilizadas durante las pruebas fueron:

- 0.30 V.
- 0.50 V.
- 0.80 V.

---

## 12. Resultados experimentales Arduino UNO

### 12.1 Error absoluto medio (MAE)

$$
MAE=\frac{1}{N}\sum_{k=1}^{N}|e_k|
$$

| Controlador | 0.30 V | 0.50 V | 0.80 V |
|---|---:|---:|---:|
| LQR | 0.0505 | 0.0342 | 0.0443 |
| Polos | 0.0326 | 0.0219 | 0.0308 |
| Integral | **0.0244** | **0.0212** | **0.0151** |
| LQI | 0.0276 | 0.0214 | 0.0275 |

### 12.2 Raíz del error cuadrático medio (RMSE)

$$
RMSE=
\sqrt{\frac{1}{N}\sum_{k=1}^{N}e_k^2}
$$

| Controlador | 0.30 V | 0.50 V | 0.80 V |
|---|---:|---:|---:|
| LQR | 0.0713 | 0.0438 | 0.0638 |
| Polos | 0.0579 | 0.0442 | 0.0339 |
| Integral | **0.0496** | 0.0344 | **0.0196** |
| LQI | 0.0529 | **0.0306** | 0.0328 |

### 12.3 Error estacionario estimado

| Controlador | 0.30 V | 0.50 V | 0.80 V |
|---|---:|---:|---:|
| LQR | 0.0252 | 0.0163 | -0.0223 |
| Polos | 0.0121 | 0.0040 | -0.0305 |
| Integral | -0.0013 | 0.0001 | 0.0019 |
| LQI | -0.0035 | -0.0082 | -0.0014 |

Los indicadores se obtuvieron a partir de las señales experimentales procesadas mediante Scilab, utilizando ventanas de análisis y filtrado de mediana.

### Interpretación

- El controlador integral presentó el menor MAE en las tres referencias.
- El controlador LQI presentó el menor RMSE para la referencia de 0.50 V.
- Los controladores con acción integral mostraron errores estacionarios estimados pequeños.
- Las diferencias dependen de las condiciones físicas y experimentales.

---

## 13. Gráficas comparativas Arduino UNO

### 13.1 Comparación de respuestas X2

![Comparación de respuestas X2](PIA_Control_Optimo/Graficas/Comparativo/FINAL_Comparacion_X2.png)

**Figura 5.** Comparación de las respuestas experimentales de salida X2.

### 13.2 Comparación de acciones de control

![Comparación de acciones de control](PIA_Control_Optimo/Graficas/Comparativo/FINAL_Comparacion_Control.png)

**Figura 6.** Comparación de las acciones de control aplicadas a la planta RC.

### 13.3 Comparación de errores

![Comparación de errores](PIA_Control_Optimo/Graficas/Comparativo/FINAL_Comparacion_Error.png)

**Figura 7.** Comparación de los errores de seguimiento.

El error se define como:

$$
e(t)=r(t)-x_2(t)
$$

### 13.4 Referencias experimentales alineadas

![Referencias experimentales](PIA_Control_Optimo/Graficas/Comparativo/FINAL_Comparacion_Referencias.png)

**Figura 8.** Referencias experimentales alineadas para los cuatro controladores.

---

## 14. Índice de desempeño cuadrático experimental

Para comparar el comportamiento de los cuatro controladores se calculó un índice de desempeño cuadrático utilizando los registros experimentales del Arduino UNO.

$$
J=\int_{t_0}^{t_0+15}
\left[
(x_1-2r)^2+
5(x_2-r)^2+
(u-3r)^2
\right]dt
$$

El cálculo se realizó mediante integración trapezoidal, utilizando ventanas de 15 segundos y un filtro de mediana de 11 muestras.

### Resultados

| Controlador | J (0.30 V) | J (0.50 V) | J (0.80 V) |
|---|---:|---:|---:|
| LQR | **1.04599** | **0.98149** | 1.02471 |
| Asignación de polos | 1.28652 | 1.03305 | 0.71675 |
| Integral | 1.96003 | 1.00845 | **0.42347** |
| LQI | 1.45719 | 1.00288 | 0.64864 |

### Análisis

El controlador LQR presentó el menor costo experimental para las referencias de 0.30 V y 0.50 V.

Para la referencia de 0.80 V, el controlador integral obtuvo el menor costo.

Los resultados muestran que el desempeño depende de la referencia y de las condiciones experimentales.

Los valores corresponden a ventanas experimentales finitas y no representan el costo teórico de horizonte infinito del diseño LQR.

---

## 15. Video demostrativo Arduino UNO

En el siguiente video se presenta el desarrollo del PIA, incluyendo el modelo matemático, los controladores, las simulaciones y la demostración física del prototipo.

[![Video demostrativo Arduino UNO](https://img.youtube.com/vi/IIXk6Os-Q8M/0.jpg)](https://www.youtube.com/watch?v=IIXk6Os-Q8M)

[Ver presentación y demostración en YouTube](https://www.youtube.com/watch?v=IIXk6Os-Q8M)

---

# Parte II. Implementación con ESP32 y pantalla TFT

## 16. Origen y aportación del proyecto

Como ampliación del PIA original se desarrolló una implementación utilizando un ESP32, cuatro plantas RC independientes y una pantalla TFT ILI9341.

Esta implementación toma como referencia el proyecto desarrollado por Gabriel González Álvarez, estudiante de la Facultad de Ingeniería Mecánica y Eléctrica.

### Repositorio de referencia

[Control Óptimo - Gabriel González Álvarez](https://github.com/gabrielgonal-hub/Control-Optimo)

Del proyecto de referencia se retomaron elementos del modelo matemático, la estructura de los controladores y la implementación simultánea de las cuatro plantas.

### Aportación personal

La aportación de esta ampliación consiste en integrar una pantalla TFT ILI9341 de 2.8 pulgadas y desarrollar una interfaz gráfica local.

Las principales características incorporadas son:

- Visualización simultánea de los cuatro controladores.
- Representación gráfica de las salidas experimentales.
- Visualización de la referencia.
- Identificación de los controladores mediante colores.
- Visualización numérica de voltajes.
- Funcionamiento sin depender de una computadora para observar las gráficas.
- Registro experimental mediante comunicación serial.
- Evaluación experimental de una función de costo común.
- Desarrollo de una herramienta didáctica para Control Óptimo.

---

## 17. Materiales utilizados ESP32

| Cantidad | Componente |
|---:|---|
| 1 | ESP32 |
| 1 | Pantalla TFT ILI9341 de 2.8 pulgadas |
| 12 | Resistencias de 1 MΩ |
| 8 | Capacitores de 1 µF |
| 1 | Potenciómetro |
| 2 | Pulsadores |
| 1 | Protoboard |
| 1 | Cable USB |
| Varios | Cables de conexión |

Cada planta utiliza tres resistencias y dos capacitores.

Las cuatro plantas tienen la misma topología y los mismos valores nominales.

### Distribución de las plantas

| Planta | Controlador |
|---|---|
| Planta 1 | Asignación de polos |
| Planta 2 | Control integral |
| Planta 3 | LQR |
| Planta 4 | LQI |

---

## 18. Arquitectura del sistema

```mermaid
flowchart TD
    R[Potenciometro de referencia] --> ESP[ESP32]
    START[Boton START] --> ESP
    STOP[Boton STOP] --> ESP

    ESP --> C1[Asignacion de polos]
    ESP --> C2[Control integral]
    ESP --> C3[LQR]
    ESP --> C4[LQI]

    C1 --> P1[Planta RC 1]
    C2 --> P2[Planta RC 2]
    C3 --> P3[Planta RC 3]
    C4 --> P4[Planta RC 4]

    P1 --> ESP
    P2 --> ESP
    P3 --> ESP
    P4 --> ESP

    ESP --> TFT[Pantalla TFT ILI9341]
    ESP --> CSV[Registro experimental]
```

El ESP32 realiza la adquisición de los estados, el cálculo de los controladores, la generación de señales PWM y la actualización de la interfaz gráfica.

Las cuatro plantas funcionan simultáneamente y utilizan una referencia común.

---

## 19. Controladores implementados en ESP32

Las ganancias y leyes de control de esta implementación deben distinguirse de las utilizadas en Arduino UNO.

### 19.1 Asignación de polos

La asignación de polos permite seleccionar la dinámica deseada del sistema mediante realimentación de estados.

$$
A_{LC}=A-BK
$$

La ley de control implementada es:

$$
u=K_pr-K_1\hat{x}_1-K_2\hat{x}_2
$$

Donde:

- Kp representa la ganancia de referencia.
- K1 y K2 representan las ganancias de realimentación.
- r representa la referencia.
- Los estados con sombrero representan valores estimados.

En esta planta se mide físicamente X2 y se utiliza un observador para estimar los estados.

### 19.2 Observador de Luenberger

El observador permite estimar las variables internas del sistema utilizando el modelo matemático y la salida medida.

$$
\dot{\hat{x}}=
A\hat{x}+Bu+L(y-C\hat{x})
$$

Donde:

| Variable | Descripción |
|---|---|
| x estimado | Vector de estados estimados |
| A | Matriz dinámica |
| B | Matriz de entrada |
| C | Matriz de salida |
| L | Ganancia del observador |
| y | Salida medida |
| u | Entrada de control |

El término:

$$
y-C\hat{x}
$$

representa la diferencia entre la salida medida y la salida estimada.

La dinámica del error de estimación está definida por:

$$
\dot{e}_o=(A-LC)e_o
$$

El observador se utiliza en las plantas correspondientes a asignación de polos y control integral.

### 19.3 Control integral

El controlador integral incorpora un estado adicional para acumular el error de seguimiento.

$$
e(t)=r(t)-x_2(t)
$$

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

La integral se aproxima numéricamente mediante el método de Euler.

$$
z[k+1]=z[k]+T_s(r[k]-x_2[k])
$$

En el firmware:

```cpp
X0_2 += Tseg * (R - Y2);
```

La acción integral permite reducir errores persistentes de seguimiento, siempre que el sistema sea estable y no permanezca saturado.

### 19.4 Control LQR

El regulador lineal cuadrático busca minimizar un índice de desempeño.

$$
J=\int_0^\infty
(x^TQx+u^TRu)dt
$$

Para el diseño nominal de regulación:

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

La matriz Q pondera los estados y R penaliza el esfuerzo de control.

La ecuación algebraica de Riccati es:

$$
A^TP+PA-PBR^{-1}B^TP+Q=0
$$

La solución nominal es:

$$
P=
\begin{bmatrix}
0.41421356&0.41421356\\
0.41421356&1.41421356
\end{bmatrix}
$$

La ganancia se obtiene mediante:

$$
K=R^{-1}B^TP
$$

Por lo tanto:

$$
K_{LQR}=
\begin{bmatrix}
0.41421356&0.41421356
\end{bmatrix}
$$

Para seguimiento de referencia se utiliza una compensación adicional:

$$
u=K_pr-K_1x_1-K_2x_2
$$

En esta implementación se miden físicamente los dos estados.

### 19.5 Control LQI

El controlador LQI incorpora un estado integral al diseño cuadrático.

El vector aumentado de estados es:

$$
x_a=
\begin{bmatrix}
z\\
x_1\\
x_2
\end{bmatrix}
$$

Donde:

$$
\dot{z}=r-x_2
$$

El modelo aumentado está definido por:

$$
\dot{x}_a=A_ax_a+B_au+E_ar
$$

Con:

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

Estos valores corresponden a las ganancias implementadas. Su optimalidad respecto a un criterio cuadrático aumentado requiere una validación independiente.

### 19.6 Comparación de controladores

| Controlador | Principio | Integral | Observador |
|---|---|---|---|
| Polos | Selección de dinámica | No | Sí |
| Integral | Asignación de polos con integral | Sí | Sí |
| LQR | Optimización cuadrática | No | No |
| LQI | Diseño cuadrático aumentado | Sí | No |

---

## 20. Conexiones del ESP32

### 20.1 Conexiones de las plantas

| Controlador | PWM | X1 | X2 |
|---|---|---|---|
| Polos | GPIO 13 | Estimado | GPIO 33 |
| Integral | GPIO 14 | Estimado | GPIO 32 |
| LQR | GPIO 27 | GPIO 35 | GPIO 34 |
| LQI | GPIO 26 | GPIO 39 | GPIO 36 |

Las cuatro plantas comparten tierra con el ESP32.

Los nodos X1 y X2 de diferentes plantas no deben conectarse entre sí.

### 20.2 Pantalla TFT ILI9341

La pantalla utiliza el protocolo de comunicación SPI.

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

Las conexiones correspondientes a la pantalla táctil y al lector microSD no son necesarias para el funcionamiento actual.

### 20.3 Potenciómetro

| Terminal | Conexión |
|---|---|
| Terminal 1 | 3.3 V |
| Terminal central | GPIO 25 |
| Terminal 3 | GND |

### 20.4 Pulsadores

| Pulsador | Conexión |
|---|---|
| START | GPIO 16 a GND |
| STOP | GPIO 17 a GND |

Los pulsadores se configuran mediante resistencias internas INPUT_PULLUP.

> [!WARNING]
> Las entradas del ESP32 no deben recibir directamente señales de 5 V. Verificar la alimentación de la pantalla TFT según las especificaciones del módulo utilizado.

---

## 21. Configuración y programación del ESP32

### 21.1 Parámetros del firmware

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
| Actuación nominal | 0 a 3.3 V |
| Escala gráfica | 0 a 0.65 V |

### 21.2 Frecuencia de muestreo

$$
f_s=\frac{1}{T_s}
$$

$$
T_s=0.05\text{ s}
$$

$$
f_s=20\text{ Hz}
$$

El programa tiene como objetivo ejecutar los algoritmos de control veinte veces por segundo.

La frecuencia efectiva puede verse afectada por las operaciones de adquisición y actualización gráfica.

### 21.3 Conversión PWM

La señal PWM cuenta con una resolución de ocho bits.

$$
0\leq PWM\leq255
$$

La conversión se realiza mediante:

$$
PWM=\operatorname{round}
\left(
\frac{u}{3.3}\times255
\right)
$$

El voltaje promedio nominal es:

$$
u=3.3\frac{PWM}{255}
$$

| PWM | Voltaje promedio nominal |
|---:|---:|
| 0 | 0 V |
| 64 | 0.83 V |
| 128 | 1.66 V |
| 192 | 2.48 V |
| 255 | 3.30 V |

La acción de control se limita al intervalo de 0 a 3.3 V.

La máxima salida nominal en equilibrio es:

$$
x_{2,max}=\frac{3.3}{3}=1.1\text{ V}
$$

### 21.4 Bibliotecas utilizadas

```cpp
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <math.h>
```

### 21.5 Configuración de la pantalla

```cpp
Adafruit_ILI9341 tft(15, 2, 23, 18, 4, 19);
```

### 21.6 Configuración de pines

```cpp
#define X2_1 33
#define X2_2 32

#define X1_3 35
#define X2_3 34

#define X1_4 39
#define X2_4 36

#define REF_PIN 25

#define PWM1 13
#define PWM2 14
#define PWM3 27
#define PWM4 26

#define BTN_ON 16
#define BTN_OFF 17
```

### 21.7 Parámetros principales

```cpp
const unsigned long TS = 50;
const float Tseg = 0.05f;

const int PWM_FREQ = 5000;
const int PWM_RES = 8;
```

La implementación utiliza las funciones PWM disponibles en Arduino ESP32 Core 3.x.

```cpp
ledcAttach(pin, PWM_FREQ, PWM_RES);
ledcWrite(pin, duty);
```

### 21.8 Instalación del programa

1. Instalar Arduino IDE.
2. Instalar el paquete ESP32 de Espressif Systems.
3. Instalar Adafruit GFX Library.
4. Instalar Adafruit ILI9341.
5. Instalar las dependencias requeridas.
6. Abrir el archivo PIA_ESP32_TFT.ino.
7. Seleccionar la placa ESP32 correspondiente.
8. Seleccionar el puerto de comunicación.
9. Verificar las conexiones eléctricas.
10. Compilar y cargar el programa.
11. Presionar START para iniciar el sistema.

### Recursos oficiales

- [Arduino IDE](https://www.arduino.cc/en/software)
- [Arduino ESP32](https://docs.espressif.com/projects/arduino-esp32/en/latest/)
- [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library)
- [Adafruit ILI9341](https://github.com/adafruit/Adafruit_ILI9341)
- [Scilab](https://www.scilab.org/)

---

## 22. Interfaz gráfica TFT

La pantalla TFT ILI9341 constituye la principal aportación de esta ampliación.

La interfaz permite visualizar simultáneamente las cuatro respuestas experimentales.

### Identificación de colores

| Color | Controlador |
|---|---|
| 🔵 Cian | Asignación de polos |
| 🟡 Amarillo | Control integral |
| 🟢 Verde | LQR |
| 🟣 Magenta | LQI |
| 🔴 Rojo | Referencia |

### Información visualizada

- Referencia establecida.
- Salida X2 de asignación de polos.
- Salida X2 del controlador integral.
- Salida X2 del controlador LQR.
- Salida X2 del controlador LQI.
- Estado de funcionamiento.
- Gráficas comparativas.

La escala vertical utilizada es de 0 a 0.65 V.

Esta escala corresponde únicamente a la representación gráfica y no modifica las leyes de control.

### 22.1 Diagrama de funcionamiento

```mermaid
flowchart TD
    A[Inicio] --> B[Configurar ESP32]
    B --> C[Inicializar pantalla TFT]
    C --> D[Esperar START]
    D --> E[Leer referencia]
    E --> F[Adquirir estados]
    F --> G[Actualizar observadores]
    G --> H[Calcular controladores]
    H --> I[Aplicar PWM]
    I --> J[Actualizar pantalla]
    J --> K[Registrar datos]
    K --> L{STOP presionado}
    L -->|No| E
    L -->|Si| M[Desactivar PWM]
    M --> D
```

### 22.2 Evidencia fotográfica ESP32

La evidencia fotográfica corresponde al montaje de las cuatro plantas RC, el ESP32, la pantalla TFT y las pruebas experimentales.

<!--
Agregar las siguientes imágenes cuando estén disponibles
dentro del repositorio:

![Montaje ESP32](PIA_ESP32_TFT/images/Montaje_ESP32.jpg)

![Circuitos RC](PIA_ESP32_TFT/images/Plantas_RC.jpg)

![Pantalla TFT funcionando](PIA_ESP32_TFT/images/Pantalla_TFT.jpg)

![Pruebas experimentales](PIA_ESP32_TFT/images/Pruebas.jpg)
-->

---

## 23. Adquisición de datos experimentales ESP32

El ESP32 permite enviar las variables experimentales mediante comunicación serial.

La velocidad utilizada es de 115200 baudios.

### Formato de registro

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
| U3 | Acción de control LQR |
| X14 | X1 medido del LQI |
| Y4 | Salida del LQI |
| U4 | Acción de control LQI |

### Registro experimental analizado

```text
PIA_ESP32_20261121_222306.csv
```

Los datos fueron obtenidos mediante la implementación física de las cuatro plantas RC sobre protoboard.

---

## 24. Resultados experimentales ESP32

### 24.1 Función de costo

Para comparar los cuatro controladores se utilizó un criterio cuadrático común.

$$
J=\int_0^{t_f}
(x_1^2+5x_2^2+u^2)dt
$$

Donde:

- J representa el costo acumulado.
- X1 representa el primer estado.
- X2 representa el segundo estado.
- U representa la acción de control.
- El factor 5 representa la ponderación del segundo estado.
- tf representa la duración del registro experimental.

La función de costo considera los estados absolutos y el esfuerzo de control.

### 24.2 Integración trapezoidal

El costo experimental se calculó utilizando los tiempos reales del registro.

$$
q_k=x_{1,k}^2+5x_{2,k}^2+u_k^2
$$

$$
J\approx
\sum_{k=0}^{N-2}
\frac{q_k+q_{k+1}}{2}
(t_{k+1}-t_k)
$$

### 24.3 Características del registro

| Parámetro | Resultado |
|---|---:|
| Número de muestras | 88 |
| Duración del registro | 141.025 s |
| Intervalo medio | 1.621 s |
| Intervalo máximo | 1.713 s |
| Controladores evaluados | 4 |

El intervalo real entre registros fue mayor que el periodo nominal del algoritmo de control.

Por esta razón se utilizaron los tiempos registrados para calcular el costo experimental.

### 24.4 Resultados de la función de costo

| Controlador | Costo experimental J |
|---|---:|
| Asignación de polos | 384.958960 |
| Control integral | 184.074137 |
| LQR | 320.575984 |
| LQI | **140.964600** |

### 24.5 Representación comparativa

```text
Asignacion de polos  | ###################################### 384.959

Control integral     | ##################                     184.074

LQR                  | ################################       320.576

LQI                  | ##############                         140.965
```

### 24.6 Reducción relativa del costo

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
| LQI | **63.4 %** |

### 24.7 Verificación mediante métodos de integración

| Controlador | Suma izquierda | Trapecios | Suma derecha |
|---|---:|---:|---:|
| Polos | 388.166656 | 384.958960 | 381.751263 |
| Integral | 183.019607 | 184.074137 | 185.128667 |
| LQR | 322.359151 | 320.575984 | 318.792816 |
| LQI | 139.766057 | 140.964600 | 142.163142 |

Los tres métodos de integración conservan el mismo orden de los controladores respecto al costo experimental.

### 24.8 Interpretación

El controlador LQI presentó el menor costo acumulado durante el registro experimental, seguido del controlador integral, LQR y asignación de polos.

Estos resultados corresponden a datos obtenidos mediante el prototipo físico.

En las plantas de asignación de polos y control integral, X1 corresponde al estado estimado mediante el observador.

En las plantas LQR y LQI, X1 corresponde a una medición física.

Esta diferencia debe considerarse durante la interpretación de los resultados.

> [!IMPORTANT]
> El menor costo experimental no significa necesariamente que el controlador LQI tenga menor error de seguimiento, menor sobreimpulso o menor tiempo de asentamiento. Los resultados corresponden exclusivamente al criterio evaluado y a las condiciones del experimento.

---

## 25. Comparación de implementaciones

| Característica | Arduino UNO | ESP32 |
|---|---|---|
| Número de plantas | 1 | 4 |
| Controladores | 4 | 4 |
| Ejecución | Individual | Simultánea |
| Pantalla | LCD 16x2 | TFT ILI9341 |
| Resolución ADC | 10 bits | 12 bits |
| Resolución PWM | 8 bits | 8 bits |
| Actuación nominal | 5 V | 3.3 V |
| Periodo nominal | 20 ms | 50 ms |
| Observadores implementados | No | Sí |
| Visualización gráfica local | No | Sí |
| Comunicación serial | Sí | Sí |
| Implementación física | Sí | Sí |

### Diferencia entre las funciones de costo

En Arduino UNO se utilizó una función de costo basada en las desviaciones respecto al equilibrio.

$$
J_{UNO}=
\int_{t_0}^{t_0+15}
\left[
(x_1-2r)^2+
5(x_2-r)^2+
(u-3r)^2
\right]dt
$$

En el ESP32 se utilizó una función de costo basada en los estados absolutos y el esfuerzo de control.

$$
J_{ESP32}=
\int_0^{t_f}
(x_1^2+5x_2^2+u^2)dt
$$

Debido a las diferencias entre los criterios y las duraciones de los registros, los valores numéricos de ambos proyectos no deben compararse directamente.

---

## 26. Limitaciones y mejoras futuras

Durante el desarrollo experimental se identificaron diferentes aspectos que pueden mejorarse.

- Verificar la temporización efectiva del algoritmo de control.
- Separar la actualización gráfica de los cálculos de control.
- Implementar mecanismos anti-windup.
- Analizar las tolerancias de los componentes.
- Evaluar la influencia de las corrientes de fuga.
- Analizar el efecto de la impedancia de entrada del ADC.
- Incrementar la frecuencia efectiva de adquisición.
- Validar las ganancias y los polos implementados.
- Incorporar almacenamiento mediante microSD.
- Realizar pruebas repetidas bajo condiciones equivalentes.
- Incorporar indicadores de tiempo de asentamiento.
- Evaluar el sobreimpulso.
- Calcular el error de seguimiento para las cuatro plantas.
- Desarrollar una interfaz gráfica más completa.
- Incorporar comunicación inalámbrica mediante WiFi.

Estas mejoras permitirían incrementar la precisión de las mediciones y realizar una comparación experimental más completa.

---

## 27. Demostración y presentación académica

La ampliación con ESP32 fue desarrollada como una aplicación didáctica de los conceptos estudiados durante la unidad de aprendizaje Control Óptimo.

La presentación académica incluye:

- Descripción del proyecto.
- Objetivos.
- Origen y aportación.
- Montaje físico.
- Modelo matemático.
- Leyes de Kirchhoff.
- Representación en espacio de estados.
- Asignación de polos.
- Observador de Luenberger.
- Control integral.
- Control LQR.
- Ecuación de Riccati.
- Control LQI.
- Conexiones del ESP32.
- Interfaz gráfica TFT.
- Resultados experimentales.
- Demostración física.
- Conclusiones.

### Procedimiento de demostración

1. Conectar el ESP32 mediante USB.
2. Verificar el funcionamiento de la pantalla TFT.
3. Presionar START.
4. Establecer una referencia de aproximadamente 0.2 V.
5. Observar las cuatro respuestas.
6. Incrementar la referencia a aproximadamente 0.5 V.
7. Comparar el comportamiento de los controladores.
8. Disminuir la referencia.
9. Presionar STOP para finalizar.

<!--
Agregar aquí el enlace al video demostrativo del ESP32
cuando se encuentre disponible en YouTube.
-->

---

## 28. Organización del repositorio

La siguiente estructura se propone para organizar ambas implementaciones dentro del mismo repositorio.

```text
PIA-Control-Optimo-Arduino-UNO/
│
├── README.md
│
├── PIA_Control_Optimo/
│   │
│   ├── Fotografia/
│   ├── Graficas/
│   │   └── Comparativo/
│   ├── Codigo/
│   ├── Scilab/
│   └── Reporte/
│
└── PIA_ESP32_TFT/
    │
    ├── PIA_ESP32_TFT.ino
    ├── docs/
    ├── images/
    └── data/
```

La organización de la ampliación puede adaptarse a los archivos disponibles en el repositorio.

### Herramientas utilizadas

#### Hardware

- Arduino UNO.
- ESP32.
- Pantalla LCD 1602A.
- Pantalla TFT ILI9341.
- Protoboard.
- Resistencias.
- Capacitores.
- Potenciómetros.
- Pulsadores.
- Multímetro.
- Cables de conexión.

#### Software

- Arduino IDE.
- Scilab.
- Python.
- LaTeX.
- Overleaf.
- Microsoft PowerPoint.
- GitHub.
- Adafruit GFX Library.
- Adafruit ILI9341.

---

## 29. Conclusiones generales

El desarrollo del presente Producto Integrador de Aprendizaje permitió aplicar los conocimientos adquiridos durante la unidad de aprendizaje Control Óptimo, desde el modelado matemático hasta la implementación física de diferentes estrategias de control.

La primera implementación mediante Arduino UNO permitió controlar una planta RC de segundo orden utilizando cuatro estrategias seleccionables.

Las simulaciones realizadas mediante Scilab facilitaron el análisis de las propiedades del sistema y el procesamiento de los registros experimentales.

Los resultados obtenidos con Arduino UNO mostraron que el controlador integral presentó el menor error absoluto medio en las tres referencias evaluadas.

Por otra parte, el controlador LQR presentó el menor costo cuadrático experimental para las referencias de 0.30 V y 0.50 V.

Posteriormente, mediante la implementación con ESP32, se amplió el proyecto para ejecutar simultáneamente los cuatro controladores sobre plantas independientes.

La incorporación de la pantalla TFT ILI9341 permitió visualizar las respuestas experimentales sin depender de una computadora.

En el registro experimental del ESP32, el controlador LQI presentó el menor costo acumulado bajo el criterio cuadrático evaluado.

Sin embargo, los resultados no representan una comparación universal de los controladores, debido a que el desempeño depende de las condiciones experimentales, las ponderaciones utilizadas y las características físicas de las plantas.

El proyecto permitió integrar conocimientos de electrónica, programación de microcontroladores, sistemas dinámicos, control moderno, observadores de estado, optimización y procesamiento de señales.

Finalmente, ambas implementaciones constituyen herramientas didácticas que permiten comprender y demostrar experimentalmente los principios del control moderno y óptimo.

---

## Referencias

- Ogata, Katsuhiko. Ingeniería de control moderna.
- Dorf, Richard C. y Bishop, Robert H. Sistemas de control moderno.
- González Álvarez, Gabriel. Producto Integrador de Aprendizaje de Control Óptimo. FIME-UANL, 2026.
- Documentación oficial de Arduino.
- Documentación oficial de Espressif Systems.
- Documentación oficial de Scilab.
- Documentación de Adafruit GFX.
- Documentación de Adafruit ILI9341.
- Material académico de la unidad de aprendizaje Control Óptimo, FIME-UANL.

---

## Agradecimientos

Se reconoce el trabajo desarrollado por Gabriel González Álvarez como referencia para la ampliación del proyecto mediante ESP32.

[Repositorio original de Gabriel González Álvarez](https://github.com/gabrielgonal-hub/Control-Optimo)

La incorporación de la pantalla TFT ILI9341, el desarrollo de la interfaz gráfica local y la documentación de las pruebas experimentales de esta ampliación constituyen las aportaciones del presente trabajo.

También se agradece al M. C. Miguel Cabrera Quiroz por los conocimientos impartidos durante la unidad de aprendizaje Control Óptimo.

---

## Uso académico

Este repositorio tiene una finalidad educativa y documenta el desarrollo experimental del Producto Integrador de Aprendizaje.

Antes de redistribuir código derivado del proyecto de referencia deben verificarse sus condiciones de licencia y conservarse los créditos correspondientes.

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

### GitHub

[Marco Alexis Sánchez Hernández](https://github.com/alexissanchezhdz26-eng)

### Proyecto

[PIA - Control Óptimo](https://github.com/alexissanchezhdz26-eng/PIA-Control-Optimo-Arduino-UNO)

---

**Universidad Autónoma de Nuevo León**

**Facultad de Ingeniería Mecánica y Eléctrica**

*Producto Integrador de Aprendizaje — Control Óptimo.*

*Implementación experimental mediante Arduino UNO y ESP32 con pantalla TFT ILI9341.*

**2026**
