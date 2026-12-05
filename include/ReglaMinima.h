#pragma once

#include "ReglaAceptacion.h"

namespace calidad {

// Acepta si valor >= min.
class ReglaMinima final : public ReglaAceptacion {
private:
    double min_;

public:
    explicit ReglaMinima(double min);

    bool acepta(double valorMedido) const override;
    std::string descripcion() const override;
    std::unique_ptr<ReglaAceptacion> clonar() const override;
};

}