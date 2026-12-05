#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "Bascula.h"
#include "BasculaMin.h"
#include "CalibradorLaser.h"
#include "CamaraVision.h"
#include "CatalogoPrototipos.h"
#include "CeldaInspeccion.h"
#include "DatosTurno.h"
#include "ReporteTurno.h"
#include "SensorTemperatura.h"

int main() {
    // 1. Unico lugar que conoce los tipos concretos: el registro de prototipos.
    //    (Los ids "PROTO-..." no se usan: cada clon recibe su id al crearse.)
    calidad::CatalogoPrototipos catalogo;
    catalogo.registrar("bascula", std::make_unique<calidad::Bascula>("PROTO-B", 10.0, 15.0, 0.4));
    catalogo.registrar("laser", std::make_unique<calidad::CalibradorLaser>("PROTO-L", 49.5, 50.5, -0.3));
    catalogo.registrar("camara", std::make_unique<calidad::CamaraVision>("PROTO-V"));
    catalogo.registrar("temperatura", std::make_unique<calidad::SensorTemperatura>("PROTO-T", 20.0, 35.0));
    catalogo.registrar("bascula-min", std::make_unique<calidad::BasculaMin>("PROTO-W", 11.0));

    // 2. La celda se arma con clones: aqui ya no aparece ningun tipo concreto.
    const std::vector<std::pair<std::string, std::string>> plan = {
        {"bascula", "B-01"}, {"laser", "L-01"}, {"camara", "V-01"},
        {"temperatura", "T-01"}, {"bascula-min", "W-01"}};

    calidad::CeldaInspeccion celda;
    for (const auto& [clave, id] : plan) {
        auto clon = catalogo.crear(clave, id);
        if (!clon) {
            std::cerr << "Clave de prototipo inexistente: " << clave << '\n';
            return 1;
        }
        celda.agregarDispositivo(std::move(clon));
    }

    // 3. Turno
    celda.iniciarTurno();
    for (const calidad::Pieza& pieza : calidad::piezasDelTurno()) {
        celda.procesar(pieza);
    }

    // 4. Reporte
    std::cout << '\n' << celda.reporte();

    // 5. Reporte esperado: los 4 dispositivos originales (6 aceptadas) mas W-01, que ademas
    //    rechaza P-08 (ya rechazada) y P-10 (10.5 kg < 11.0): 5 aceptadas, 7 rechazadas.
    calidad::ReporteTurno esperado(
        12, 5, {{"B-01", 2}, {"L-01", 2}, {"T-01", 2}, {"V-01", 2}, {"W-01", 2}});
    std::cout << (celda.reporte() == esperado ? "Reporte correcto" : "Reporte con diferencias")
              << '\n';
    return 0;
}
