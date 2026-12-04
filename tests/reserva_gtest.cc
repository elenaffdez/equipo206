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

static std::chrono::year_month_day FechaPruebaReserva(){
    return std::chrono::year_month_day{
        std::chrono::year(2027),
        std::chrono::month(12),
        std::chrono::day(9)
    };
}

TEST(ReservaEstado, ConfirmarPendiente){
    Reserva r1("R001", FechaPruebaReserva(), 600, 90);

    r1.Confirmar();

    EXPECT_EQ(r1.GetEstado(), EstadoReserva::Confirmada);
}

TEST(ReservaEstado, CancelarPendiente){
    Reserva r1("R001", FechaPruebaReserva(), 600, 90);

    r1.Cancelar();

    EXPECT_EQ(r1.GetEstado(), EstadoReserva::Cancelada);
}

TEST(ReservaEstado, ConfirmarCancelada){
    Reserva r1("R001", FechaPruebaReserva(), 600, 90);

    r1.Cancelar();
    r1.Confirmar();

    EXPECT_EQ(r1.GetEstado(), EstadoReserva::Cancelada);
}

TEST(ReservaEstado, CancelarConfirmada){
    Reserva r1("R001", FechaPruebaReserva(), 600, 90);

    r1.Confirmar();
    r1.Cancelar();

    EXPECT_EQ(r1.GetEstado(), EstadoReserva::Cancelada);
}

TEST(ReservaEstado, CancelarDosVeces){
    Reserva r1("R001", FechaPruebaReserva(), 600, 90);

    r1.Cancelar();
    r1.Cancelar();

    EXPECT_EQ(r1.GetEstado(), EstadoReserva::Cancelada);
}

TEST(ReservaEstado, ConfirmarDosVeces){
    Reserva r1("R001", FechaPruebaReserva(), 600, 90);

    r1.Confirmar();
    r1.Confirmar();

    EXPECT_EQ(r1.GetEstado(), EstadoReserva::Confirmada);
}

TEST(ReservaHorario, AntesDeApertura){
    Reserva r1("R001", FechaPruebaReserva(), 479, 1);

    EXPECT_FALSE(r1.CumpleHorario(480, 1200));
}

TEST(ReservaHorario, InicioEnApertura){
    Reserva r1("R001", FechaPruebaReserva(), 480, 1);

    EXPECT_TRUE(r1.CumpleHorario(480, 1200));
}

TEST(ReservaHorario, HorarioValido){
    Reserva r1("R001", FechaPruebaReserva(), 600, 90);

    EXPECT_TRUE(r1.CumpleHorario(480, 1200));
}

TEST(ReservaHorario, FinalizacionEnCierre){
    Reserva r1("R001", FechaPruebaReserva(), 1199, 1);

    EXPECT_TRUE(r1.CumpleHorario(480, 1200));
}

TEST(ReservaHorario, FinalizacionPosteriorAlCierre){
    Reserva r1("R001", FechaPruebaReserva(), 1199, 2);

    EXPECT_FALSE(r1.CumpleHorario(480, 1200));
}

TEST(ReservaHorario, InicioEnCierre){
    Reserva r1("R001", FechaPruebaReserva(), 1200, 1);

    EXPECT_FALSE(r1.CumpleHorario(480, 1200));
}

TEST(ReservaHorario, ConfiguracionInvalida){
    Reserva r1("R001", FechaPruebaReserva(), 600, 90);

    EXPECT_THROW(r1.CumpleHorario(-1, 1200),
                 std::invalid_argument);

    EXPECT_THROW(r1.CumpleHorario(480, 1441),
                 std::invalid_argument);

    EXPECT_THROW(r1.CumpleHorario(1200, 480),
                 std::invalid_argument);

    EXPECT_THROW(r1.CumpleHorario(480, 480),
                 std::invalid_argument);
}

TEST(ReservaHorario, CierreAMedianoche){
    Reserva r1("R001", FechaPruebaReserva(), 1439, 1);

    EXPECT_TRUE(r1.CumpleHorario(0, 1440));
}

TEST(ReservaHorario, HorarioConfigurable){
    Reserva r1("R001", FechaPruebaReserva(), 510, 90);

    EXPECT_TRUE(r1.CumpleHorario(480, 1200));
    EXPECT_FALSE(r1.CumpleHorario(540, 1080));
}

TEST(ReservaSolapamiento, HoraFinalizacion){
    Reserva r1("R001", FechaPruebaReserva(), 600, 90);

    EXPECT_EQ(r1.GetHoraFin(), 690);
}

TEST(ReservaSolapamiento, SolapamientoParcial){
    Reserva r1("R001", FechaPruebaReserva(), 600, 120);
    Reserva r2("R002", FechaPruebaReserva(), 660, 90);

    EXPECT_TRUE(r1.SeSolapaCon(r2));
    EXPECT_TRUE(r2.SeSolapaCon(r1));
}

TEST(ReservaSolapamiento, ReservasConsecutivas){
    Reserva r1("R001", FechaPruebaReserva(), 600, 120);
    Reserva r2("R002", FechaPruebaReserva(), 720, 90);

    EXPECT_FALSE(r1.SeSolapaCon(r2));
    EXPECT_FALSE(r2.SeSolapaCon(r1));
}

TEST(ReservaSolapamiento, ReservasSeparadas){
    Reserva r1("R001", FechaPruebaReserva(), 600, 90);
    Reserva r2("R002", FechaPruebaReserva(), 900, 90);

    EXPECT_FALSE(r1.SeSolapaCon(r2));
}

TEST(ReservaSolapamiento, ReservaContenida){
    Reserva r1("R001", FechaPruebaReserva(), 600, 180);
    Reserva r2("R002", FechaPruebaReserva(), 660, 30);

    EXPECT_TRUE(r1.SeSolapaCon(r2));
    EXPECT_TRUE(r2.SeSolapaCon(r1));
}

TEST(ReservaSolapamiento, HorariosIdenticos){
    Reserva r1("R001", FechaPruebaReserva(), 600, 90);
    Reserva r2("R002", FechaPruebaReserva(), 600, 90);

    EXPECT_TRUE(r1.SeSolapaCon(r2));
}

TEST(ReservaSolapamiento, FechasDiferentes){
    auto fecha2 = std::chrono::year_month_day{
        std::chrono::year(2027),
        std::chrono::month(12),
        std::chrono::day(10)
    };

    Reserva r1("R001", FechaPruebaReserva(), 600, 90);
    Reserva r2("R002", fecha2, 600, 90);

    EXPECT_FALSE(r1.SeSolapaCon(r2));
}

TEST(ReservaSolapamiento, CruceMedianoche){
    auto fecha2 = std::chrono::year_month_day{
        std::chrono::year(2027),
        std::chrono::month(12),
        std::chrono::day(10)
    };

    Reserva r1("R001", FechaPruebaReserva(), 1380, 120);
    Reserva r2("R002", fecha2, 30, 60);

    EXPECT_TRUE(r1.SeSolapaCon(r2));
}