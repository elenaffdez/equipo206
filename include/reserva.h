#ifndef RESERVA_H
#define RESERVA_H

#include <string>
#include <chrono>

enum class EstadoReserva {
    Pendiente,
    Confirmada,
    Cancelada
};

class Reserva {
private:
    std::string idReserva_;
    std::chrono::year_month_day fecha_;
    int horaInicio_;
    int duracion_;
    EstadoReserva estado_;

public:
    Reserva(std::string idReserva,
            std::chrono::year_month_day fecha,
            int horaInicio,
            int duracion);

    std::string GetIdReserva() const;
    std::chrono::year_month_day GetFecha() const;
    int GetHoraInicio() const;
    int GetDuracion() const;
    EstadoReserva GetEstado() const;
    void Cancelar();
    void Confirmar();
    bool CumpleHorario(int apertura, int cierre) const;
    int GetHoraFin() const;
    bool SeSolapaCon(const Reserva& otra) const;
};

#endif