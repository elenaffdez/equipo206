#ifndef POLITICAS_RESERVA_H
#define POLITICAS_RESERVA_H

#include "reserva.h"
#include <optional>
#include <string>
#include <vector>

// conflicto: incompatibilidad de recursos ya comprobada por el llamador.
bool TienePrioridadUCO(const Reserva& solicitud, bool esUCO,
                      const Reserva& otra, bool otraEsUCO,
                      bool conflicto);

// Datos de intercambio, no una nueva entidad del dominio.
struct CandidatoTecnico {
    std::string id;
    bool apto; // Habilitado, cualificado y con turno compatible.
    std::vector<Reserva> ocupaciones; // Solo intervalos que bloquean su agenda.
};

enum class EstadoDisponibilidad {
    Disponible,
    InstrumentoNoDisponible,
    SalaNoDisponible,
    TecnicoNoDisponible
};

struct ResultadoDisponibilidad {
    EstadoDisponibilidad estado;
    std::optional<std::string> idTecnico;
};

ResultadoDisponibilidad EvaluarDisponibilidad(
    const Reserva& solicitud,
    bool instrumentoDisponible,
    bool salaDisponible,
    bool requiereTecnico,
    const std::vector<CandidatoTecnico>& tecnicos);

#endif
