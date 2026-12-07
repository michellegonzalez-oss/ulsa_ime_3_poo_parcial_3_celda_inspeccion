**Preguntas guía: prototipos**
1.- 
    A.-¿Por qué no pueden copiar un dispositivo usando el constructor de copia a través de un
        Dispositivo* ? (Recuerden su experimento de slicing y el ejemplo 06 .)

2.- 
    A.-¿Qué debe regresar clonar() ? 

    B.-¿Quién es el dueño de la copia y quién la libera? 

    C.-¿Puntero crudo o std::unique_ptr ?


3.- 
    A.-¿Un clon debe tener la misma identidad (id) que su prototipo, o una nueva? 

    B.-¿Qué pasaría en el reporte si dos dispositivos de la celda tuvieran el mismo id? 
        (Antes de decidir, revisen cómo el reporte identifica a cada dispositivo y cómo main verifica 
        que el reporte es correcto. Con base en esto, decidan si clonar() recibe o no un parámetro.)

4.-Si clonan una báscula ya calibrada, 
    A.-¿el clon sale calibrado? 

    B.-¿Eso es lo que quieren?

5.-Con herencia múltiple: 
    A.-¿ clonar() se declara en Dispositivo , en Calibrable o en ambas?

    B.-¿Qué tipo regresa en cada caso?

6.- 
    A.-¿Quién es el dueño de los prototipos del catálogo? 

    B.-¿Qué debe pasar si se pide una clave que no existe?

    C.-¿Quién es el dueño de los clones que entrega el catálogo? 

    D.-¿Cuánto tiempo vive cada clon y cuánto tiempo los necesita la celda? 
        (Recuerden que en el tercer parcial la celda usa dispositivos que no le pertenecen (agregación).) 

    E.-¿Mantienen esa decisión o la celda pasa a ser dueña de sus dispositivos?


7.-Si mañana llega un dispositivo nuevo, 
    A.-¿hay que modificar el catálogo?


**Preguntas guía: delegación**
1.-Revisen las inspecciones de todos sus dispositivos. 
    A.-¿Qué parte cambia de un dispositivo a otro y qué parte se repite?
Se repite la estructura: obtener un valor de la pieza (peso, largo, temperatura, defectos), sumarle el desfase si el dispositivo es calibrable, y decidir si se acepta. Lo que cambia entre dispositivos es la regla de decisión: rango [min, max] en la báscula, el láser y el sensor; "exactamente 0" en la cámara; "mínimo" en BasculaMin.
2.-
    A.-¿Esa parte podría ser responsabilidad de otro objeto? 
Sí, un objeto ReglaAceptacion, con dos implementaciones, ReglaRango y ReglaMinima. El dispositivo conserva su papel de medir y la regla se encarga de decidir.
    B.-¿Qué le preguntaría el dispositivo a ese objeto?
acepta(valorMedido): "¿este valor se acepta?". Por ejemplo, la báscula hace regla().acepta(pieza.peso() + desfase_).
3.- ¿Cómo evitan que alguien les pase un colaborador nulo?
* El constructor de Dispositivo lanza std::invalid_argument si la regla es nula.
* setRegla(nullptr) devuelve false y conserva la regla anterior.
Así, regla() nunca es nula y los dispositivos no necesitan revisar nada antes de usarla.
Pregunta 4
    A.-¿Les sirve poder cambiar al colaborador mientras el programa corre? 
 Sí, con setRegla() se puede cambiar un límite o la forma de evaluar sin crear clases ni reconstruir el dispositivo. En las pruebas se cambia la regla de una báscula a ReglaRango(0, 100) y su resultado cambia.
    B.-Si es así, ¿cómo evitan que alguien les pase un colaborador nulo? (Ejemplo 17.)

4.-Cuando se clona un dispositivo que tiene un colaborador, 
    A.-¿el clon comparte al colaborador o tiene su propia copia? 
    B.-¿Qué problema aparece en cada caso? (Ejemplos 10 y 23.)
* Si se compartiera (copia superficial): cambiar la regla de un clon cambiaría la del prototipo y la de todos los demás clones; además, al destruirse uno de ellos se liberaría una regla que los otros siguen usando (doble delete o puntero colgante).
* Con copia profunda: cada clon es independiente, a cambio de copiar un objeto más por clon. La prueba lo verifica: se cambia la regla de un clon y el prototipo conserva la suya.
5.-
    A.-¿Qué tendrían que hacer para lograr lo mismo solo con herencia? 
    Crear una subclase por cada combinación de dispositivo y regla: BasculaRango, BasculaMinima, LaserRango, LaserMinima, etc.
    B.-¿Cuántas clases saldrían? 
        (Esta respuesta es su análisis de ventajas y desventajas.)
        Con 5 dispositivos y 2 reglas, 10 clases concretas, y cada regla o dispositivo nuevo multiplica el número (explosión de clases). Con delegación son 5 dispositivos + 2 reglas = 7 clases concretas (8 con la interfaz ReglaAceptacion), y una regla nueva se agrega una sola vez y sirve para todos.
 
Ventajas
Desventajas
Solo herencia
Sin objetos extra, sin indirección
Muchas clases; la regla es fija: un objeto no puede cambiar de clase en ejecución
Delegación
Menos clases; la regla se cambia en ejecución; se reutiliza
Un objeto más por dispositivo, una llamada extra y hay que clonar también al colaborador