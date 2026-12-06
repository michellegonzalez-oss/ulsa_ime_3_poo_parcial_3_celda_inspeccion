#include "Bascula.h"

#include "ReglaRango.h"

namespace calidad {

Bascula::Bascula(const std::string& id, double pesoMin, double pesoMax, double desfaseFabrica)
    : Dispositivo(id, std::make_unique<ReglaRango>(pesoMin, pesoMax)), desfase_(desfaseFabrica) {}

bool Bascula::calibrar() {
    desfase_ = 0.0;
    return true;
}

std::string Bascula::descripcion() const { return "Bascula"; }

bool Bascula::inspeccionar(const Pieza& pieza) const {
    return regla().acepta(pieza.peso() + desfase_);  // el dispositivo mide, la regla decide
}

std::unique_ptr<Dispositivo> Bascula::clonar(const std::string& nuevoId) const {
    std::unique_ptr<Bascula> copia(new Bascula(*this));  // conserva el desfase actual
    copia->asignarId(nuevoId);
    return copia;
}

}  // namespace calidad