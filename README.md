# Control de motor PAP con realimentación de posicion

Proyecto de control de un motor paso a paso (PAP) con un driver A4988 y un potenciómetro acoplado al eje como sensor de posición. El firmware se ejecuta en un microcontrolador **ATmega16A** y compara la posición medida con una referencia para mover el motor en la dirección necesaria. El objetivo es obtener un comportamiento similar al de un servomotor usando un motor PAP.

## Hardware

- Microcontrolador ATmega16A.
- Driver de motor paso a paso A4988.
- Motor PAP compatible con el A4988.
- Potenciómetro acoplado mecánicamente al eje del motor para medir su posición.
- Fuentes de alimentación adecuadas para el microcontrolador y el motor.

### Conexiones usadas por el firmware

| ATmega16A | Señal | Conexión |
| --- | --- | --- |
| PC0 | `ENABLE` | `EN` del A4988 (activo en nivel bajo) |
| PC1 | `DIR` | `DIR` del A4988 |
| PC2 | `STEP` | `STEP` del A4988 |
| PA0 / ADC0 | Realimentación | Terminal central (cursor) del potenciómetro |
| GND | Referencia común | GND del potenciómetro y del A4988 |

Conecta los terminales exteriores del potenciómetro a la alimentación y a tierra, respectivamente. La alimentación del motor debe conectarse a la entrada correspondiente del A4988; no alimentes el motor desde los pines del microcontrolador. Comparte la tierra entre el ATmega16A, el driver y el circuito del potenciómetro. Configura el límite de corriente del A4988 según el motor y el driver utilizados.

## Funcionamiento

1. El ADC del ATmega16A lee el potenciómetro por el canal ADC0.
2. La referencia de ángulo se convierte a un valor ADC usando el rango definido por `MIN_POT` y `MAX_POT` en `main.c`.
3. En cada interrupción del temporizador, el firmware compara la lectura con la referencia y una tolerancia (`OFFSET_POT`).
4. Si la posición está fuera de la tolerancia, activa el driver, selecciona el sentido mediante `DIR` y conmuta `STEP`. Dentro de la tolerancia, desactiva el driver.
5. El programa principal posiciona primero el motor a 90° y después recorre repetidamente el rango de 0° a 180° y de vuelta a 0°, con pausas entre movimientos.

Los valores iniciales de calibración del firmware son `MIN_POT = 150`, `MAX_POT = 894` y `OFFSET_POT = 10`. Deben ajustarse al potenciómetro, su acoplamiento mecánico y el recorrido real del montaje. El barrido es la secuencia actualmente programada; no se trata de una interfaz para que el usuario establezca la posición desde el potenciómetro.

El proyecto también inicializa la USART a 74880 baudios y transmite caracteres de estado (`C`, `L` o `R`) durante el control. La configuración de compilación establece `F_CPU = 10000000UL` (10 MHz).

## Compilación

Abre `Motor_PAP_con_retroalimentacion.atsln` con Atmel Studio o Microchip Studio, selecciona la configuración Debug o Release y compila el proyecto para el ATmega16A. El proyecto utiliza AVR-GCC e incluye los módulos de ADC y USART.

## Archivos principales

- `Motor_PAP_con_retroalimentacion/main.c`: inicialización, secuencia de movimiento, temporizador y lógica de realimentación.
- `Motor_PAP_con_retroalimentacion/ADC_Master.c` y `ADC_Master.h`: configuración y lectura del ADC.
- `Motor_PAP_con_retroalimentacion/USART_Master.c` y `USART_Master.h`: comunicación serie y funciones de impresión.
- `Motor_PAP_con_retroalimentacion/Motor_PAP_con_retroalimentacion.cproj`: configuración del proyecto y del microcontrolador.

## Notas

- Comprueba el sentido del potenciómetro y del motor antes de ejecutar el barrido completo. Si la realimentación cambia en sentido contrario al movimiento, corrige el cableado del potenciómetro o la lógica de dirección.
- El rango 0°–180° del programa es una referencia convertida linealmente a cuentas ADC; la precisión depende de la calibración y del montaje mecánico.
- Este repositorio contiene el firmware y la configuración del proyecto. No incluye un esquema eléctrico ni una lista detallada de componentes.
