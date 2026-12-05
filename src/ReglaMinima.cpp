#include "ReglaMinima.h"

namespace calidad {

ReglaMinima::ReglaMinima(double min) : min_(min) {}

bool ReglaMinima::acepta(double valorMedido) const { return valorMedido >= min_; }

std::string ReglaMinima::descripcion() const {
    return "minimo " + std::to_string(min_);
}

std::unique_ptr<ReglaAceptacion> ReglaMinima::clonar() const {
    return std::make_unique<ReglaMinima>(*this);
}

}