#include "SensorTemperatura.h"

#include "ReglaRango.h"

namespace calidad {

SensorTemperatura::SensorTemperatura(const std::string& id, double tempMin, double tempMax)
    : Dispositivo(id, std::make_unique<ReglaRango>(tempMin, tempMax)) {}

std::string SensorTemperatura::descripcion() const { return "Sensor temperatura"; }

bool SensorTemperatura::inspeccionar(const Pieza& pieza) const {
    return regla().acepta(pieza.temperatura());
}

std::unique_ptr<Dispositivo> SensorTemperatura::clonar(const std::string& nuevoId) const {
    std::unique_ptr<SensorTemperatura> copia(new SensorTemperatura(*this));
    copia->asignarId(nuevoId);
    return copia;
}

}  // namespace calidad