#pragma once

namespace calidad {

class ReporteTurno {
private:
    int inspeccionadas_ = 0;
    int aceptadas_ = 0;
    int rechazadas_ = 0;

public:
    // 1. Constructor por defecto (reporte vacio, todo en 0)
    ReporteTurno() = default;

    // 2. Constructor con valores fijos (para el reporte esperado)
    ReporteTurno(int inspeccionadas, int aceptadas, int rechazadas)
        : inspeccionadas_(inspeccionadas),
          aceptadas_(aceptadas),
          rechazadas_(rechazadas) {}

    // 3. Registrar una pieza (igual que antes)
    void registrarPieza(bool fueAceptada);

    // 4. Getters (igual que antes)
    int inspeccionadas() const { return inspeccionadas_; }
    int aceptadas()      const { return aceptadas_; }
    int rechazadas()     const { return rechazadas_; }

    // 5. Comparacion entre dos reportes
    bool operator==(const ReporteTurno& otro) const {
        return inspeccionadas_ == otro.inspeccionadas_ &&
               aceptadas_      == otro.aceptadas_      &&
               rechazadas_     == otro.rechazadas_;
    }

    bool operator!=(const ReporteTurno& otro) const {
        return !(*this == otro);
    }
};

}  // namespace calidad



