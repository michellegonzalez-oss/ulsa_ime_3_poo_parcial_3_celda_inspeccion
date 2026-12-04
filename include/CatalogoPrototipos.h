#pragma once

#include <map>
#include <memory>
#include <string>

#include "Dispositivo.h"

namespace calidad {

// Registro de prototipos. El catalogo es duenio de los prototipos y entrega clones.
// Solo el lugar donde se registran conoce los tipos concretos: agregar un dispositivo
// nuevo NO obliga a modificar esta clase.
class CatalogoPrototipos {
private:
    std::map<std::string, std::unique_ptr<Dispositivo>> prototipos_;

public:
    // Registra (o reemplaza) el prototipo de la clave. Ignora prototipos nulos.
    void registrar(const std::string& clave, std::unique_ptr<Dispositivo> prototipo);

    bool contiene(const std::string& clave) const;

    // Devuelve un clon con el id indicado, o nullptr si la clave no existe.
    std::unique_ptr<Dispositivo> crear(const std::string& clave, const std::string& id) const;
};

}  // namespace calidad