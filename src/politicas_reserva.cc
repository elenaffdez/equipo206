#include "politicas_reserva.h"

bool TienePrioridadUCO(const Reserva& solicitud, bool esUCO,
                      const Reserva& otra, bool otraEsUCO,
                      bool conflicto){
    if(!conflicto){
        return false;
    }

    if(solicitud.GetEstado() != EstadoReserva::Pendiente ||
       otra.GetEstado() != EstadoReserva::Pendiente){
        return false;
    }

    return esUCO && !otraEsUCO;
}

ResultadoDisponibilidad EvaluarDisponibilidad(
    const Reserva& solicitud,
    bool instrumentoDisponible,
    bool salaDisponible,
    bool requiereTecnico,
    const std::vector<CandidatoTecnico>& tecnicos){

    if(!instrumentoDisponible){
        return {EstadoDisponibilidad::InstrumentoNoDisponible, std::nullopt};
    }

    if(!salaDisponible){
        return {EstadoDisponibilidad::SalaNoDisponible, std::nullopt};
    }

    if(!requiereTecnico){
        return {EstadoDisponibilidad::Disponible, std::nullopt};
    }

    for(const CandidatoTecnico& tecnico : tecnicos){
        if(!tecnico.apto || tecnico.id.empty()){
            continue;
        }

        bool ocupado = false;
        for(const Reserva& ocupacion : tecnico.ocupaciones){
            if(solicitud.SeSolapaCon(ocupacion)){
                ocupado = true;
                break;
            }
        }

        if(!ocupado){
            return {EstadoDisponibilidad::Disponible, tecnico.id};
        }
    }

    return {EstadoDisponibilidad::TecnicoNoDisponible, std::nullopt};
}
