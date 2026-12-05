#pragma once

#include <memory>
#include <string>

#include "Dispositivo.h"

namespace calidad {

// final: nadie puede heredar de esta clase.
class SensorTemperatura final : public Dispositivo {
private:
    SensorTemperatura(const SensorTemperatura&) = default;  // solo para clonar()

public:
    SensorTemperatura(const std::string& id, double tempMin, double tempMax);

    std::string descripcion() const override;
    bool inspeccionar(const Pieza& pieza) const override;
    std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const override;
};

}  // namespace calidad