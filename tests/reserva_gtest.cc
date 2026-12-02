#include <gtest/gtest.h>
#include "reserva.h"
#include <stdexcept>

TEST(ReservaConstructor, DatosValidos){

    std::chrono::year_month_day fecha{
        std::chrono::year(2027),
        std::chrono::month(12),
        std::chrono::day(9)
    };

    Reserva r1("R001", fecha, 600, 90);

    EXPECT_EQ(r1.GetIdReserva(), "R001");
    EXPECT_EQ(r1.GetFecha(), fecha);
    EXPECT_EQ(r1.GetHoraInicio(), 600);
    EXPECT_EQ(r1.GetDuracion(), 90);
    EXPECT_EQ(r1.GetEstado(), EstadoReserva::Pendiente);
}

TEST(ReservaConstructor, IdVacio){

    std::chrono::year_month_day fecha{
        std::chrono::year(2027),
        std::chrono::month(12),
        std::chrono::day(9)
    };

    EXPECT_THROW(
        Reserva("", fecha, 600, 90),
        std::invalid_argument
    );
}

TEST(ReservaConstructor, FechaInvalida){
    std::chrono::year_month_day fecha{
        std::chrono::year(2027),
        std::chrono::month(2),
        std::chrono::day(30)
    };

    EXPECT_THROW(
        Reserva("R001", fecha, 600, 90),
        std::invalid_argument
    );
}

TEST(ReservaConstructor, HoraInvalida){
    std::chrono::year_month_day fecha{
        std::chrono::year(2027),
        std::chrono::month(12),
        std::chrono::day(9)
    };

    EXPECT_THROW(Reserva("R001", fecha, -1, 90),
                 std::invalid_argument);

    EXPECT_THROW(Reserva("R001", fecha, 1440, 90),
                 std::invalid_argument);
}

TEST(ReservaConstructor, DuracionInvalida){
    std::chrono::year_month_day fecha{
        std::chrono::year(2027),
        std::chrono::month(12),
        std::chrono::day(9)
    };

    EXPECT_THROW(Reserva("R001", fecha, 600, 0),
                 std::invalid_argument);

    EXPECT_THROW(Reserva("R001", fecha, 600, -90),
                 std::invalid_argument);

    EXPECT_THROW(Reserva("R001", fecha, 600, 1440),
                 std::invalid_argument);
}

TEST(ReservaConstructor, ValoresLimite){
    std::chrono::year_month_day fecha{
        std::chrono::year(2027),
        std::chrono::month(12),
        std::chrono::day(9)
    };

    Reserva r1("R001", fecha, 0, 1);
    Reserva r2("R002", fecha, 1439, 1439);

    EXPECT_EQ(r1.GetHoraInicio(), 0);
    EXPECT_EQ(r1.GetDuracion(), 1);

    EXPECT_EQ(r2.GetHoraInicio(), 1439);
    EXPECT_EQ(r2.GetDuracion(), 1439);
}