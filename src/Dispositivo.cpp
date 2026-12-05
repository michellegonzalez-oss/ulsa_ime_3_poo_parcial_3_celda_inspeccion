#include "Dispositivo.h"

#include <stdexcept>
#include <utility>

namespace calidad {

Dispositivo::Dispositivo(const std::string& id, std::unique_ptr<ReglaAceptacion> regla)
    : id_(id), regla_(std::move(regla)) {
    if (!regla_) {
        throw std::invalid_argument("Dispositivo " + id + ": la regla no puede ser nula");
    }
}

Dispositivo::Dispositivo(const Dispositivo& otro)
    : id_(otro.id_), regla_(otro.regla_->clonar()) {}

bool Dispositivo::setRegla(std::unique_ptr<ReglaAceptacion> regla) {
    if (!regla) {
        return false;
    }
    regla_ = std::move(regla);
    return true;
}

}  // namespace calidad