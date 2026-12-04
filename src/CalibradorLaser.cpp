#include "CalibradorLaser.h"
#include "ReglaRango.h"

namespace calidad {

CalibradorLaser::CalibradorLaser(const std::string& id, double largoMin, double largoMax,
                                 double desfaseFabrica)
    : Dispositivo(id, std::make_unique<ReglaRango>(largoMin, largoMax)),
      desfase_(desfaseFabrica) {}

bool CalibradorLaser::calibrar() {
    desfase_ = 0.0;
    return true;
}

std::string CalibradorLaser::descripcion() const { return "Calibrador laser"; }

bool CalibradorLaser::inspeccionar(const Pieza& pieza) const {
    return regla().acepta(pieza.largo() + desfase_);
}

std::unique_ptr<Dispositivo> CalibradorLaser::clonar(const std::string& nuevoId) const {
    std::unique_ptr<CalibradorLaser> copia(new CalibradorLaser(*this));
    copia->asignarId(nuevoId);
    return copia;
}

}