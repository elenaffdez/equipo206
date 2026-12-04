#include "reserva.h"
#include <stdexcept>

Reserva::Reserva(std::string idReserva,
                 std::chrono::year_month_day fecha,
                 int horaInicio, int duracion){
    
    //Validaciones

    //ID vacio
    if(idReserva.empty()){
        throw std::invalid_argument("El ID no puede estar vacio.");
    }

    //Fecha no existente
    if(!fecha.ok()){
       throw std::invalid_argument("La fecha no existe.");
    }

    //Hora Inicio entre 0(00:00) y 1439(23:59)
    if( !((horaInicio >= 0) && (horaInicio <=1439)) ){
        throw std::invalid_argument("La hora de inicio no es válida.");
    }

    //Duracion debe ser mayor a 0 y menor a 24h
    if(duracion <= 0 || duracion >= 1440){
        throw std::invalid_argument("La duracion debe ser mayor a 0 y menor a 24h.");
    }

    idReserva_ = idReserva;
    fecha_ = fecha;
    horaInicio_ = horaInicio;
    duracion_ = duracion;
    estado_ = EstadoReserva::Pendiente;
}

    //Geters

std::string Reserva::GetIdReserva() const{
    return idReserva_;
}

std::chrono::year_month_day Reserva::GetFecha() const{
    return fecha_;
}

int Reserva::GetHoraInicio() const{
    return horaInicio_;
}

int Reserva::GetDuracion() const{
    return duracion_;
}

EstadoReserva Reserva::GetEstado() const{
    return estado_;
}

void Reserva::Cancelar(){
    estado_ = EstadoReserva::Cancelada;
}

void Reserva::Confirmar(){
    if(estado_ == EstadoReserva::Pendiente){
        estado_ = EstadoReserva::Confirmada;
    }
}

bool Reserva::CumpleHorario(int apertura, int cierre) const{

    if(apertura < 0 || cierre > 1440 || apertura >= cierre){
        throw std::invalid_argument("Configuracion de horario invalida.");
    }

    if(horaInicio_ < apertura || horaInicio_ >= cierre){
        return false;
    }

    return duracion_ <= cierre - horaInicio_;
}

int Reserva::GetHoraFin() const{
    return horaInicio_ + duracion_;
}

bool Reserva::SeSolapaCon(const Reserva& otra) const{

    auto inicio1 = std::chrono::sys_days(fecha_)
                   + std::chrono::minutes(horaInicio_);

    auto fin1 = inicio1 + std::chrono::minutes(duracion_);

    auto inicio2 = std::chrono::sys_days(otra.fecha_)
                   + std::chrono::minutes(otra.horaInicio_);

    auto fin2 = inicio2 + std::chrono::minutes(otra.duracion_);

    return inicio1 < fin2 && inicio2 < fin1;
}