#include <iostream>
#include "../include/reserva.h"
#include <cassert>
#include <stdexcept>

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

void ProbarIdVacio(){
    std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(12),
        std::chrono::day(5)
    };

    bool excepcion = false;

    try{
        Reserva r1("",fecha,600,90);
    }
    catch(const std::invalid_argument& e){
        excepcion = true;
    }
    assert(excepcion);
}

void ProbarFechaInvalida(){
    bool excepcion = false;

    std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(2),
        std::chrono::day(30)
    };

    try{
        Reserva r1("R001", fecha, 600, 90);
    }

    catch(const std::invalid_argument &e){
        excepcion = true;
    }

    assert(excepcion);

}

void ProbarHoraInvalida(){
    bool excepcion = false;

    std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(12),
        std::chrono::day(30)
    };

    try{
        Reserva r1("R001", fecha, -1, 90);
    }

    catch(const std::invalid_argument &e){
        excepcion = true;
    }

    assert(excepcion);

    excepcion = false;

    try{
        Reserva r1("R001", fecha, 1440, 90);
    }

    catch(const std::invalid_argument &e){
        excepcion = true;
    }

    assert(excepcion);

} 

void ProbarDuracionInvalida(){
    bool excepcion = false;

    std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(12),
        std::chrono::day(30)
    };

    try{
        Reserva r1("R001", fecha, 900, 0);
    }

    catch(const std::invalid_argument &e){
        excepcion = true;
    }

    assert(excepcion);

    excepcion = false;

    try{
        Reserva r1("R001", fecha, 900, -90);
    }

    catch(const std::invalid_argument &e){
        excepcion = true;
    }

    assert(excepcion);

}

void ProbarHorasLimite(){
    bool creacion_exitosa_r1 = false;
    bool creacion_exitosa_r2 = false;

    std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(12),
        std::chrono::day(30)
    };

    Reserva r1("R001", fecha, 0, 90);
    if(r1.GetHoraInicio() == 0){
        creacion_exitosa_r1 = true;
    }
    assert(creacion_exitosa_r1);


    Reserva r2("R002", fecha, 1439, 90);
    if(r2.GetHoraInicio() == 1439){
        creacion_exitosa_r2 = true;
    }
    assert(creacion_exitosa_r2);    
}

void ProbarDuracionLimite(){
    bool creacion_exitosa_r1 = false;

    std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(12),
        std::chrono::day(30)
    };

    Reserva r1("R001", fecha, 0, 1);
    if(r1.GetDuracion() == 1){
        creacion_exitosa_r1 = true;
    }
    assert(creacion_exitosa_r1);
}

int main() {

    //Pruebas unitarias 

    ProbarConstructor();
    ProbarConfirmar();
    ProbarCancelar();
    ProbarConfirmarCancelada();
    ProbarCancelarDosVeces();
    ProbarCancelarConfirmada();
    
    ProbarIdVacio();
    ProbarFechaInvalida();
    ProbarHoraInvalida();
    ProbarDuracionInvalida();
    ProbarHorasLimite();
    ProbarDuracionLimite();

    std::cout<<"Todas las pruebas superadas."<<std::endl;

    return 0;
}