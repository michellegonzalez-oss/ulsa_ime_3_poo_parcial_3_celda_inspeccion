**Preguntas guía: prototipos**
1.- 
    A.-¿Por qué no pueden copiar un dispositivo usando el constructor de copia a través de un
        Dispositivo* ? (Recuerden su experimento de slicing y el ejemplo 06 .)
Porque el compilador decide qué constructor de copia usar según el tipo estático del puntero (Dispositivo), no según el tipo real del objeto (Bascula, CamaraVision...). Escribir new Dispositivo(*d) copiaría solo la parte base y se perderían los atributos de la clase derivada (slicing, como en el Experimento 1 y el ejemplo 06). Además, Dispositivo es abstracta, así que ni siquiera se puede crear un objeto de ese tipo; y su constructor de copia es protected, así que nadie fuera de la jerarquía puede copiarlo. La solución es un método virtual (clonar()): cada clase concreta sabe copiarse con su tipo real.

2.- 
    A.-¿Qué debe regresar clonar() ? 
std::unique_ptr<Dispositivo>: un dispositivo nuevo, copia del objeto real, con un id nuevo. Su firma es virtual std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const = 0;. Es const porque no modifica al objeto que se clona.

    B.-¿Quién es el dueño de la copia y quién la libera? 
Quien recibe el clon es su dueño y es quien lo libera. En el proyecto, CatalogoPrototipos::crear() entrega el clon, main lo pasa con std::move a la celda y la celda es la dueña, así que lo libera cuando se destruye.

    C.-¿Puntero crudo o std::unique_ptr ?
std::unique_ptr. Con puntero crudo alguien tendría que acordarse de hacer delete y habría fugas o dobles liberaciones; con unique_ptr la propiedad es única y se libera sola. Tampoco usamos retorno covariante, porque no funciona con unique_ptr.

3.- 
    A.-¿Un clon debe tener la misma identidad (id) que su prototipo, o una nueva? 
Una nueva.

    B.-¿Qué pasaría en el reporte si dos dispositivos de la celda tuvieran el mismo id? 
        (Antes de decidir, revisen cómo el reporte identifica a cada dispositivo y cómo main verifica 
        que el reporte es correcto. Con base en esto, decidan si clonar() recibe o no un parámetro.)
El reporte identifica a cada dispositivo por su id: guarda los rechazos en un std::map<std::string, int> cuya clave es el id. Si dos dispositivos tuvieran el mismo id, sus rechazos se sumarían en una sola línea (por ejemplo, B-01: 4) y el reporte no sería el esperado. Además, main verifica el resultado con operator== contra un reporte esperado que usa ids únicos (B-01, L-01, T-01, V-01, W-01), así que daría Reporte con diferencias. Por eso clonar() sí recibe un parámetro, el id nuevo, y el prototipo del catálogo lleva un id PROTO-... que nunca se usa en la celda.

4.-Si clonan una báscula ya calibrada, 
    A.-¿el clon sale calibrado? 
Sí. El clon copia el estado actual del objeto, incluido desfase_, que está en 0.0 si ya se calibró.

    B.-¿Eso es lo que quieren?
 Sí, porque una copia debe ser fiel al original. Para obtener dispositivos descalibrados, los prototipos del catálogo se registran sin calibrar, con el desfase de fábrica, y cada clon sale de ahí. La prueba lo confirma: un clon calibrado acepta P-02 (15.0 kg), y otro clon nuevo, sin calibrar, la rechaza (15.0 + 0.4 = 15.4 kg).

5.-Con herencia múltiple: 
    A.-¿ clonar() se declara en Dispositivo , en Calibrable o en ambas?
Solo en Dispositivo. Calibrable representa una capacidad (poder calibrarse), no una cosa que se copie. Bascula y CalibradorLaser ya son Dispositivo, y su clonar() copia el objeto completo, incluida la parte Calibrable.

    B.-¿Qué tipo regresa en cada caso?
Declarada en Dispositivo: regresa std::unique_ptr<Dispositivo>.
Si estuviera en Calibrable también, tendría que regresar std::unique_ptr<Calibrable>, con un tipo distinto. Una clase como Bascula tendría dos métodos clonar() con el mismo nombre y parámetros pero distinto tipo de retorno, algo que C++ no permite sobrecargar. Además, el retorno covariante no funciona con unique_ptr. Por eso se declara solo en una base.

6.- 
    A.-¿Quién es el dueño de los prototipos del catálogo? 
El propio catálogo: guarda std::map<std::string, std::unique_ptr<Dispositivo>>.

    B.-¿Qué debe pasar si se pide una clave que no existe?
