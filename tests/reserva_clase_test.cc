#include <iostream>
#include "../include/reserva.h"
int main() {
    std::chrono::year_month_day fecha{
        std::chrono::year(2026),
        std::chrono::month(12),
        std::chrono::day(5)
    };
    Reserva r1("R001", fecha, 600, 90);
 
    std::cout<<"Consultando datos de reserva con ID: "<< r1.GetIdReserva()<<"\n"<<std::endl;
    
    std::cout<<"Fecha: " << r1.GetFecha() <<" || " << "Hora de inicio: " << r1.GetHoraInicio() << " || " << "Duracion: " << r1.GetDuracion() <<std::endl;

    if(r1.GetEstado() == EstadoReserva::Pendiente){
        std::cout <<"Estado correcto: Pendiente"<<std::endl;
    }
    else{
        std::cout <<"Error" <<std::endl;
    }

    return 0;
}