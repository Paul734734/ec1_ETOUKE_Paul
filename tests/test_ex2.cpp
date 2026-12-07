// Tests de l'exercice 2 (numeros.cpp)
#include "check.hpp"
#include "../src/numeros.hpp"

int main()
{
    std::cout << "Exercice 2 : numeros de documents\n";
    std::string t = "ZZ", e;
    int a = 5, s = 7;

    GROUPE("genererNumero");
    CHECK_EQ(genererNumero("FAC", 2026, 1), "FAC-2026-0001");
    CHECK_EQ(genererNumero("DEV", 2026, 37), "DEV-2026-0037");
    CHECK_EQ(genererNumero("AV", 2027, 12345), "AV-2027-12345");
    CHECK_EQ(genererNumero("XYZ", 2026, 1), "");
    CHECK_EQ(genererNumero("FAC", 2026, 0), "");
    CHECK_EQ(genererNumero("FAC", 1999, 1), "");

    GROUPE("analyserNumero : numeros valides");
    CHECK(analyserNumero("FAC-2026-0018", t, a, s, e));
    CHECK_EQ(t, "FAC"); CHECK_EQ(a, 2026); CHECK_EQ(s, 18);

    GROUPE("analyserNumero : motifs de refus (anomalie A5)");
    t = "ZZ"; a = 5; s = 7;
    CHECK(!analyserNumero("0018", t, a, s, e));              CHECK_EQ(e, "format invalide");
    CHECK(!analyserNumero("fac-2026-0001", t, a, s, e));     CHECK_EQ(e, "type inconnu");
    CHECK(!analyserNumero("FAC-26-0001", t, a, s, e));       CHECK_EQ(e, "annee invalide");
    CHECK(!analyserNumero("FAC-2026-18", t, a, s, e));       CHECK_EQ(e, "sequence invalide");
    CHECK(!analyserNumero("FAC-2026-0000", t, a, s, e));     CHECK_EQ(e, "sequence invalide");
    CHECK_EQ(t, "ZZ"); CHECK_EQ(a, 5); CHECK_EQ(s, 7);       // parametres inchanges en cas d'echec

    GROUPE("sansTrou (RG-14)");
    CHECK(sansTrou({}, e));
    CHECK(sansTrou({"FAC-2026-0001", "FAC-2026-0002", "FAC-2026-0003"}, e));
    CHECK(!sansTrou({"FAC-2026-0001", "FAC-2026-0003"}, e));  CHECK_EQ(e, "trou avant : FAC-2026-0003");
    CHECK(!sansTrou({"FAC-2026-0001", "FAC-2026-0002", "FAC-2026-0002"}, e));
    CHECK_EQ(e, "doublon ou desordre : FAC-2026-0002");

    return terminer("ex2");
}
