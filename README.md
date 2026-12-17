# Otto DIY MXR — robot bípedo que esquiva obstáculos

Robot bípedo basado en la plataforma abierta [Otto DIY](https://www.ottodiy.com), controlado por un **Arduino Nano**. Camina de forma continua con osciladores sinusoidales, detecta obstáculos con un sensor ultrasónico **HC-SR04**, los esquiva (retrocede y gira) y avisa con un **buzzer**.

**Autores:** Fabrizio Diaz Vega, Jocabed Gonzales Quispe, Vannesa Tarma Chanco, Tomas Sebastian Vilchez Aliaga · Facultad de Ingeniería de Sistemas, Universidad Nacional del Centro del Perú

## Qué hace

1. Al encender, suena una melodía y empieza a caminar.
2. Mide la distancia cada 80 ms. Si hay **2 lecturas seguidas ≤ 15 cm**, se detiene.
3. Hace un gesto de sorpresa con sirena, retrocede 2 ciclos y gira hacia un lado elegido al azar.
4. Mide de nuevo (mediana de 3 lecturas). Si hay más de 25 cm libres, suena un aviso y sigue; si no, repite hasta 4 intentos.

El diagrama completo está en `docs/diagrama_flujo_otto.png`.

## Materiales

Ver [`hardware/lista_materiales.md`](hardware/lista_materiales.md). Resumen: Arduino Nano, 4 servos, HC-SR04, buzzer pasivo, baterías, interruptor y piezas impresas en 3D (`hardware/stl/`).

## Conexiones

| Elemento | Pin |
|---|---|
| Servo pie izquierdo | D4 |
| Servo pie derecho | D5 |
| Servo pierna izquierda | D6 |
| Servo pierna derecha | D7 |
| HC-SR04 TRIG | D8 |
| HC-SR04 ECHO | D9 |
| Buzzer | D10 |

Esquema: [`hardware/esquema_conexion.png`](hardware/esquema_conexion.png). Todos los GND deben estar unidos. Los servos se alimentan con una fuente regulada de 5 V y no desde el pin del Nano.

> ⚠️ Desconecta la alimentación externa antes de conectar el cable USB al computador.

## Cómo armarlo y ponerlo a funcionar

1. Imprime las piezas de `hardware/stl/` y conecta todo según el esquema.
2. Abre `firmware/otto_calibrar_90/otto_calibrar_90.ino` en el Arduino IDE y súbelo al Nano. Los 4 servos quedarán en 90°.
3. Con los servos en 90°, **monta las piernas y pies en posición recta**. Corrige pequeñas desalineaciones con el vector `trim` y anótalas en [`docs/calibracion.md`](docs/calibracion.md).
4. Abre `firmware/otto_final/otto_final.ino`, copia tus valores de `trim` y súbelo.
5. Pruébalo primero sosteniéndolo en el aire y luego en el piso.

Librería necesaria: `Servo` (incluida en el Arduino IDE). Placa: *Arduino Nano* (ajusta el procesador según tu clon: ATmega328P o *Old Bootloader*).

## Parámetros ajustables (`otto_final.ino`)

| Parámetro | Valor | Qué hace |
|---|---|---|
| `SENTIDO` | 1 | Cambia a -1 si camina hacia atrás |
| `AMP_PIE` | 20 | Inclinación de los pies (grados) |
| `AMP_PIERNA` | 30 | Largo del paso (grados) |
| `PERIODO` | 1100 | Duración de un ciclo de marcha (ms); menor = más rápido |
| `DIST_ALERTA` | 15 | Distancia para detectar obstáculo (cm) |
| `DIST_LIBRE` | 25 | Distancia para considerar el camino despejado (cm) |
| `CONFIRMACION` | 2 | Lecturas seguidas necesarias para confirmar el obstáculo |
| `trim[4]` | 0 | Corrección fina de cada servo

## Limitaciones conocidas

- El sensor es frontal y de cono estrecho: no ve objetos laterales ni muy delgados.
- Puede fallar con superficies blandas o inclinadas.
- No conoce su posición ni planifica rutas; en espacios cerrados puede girar repetidamente.
- El rendimiento de la marcha baja cuando disminuye el voltaje de la fuente.

## Documentación

- Informe técnico: [`docs/informe.pdf`](docs/informe.pdf) (fuente en LaTeX: `docs/informe.tex`)
- Decisiones de diseño: [`docs/registro_decisiones.md`](docs/registro_decisiones.md)
- Uso de IA generativa: [`bitacora_ia.md`](bitacora_ia.md)

## Licencias

- Código (`firmware/`) y documentación: MIT (ver `LICENSE`).
- Piezas 3D: ver [`hardware/stl/README.md`]
