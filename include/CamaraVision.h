#pragma once

#include <memory>
#include <string>

#include "Dispositivo.h"

namespace calidad {

class CamaraVision : public Dispositivo {
private:
    CamaraVision(const CamaraVision&) = default;  // solo para clonar()

public:
    explicit CamaraVision(const std::string& id);

    std::string descripcion() const override;
    bool inspeccionar(const Pieza& pieza) const override;
    std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const override;
};

}  // namespace calidad
