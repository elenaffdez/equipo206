#include "reserva.h"

Reserva::Reserva(std::string idReserva,
                 std::chrono::year_month_day fecha,
                 int horaInicio, int duracion){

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