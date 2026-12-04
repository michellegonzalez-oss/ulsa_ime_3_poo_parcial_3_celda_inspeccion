#include "CatalogoPrototipos.h"

#include <utility>

namespace calidad {

void CatalogoPrototipos::registrar(const std::string& clave,
                                   std::unique_ptr<Dispositivo> prototipo) {
    if (prototipo) {
        prototipos_[clave] = std::move(prototipo);
    }
}

bool CatalogoPrototipos::contiene(const std::string& clave) const {
    return prototipos_.find(clave) != prototipos_.end();
}

std::unique_ptr<Dispositivo> CatalogoPrototipos::crear(const std::string& clave,
                                                       const std::string& id) const {
    auto it = prototipos_.find(clave);
    if (it == prototipos_.end()) {
        return nullptr;
    }
    return it->second->clonar(id);
}

}  // namespace calidad