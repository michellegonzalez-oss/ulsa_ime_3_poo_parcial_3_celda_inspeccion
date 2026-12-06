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

2.-
    A.-¿Esa parte podría ser responsabilidad de otro objeto? 

    B.-¿Qué le preguntaría el dispositivo a ese objeto?

3.-
    A.-¿Les sirve poder cambiar al colaborador mientras el programa corre? 
    
    B.-Si es así, ¿cómo evitan que alguien les pase un colaborador nulo? (Ejemplo 17.)

4.-Cuando se clona un dispositivo que tiene un colaborador, 
    A.-¿el clon comparte al colaborador o tiene su propia copia? 
    
    B.-¿Qué problema aparece en cada caso? (Ejemplos 10 y 23.)

5.-
    A.-¿Qué tendrían que hacer para lograr lo mismo solo con herencia? 
    
    B.-¿Cuántas clases saldrían? 
        (Esta respuesta es su análisis de ventajas y desventajas.)