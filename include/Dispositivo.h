#pragma once

#include <memory>
#include <string>

#include "Pieza.h"
#include "ReglaAceptacion.h"

namespace calidad {

// Clase abstracta: contrato de cualquier dispositivo de la celda.
//  - Prototipo: clonar() devuelve una copia profunda con un id nuevo.
//  - Delegacion: la decision de aceptar un valor medido se delega en una ReglaAceptacion.
class Dispositivo {
private:
    std::string id_;
    std::unique_ptr<ReglaAceptacion> regla_;  // el dispositivo es duenio de su regla

protected:
    // Constructor de copia protegido: las derivadas lo usan en clonar(), pero nadie
    // puede copiar un Dispositivo desde fuera (evita el slicing). Copia profunda de la regla.
    Dispositivo(const Dispositivo& otro);

    void asignarId(const std::string& id) { id_ = id; }
    const ReglaAceptacion& regla() const { return *regla_; }  // nunca nula

public:
    // Lanza std::invalid_argument si la regla es nula.
    Dispositivo(const std::string& id, std::unique_ptr<ReglaAceptacion> regla);
    virtual ~Dispositivo() = default;  // la celda destruye via Dispositivo*

    Dispositivo& operator=(const Dispositivo&) = delete;

    const std::string& id() const { return id_; }

    // Cambia la regla en ejecucion. Devuelve false (y no cambia nada) si la regla es nula.
    bool setRegla(std::unique_ptr<ReglaAceptacion> regla);

    virtual std::string descripcion() const = 0;
    virtual bool inspeccionar(const Pieza& pieza) const = 0;
    virtual std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const = 0;
};

}  // namespace calidad