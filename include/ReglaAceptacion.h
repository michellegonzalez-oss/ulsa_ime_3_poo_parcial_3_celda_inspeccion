#pragma once

#include <memory>
#include <string>

namespace calidad {

// Colaborador al que los dispositivos delegan la decision "este valor medido, se acepta?".
// Interfaz (Strategy): se puede cambiar en ejecucion y se clona junto con el dispositivo.
class ReglaAceptacion {
public:
    virtual ~ReglaAceptacion() = default;

    virtual bool acepta(double valorMedido) const = 0;
    virtual std::string descripcion() const = 0;
    virtual std::unique_ptr<ReglaAceptacion> clonar() const = 0;
};

}  // namespace calidad