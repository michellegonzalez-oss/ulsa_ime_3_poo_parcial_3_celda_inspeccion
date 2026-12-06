#pragma once

#include <memory>
#include <string>

#include "Calibrable.h"
#include "Dispositivo.h"

namespace calidad {

class Bascula : public Dispositivo, public Calibrable {
private:
    double desfase_;

    Bascula(const Bascula&) = default; 

public:
    Bascula(const std::string& id, double pesoMin, double pesoMax, double desfaseFabrica);

    bool calibrar() override;
    std::string descripcion() const override;
    bool inspeccionar(const Pieza& pieza) const override;
    std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const override;
};

}  // namespace calidad