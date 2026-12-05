#pragma once

#include <memory>
#include <string>

#include "Dispositivo.h"

namespace calidad {

// Dispositivo de la prueba de extensibilidad: rechaza piezas de menos de pesoMin kg.
class BasculaMin : public Dispositivo {
private:
    BasculaMin(const BasculaMin&) = default;  // solo para clonar()

public:
    BasculaMin(const std::string& id, double pesoMin);

    std::string descripcion() const override;
    bool inspeccionar(const Pieza& pieza) const override;
    std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const override;
};

}  // namespace calidad
