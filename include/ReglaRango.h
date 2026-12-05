#pragma once

#include "ReglaAceptacion.h"

namespace calidad {

// Acepta si min <= valor <= max (limites incluidos).
class ReglaRango final : public ReglaAceptacion {
private:
    double min_;
    double max_;

public:
    ReglaRango(double min, double max);

    bool acepta(double valorMedido) const override;
    std::string descripcion() const override;
    std::unique_ptr<ReglaAceptacion> clonar() const override;
};

}  // namespace calidad
