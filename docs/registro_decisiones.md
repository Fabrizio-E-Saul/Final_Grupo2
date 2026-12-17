# Registro de decisiones de diseño

## Versión inicial → versión actual

La primera versión usaba 0° como posición de reposo. Eso causaba tres problemas:

- Los servos solo podían moverse hacia un lado, por lo que el paso era muy limitado.
- Retroceder repetía la misma secuencia que avanzar, así que en la práctica no cambiaba el sentido.
- Los giros eran poses fijas, y el sensor se leía una sola vez antes de cada secuencia de pasos, sin vigilar durante la caminata.

## Decisiones

| Decisión | Motivo |
|---|---|
| Centro de los servos en **90°** | Permite oscilar a ambos lados y cambiar el sentido solo con el desfase |
| Marcha con **osciladores sinusoidales** | Movimiento continuo y suave; avanzar, retroceder y girar solo cambian parámetros |
| Entrada suave a la postura inicial | Evita saltos bruscos al comenzar cada ciclo |
| Lectura del sensor cada **80 ms** con tiempo límite de ~6 ms | No frena la caminata |
| **2 lecturas seguidas** para confirmar obstáculo | Reduce falsas alarmas por ruido |
| **Mediana de 3 lecturas** al evaluar el camino | Descarta valores erróneos aislados |
| Umbral de **15 cm** para detectar y **25 cm** para liberar | Margen (histéresis) para no oscilar justo en el límite |
| Giro hacia un lado **al azar**, hasta 4 intentos | Evita quedar siempre atrapado girando al mismo lado |
| Modo de calibración separado | Permite montar las piezas en posición neutra |
| Sonidos distintos por estado | Se entiende qué está haciendo el robot sin mirar el código |
