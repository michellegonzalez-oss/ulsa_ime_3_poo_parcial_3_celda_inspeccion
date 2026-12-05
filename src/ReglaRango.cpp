#include "ReglaRango.h"

namespace calidad {

ReglaRango::ReglaRango(double min, double max) : min_(min), max_(max) {}

bool ReglaRango::acepta(double valorMedido) const {
    return valorMedido >= min_ && valorMedido <= max_;
}

std::string ReglaRango::descripcion() const {
    return "rango [" + std::to_string(min_) + ", " + std::to_string(max_) + "]";
}

std::unique_ptr<ReglaAceptacion> ReglaRango::clonar() const {
    return std::make_unique<ReglaRango>(*this);
}

}  // namespace calidad