crear() devuelve nullptr y no rompe el programa. main revisa el resultado: si es nullptr, imprime un mensaje de error y termina con código 1. También hay contiene(clave) para preguntar antes.

    C.-¿Quién es el dueño de los clones que entrega el catálogo? 
La celda (CeldaInspeccion). El catálogo los entrega y se desentiende de ellos; main los traslada con std::move a agregarDispositivo() y la celda los guarda en un std::vector<std::unique_ptr<Dispositivo>>.

    D.-¿Cuánto tiempo vive cada clon y cuánto tiempo los necesita la celda? 
        (Recuerden que en el tercer parcial la celda usa dispositivos que no le pertenecen (agregación).) 
Cada clon vive desde que el catálogo lo crea hasta que la celda se destruye, y la celda lo necesita durante todo el turno, es decir, el mismo tiempo. Los prototipos del catálogo viven mientras exista el catálogo, que es independiente de los clones.

    E.-¿Mantienen esa decisión o la celda pasa a ser dueña de sus dispositivos?
La celda pasa a ser dueña (composición). En el 3er parcial los dispositivos eran variables locales de main y la celda guardaba su dirección. Ahora los clones no tienen otro dueño: si la celda guardara solo punteros crudos o el .get() de un unique_ptr temporal, se destruirían al terminar esa línea y la celda quedaría con punteros colgantes, un error que el compilador no detecta. Con este cambio, la celda sí destruye dispositivos a través de un Dispositivo*, y por eso el destructor virtual deja de ser teórico (pregunta 3 del Experimento 2).

7.-Si mañana llega un dispositivo nuevo, 
    A.-¿hay que modificar el catálogo?
La celda pasa a ser dueña (composición). En el 3er parcial los dispositivos eran variables locales de main y la celda guardaba su dirección. Ahora los clones no tienen otro dueño: si la celda guardara solo punteros crudos o el .get() de un unique_ptr temporal, se destruirían al terminar esa línea y la celda quedaría con punteros colgantes, un error que el compilador no detecta. Con este cambio, la celda sí destruye dispositivos a través de un Dispositivo*, y por eso el destructor virtual deja de ser teórico (pregunta 3 del Experimento 2).

**Preguntas guía: delegación**
1.-Revisen las inspecciones de todos sus dispositivos. 
    A.-¿Qué parte cambia de un dispositivo a otro y qué parte se repite?
    Se repite la estructura: obtener un valor de la pieza (peso, largo, temperatura, defectos), sumarle el desfase si el dispositivo es calibrable, y decidir si se acepta. Lo que cambia entre dispositivos es la regla de decisión: rango [min, max] en la báscula, el láser y el sensor; "exactamente 0" en la cámara; "mínimo" en BasculaMin.

2.-
    A.-¿Esa parte podría ser responsabilidad de otro objeto?
    Sí: un objeto ReglaAceptacion, con dos implementaciones, ReglaRango y ReglaMinima. El dispositivo conserva su papel de medir y la regla se encarga de decidir. 

    B.-¿Qué le preguntaría el dispositivo a ese objeto?
    acepta(valorMedido): "¿este valor se acepta?". Por ejemplo, la báscula hace regla().acepta(pieza.peso() + desfase_).

3.-
    A.-¿Les sirve poder cambiar al colaborador mientras el programa corre? 
    Sí. Con setRegla() se puede cambiar un límite o la forma de evaluar sin crear clases ni reconstruir el dispositivo. En las pruebas se cambia la regla de una báscula a ReglaRango(0, 100) y su resultado cambia.
    
    B.-Si es así, ¿cómo evitan que alguien les pase un colaborador nulo? (Ejemplo 17.)
    El constructor de Dispositivo lanza std::invalid_argument si la regla es nula.
    setRegla(nullptr) devuelve false y conserva la regla anterior.
    Así, regla() nunca es nula y los dispositivos no necesitan revisar nada antes de usarla.


4.-Cuando se clona un dispositivo que tiene un colaborador, 
    A.-¿el clon comparte al colaborador o tiene su propia copia? 
    Tiene su propia copia (copia profunda). El constructor de copia de Dispositivo llama a regla_->clonar(), y cada regla sabe copiarse a sí misma.
    
    B.-¿Qué problema aparece en cada caso? (Ejemplos 10 y 23.)
    Si se compartiera (copia superficial): cambiar la regla de un clon cambiaría la del prototipo y la de todos los demás clones; además, al destruirse uno de ellos se liberaría una regla que los otros siguen usando (doble delete o puntero colgante).
    Con copia profunda: cada clon es independiente, a cambio de copiar un objeto más por clon. La prueba lo verifica: se cambia la regla de un clon y el prototipo conserva la suya.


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