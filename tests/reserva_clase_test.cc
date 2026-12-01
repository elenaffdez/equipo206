#include <iostream>
#include "../include/reserva.h"
#include <cassert>

void ProbarConstructor(){
    std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(12),
        std::chrono::day(5)
    };
    Reserva r1("R001", fecha, 600, 90);
    assert(r1.GetIdReserva() == "R001");
    assert(r1.GetFecha() == fecha);
    assert(r1.GetHoraInicio() == 600);
    assert(r1.GetDuracion() == 90);
    assert(r1.GetEstado() == EstadoReserva::Pendiente);
}

void ProbarConfirmar(){
    std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(12),
        std::chrono::day(5)
    };
    Reserva r1("R001", fecha, 600, 90);
    r1.Confirmar();
    assert(r1.GetEstado() == EstadoReserva::Confirmada);
}

void ProbarCancelar(){
    std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(12),
        std::chrono::day(5)
    };
    Reserva r1("R001", fecha, 600, 90);
    r1.Cancelar();
    assert(r1.GetEstado() == EstadoReserva::Cancelada);
}

//Una vez adoptado el estado de cancelada no puede confirmarse.
void ProbarConfirmarCancelada(){
        std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(12),
        std::chrono::day(5)
    };
    Reserva r1("R001", fecha, 600, 90);
    r1.Cancelar();
    r1.Confirmar();
    assert(r1.GetEstado() == EstadoReserva::Cancelada);
}

void ProbarCancelarDosVeces(){
    std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(12),
        std::chrono::day(5)
    };
    Reserva r1("R001", fecha, 600, 90);
    r1.Cancelar();
    r1.Cancelar();
    assert(r1.GetEstado() == EstadoReserva::Cancelada);   
}

void ProbarCancelarConfirmada(){
    std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(12),
        std::chrono::day(5)
    };
    Reserva r1("R001", fecha, 600, 90);
    r1.Confirmar();
    r1.Cancelar();
    assert(r1.GetEstado() == EstadoReserva::Cancelada);       
}


int main() {

    //Pruebas unitaris
    ProbarConstructor();
    ProbarConfirmar();
    ProbarCancelar();
    ProbarConfirmarCancelada();
    ProbarCancelarDosVeces();
    ProbarCancelarConfirmada();

    std::cout<<"Todas las pruebas superadas."<<std::endl;

    return 0;
}