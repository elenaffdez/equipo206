#include <gtest/gtest.h>
#include "politicas_reserva.h"
#include <chrono>

static std::chrono::year_month_day FechaPoliticas(){
    return {std::chrono::year(2027), std::chrono::month(12), std::chrono::day(9)};
}

TEST(PrioridadUCO, UCOFrenteAExterno){
    Reserva a("A", FechaPoliticas(), 600, 90);
    Reserva b("B", FechaPoliticas(), 630, 90);
    EXPECT_TRUE(TienePrioridadUCO(a, true, b, false, true));
    EXPECT_FALSE(TienePrioridadUCO(b, false, a, true, true));
}

TEST(PrioridadUCO, MismoPerfil){
    Reserva a("A", FechaPoliticas(), 600, 90);
    Reserva b("B", FechaPoliticas(), 630, 90);
    EXPECT_FALSE(TienePrioridadUCO(a, true, b, true, true));
    EXPECT_FALSE(TienePrioridadUCO(a, false, b, false, true));
}

TEST(PrioridadUCO, SinConflicto){
    Reserva a("A", FechaPoliticas(), 600, 90);
    Reserva b("B", FechaPoliticas(), 900, 90);
    EXPECT_FALSE(TienePrioridadUCO(a, true, b, false, false));
}

TEST(PrioridadUCO, ProtegeConfirmada){
    Reserva a("A", FechaPoliticas(), 600, 90);
    Reserva b("B", FechaPoliticas(), 630, 90);
    b.Confirmar();
    EXPECT_FALSE(TienePrioridadUCO(a, true, b, false, true));
    EXPECT_EQ(b.GetEstado(), EstadoReserva::Confirmada);
}

TEST(PrioridadUCO, NoPriorizaCanceladas){
    Reserva a("A", FechaPoliticas(), 600, 90);
    Reserva b("B", FechaPoliticas(), 630, 90);
    a.Cancelar();
    EXPECT_FALSE(TienePrioridadUCO(a, true, b, false, true));
}

TEST(PrioridadUCO, SinPreferenciaAnteOtraCancelada){
    Reserva a("A", FechaPoliticas(), 600, 90);
    Reserva b("B", FechaPoliticas(), 630, 90);
    b.Cancelar();
    EXPECT_FALSE(TienePrioridadUCO(a, true, b, false, true));
}

TEST(DisponibilidadReserva, InstrumentoNoDisponible){
    Reserva r("R", FechaPoliticas(), 600, 90);
    auto resultado = EvaluarDisponibilidad(r, false, true, true, {});
    EXPECT_EQ(resultado.estado, EstadoDisponibilidad::InstrumentoNoDisponible);
    EXPECT_FALSE(resultado.idTecnico.has_value());
}

TEST(DisponibilidadReserva, SalaNoDisponible){
    Reserva r("R", FechaPoliticas(), 600, 90);
    auto resultado = EvaluarDisponibilidad(r, true, false, false, {});
    EXPECT_EQ(resultado.estado, EstadoDisponibilidad::SalaNoDisponible);
    EXPECT_FALSE(resultado.idTecnico.has_value());
}

TEST(DisponibilidadReserva, SinTecnicoRequerido){
    Reserva r("R", FechaPoliticas(), 600, 90);
    auto resultado = EvaluarDisponibilidad(r, true, true, false, {});
    EXPECT_EQ(resultado.estado, EstadoDisponibilidad::Disponible);
    EXPECT_FALSE(resultado.idTecnico.has_value());
}

TEST(DisponibilidadReserva, SinTecnicosDisponibles){
    Reserva r("R", FechaPoliticas(), 600, 90);
    auto resultado = EvaluarDisponibilidad(r, true, true, true, {});
    EXPECT_EQ(resultado.estado, EstadoDisponibilidad::TecnicoNoDisponible);
    EXPECT_FALSE(resultado.idTecnico.has_value());
}

TEST(DisponibilidadReserva, SeleccionaTecnicoAptoYLibre){
    Reserva r("R", FechaPoliticas(), 600, 90);
    Reserva ocupada("O", FechaPoliticas(), 630, 90);
    std::vector<CandidatoTecnico> tecnicos = {
        {"T1", false, {}}, {"T2", true, {ocupada}}, {"T3", true, {}}
    };
    auto resultado = EvaluarDisponibilidad(r, true, true, true, tecnicos);
    EXPECT_EQ(resultado.estado, EstadoDisponibilidad::Disponible);
    ASSERT_TRUE(resultado.idTecnico.has_value());
    EXPECT_EQ(resultado.idTecnico.value(), "T3");
}

TEST(DisponibilidadReserva, TodosOcupados){
    Reserva r("R", FechaPoliticas(), 600, 90);
    Reserva ocupada("O", FechaPoliticas(), 630, 90);
    std::vector<CandidatoTecnico> tecnicos = {{"T1", true, {ocupada}}};
    auto resultado = EvaluarDisponibilidad(r, true, true, true, tecnicos);
    EXPECT_EQ(resultado.estado, EstadoDisponibilidad::TecnicoNoDisponible);
}

TEST(DisponibilidadReserva, AgendaAdyacente){
    Reserva r("R", FechaPoliticas(), 600, 90);
    Reserva ocupada("O", FechaPoliticas(), 690, 90);
    std::vector<CandidatoTecnico> tecnicos = {{"T1", true, {ocupada}}};
    auto resultado = EvaluarDisponibilidad(r, true, true, true, tecnicos);
    EXPECT_EQ(resultado.estado, EstadoDisponibilidad::Disponible);
    ASSERT_TRUE(resultado.idTecnico.has_value());
    EXPECT_EQ(resultado.idTecnico.value(), "T1");
}

TEST(DisponibilidadReserva, IgnoraIdentificadorVacio){
    Reserva r("R", FechaPoliticas(), 600, 90);
    std::vector<CandidatoTecnico> tecnicos = {{"", true, {}}, {"T2", true, {}}};
    auto resultado = EvaluarDisponibilidad(r, true, true, true, tecnicos);
    ASSERT_TRUE(resultado.idTecnico.has_value());
    EXPECT_EQ(resultado.idTecnico.value(), "T2");
}

TEST(DisponibilidadReserva, NoCambiaEstadoDeSolicitud){
    Reserva r("R", FechaPoliticas(), 600, 90);
    auto resultado = EvaluarDisponibilidad(r, true, true, false, {});
    EXPECT_EQ(resultado.estado, EstadoDisponibilidad::Disponible);
    EXPECT_EQ(r.GetEstado(), EstadoReserva::Pendiente);
}
