#include "BasculaMin.h"

#include "ReglaMinima.h"

namespace calidad {

BasculaMin::BasculaMin(const std::string& id, double pesoMin)
    : Dispositivo(id, std::make_unique<ReglaMinima>(pesoMin)) {}

std::string BasculaMin::descripcion() const { return "Bascula minima"; }

bool BasculaMin::inspeccionar(const Pieza& pieza) const {
    return regla().acepta(pieza.peso());
}

std::unique_ptr<Dispositivo> BasculaMin::clonar(const std::string& nuevoId) const {
    std::unique_ptr<BasculaMin> copia(new BasculaMin(*this));
    copia->asignarId(nuevoId);
    return copia;
}

}  // namespace calidad
