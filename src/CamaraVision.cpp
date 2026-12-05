#include "CamaraVision.h"

#include "ReglaRango.h"

namespace calidad {

// Regla: 0 defectos (rango [0, 0])
CamaraVision::CamaraVision(const std::string& id)
    : Dispositivo(id, std::make_unique<ReglaRango>(0.0, 0.0)) {}

std::string CamaraVision::descripcion() const { return "Camara de vision"; }

bool CamaraVision::inspeccionar(const Pieza& pieza) const {
    return regla().acepta(pieza.defectos());
}

std::unique_ptr<Dispositivo> CamaraVision::clonar(const std::string& nuevoId) const {
    std::unique_ptr<CamaraVision> copia(new CamaraVision(*this));
    copia->asignarId(nuevoId);
    return copia;
}

}  // namespace calidad
