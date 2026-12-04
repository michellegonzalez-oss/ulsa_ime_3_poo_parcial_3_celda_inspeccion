#pragma once

#include <memory>
#include <string>

#include "Calibrable.h"
#include "Dispositivo.h"

namespace calidad {

class CalibradorLaser : public Dispositivo, public Calibrable {
private:
    double desfase_;

    CalibradorLaser(const CalibradorLaser&) = default;  // solo para clonar()

public:
    CalibradorLaser(const std::string& id, double largoMin, double largoMax, double desfaseFabrica);

    bool calibrar() override;
    std::string descripcion() const override;
    bool inspeccionar(const Pieza& pieza) const override;
    std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const override;
};

}