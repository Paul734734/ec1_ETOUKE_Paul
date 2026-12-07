// Tests de l'exercice 1 (montants.cpp)
#include <limits>

#include "check.hpp"
#include "../src/montants.hpp"

int main()
{
    std::cout << "Exercice 1 : arithmetique exacte\n";
    Montant m = 0;
    std::string e;

    GROUPE("montantLigne : cas du devis de reference (CT-01)");
    CHECK(montantLigne(13, 1, 4500, m, e));   CHECK_EQ(m, 58500);
    CHECK(montantLigne(9, 1, 25000, m, e));   CHECK_EQ(m, 225000);
    CHECK(montantLigne(5, 3, 10000, m, e));   CHECK_EQ(m, 150000);
    CHECK(montantLigne(7, 2, 12500, m, e));   CHECK_EQ(m, 175000);

    GROUPE("montantLigne : refus et motifs");
    m = 777;
    CHECK(!montantLigne(0, 1, 100, m, e));    CHECK_EQ(e, "quantite invalide");
    CHECK(!montantLigne(-2, 1, 100, m, e));   CHECK_EQ(e, "quantite invalide");
    CHECK(!montantLigne(1, 0, 100, m, e));    CHECK_EQ(e, "nombre de personnes invalide");
    CHECK(!montantLigne(1, 1, 0, m, e));      CHECK_EQ(e, "prix unitaire invalide");
    CHECK_EQ(m, 777);                         // resultat inchange en cas d'echec

    GROUPE("montantLigne : debordement");
    CHECK(!montantLigne(4000000000LL, 1, 4000000000LL, m, e));
    CHECK_EQ(e, "depassement de capacite");
    CHECK_EQ(m, 777);

    GROUPE("appliquerTaux, remise, TVA : arrondi half-up");
    CHECK_EQ(appliquerTaux(765000, 200), 15300);
    CHECK_EQ(appliquerTaux(749700, 1925), 144317);      // 144 317,25 -> 144 317
    CHECK_EQ(appliquerTaux(2, 5000), 1);                // 1,0 exactement
    CHECK_EQ(appliquerTaux(1, 5000), 1);                // 0,5 -> 1 (demi vers le haut)
    CHECK_EQ(appliquerTaux(1, 4999), 0);                // 0,4999 -> 0
    CHECK_EQ(appliquerTaux(10, 1925), 2);               // 1,925 -> 2
    CHECK_EQ(montantRemise(765000, 200), 15300);
    CHECK_EQ(montantTVA(749700, false), 144317);
    CHECK_EQ(montantTVA(749700, true), 0);

    return terminer("ex1");
}
