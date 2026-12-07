// Tests de l'exercice 3 (lettres.cpp)
#include "check.hpp"
#include "../src/lettres.hpp"

int main()
{
    std::cout << "Exercice 3 : montant en lettres\n";

    GROUPE("cahier des charges CT-02 (jusqu'a 999 999)");
    CHECK_EQ(enLettres(21), "vingt et un");
    CHECK_EQ(enLettres(71), "soixante et onze");
    CHECK_EQ(enLettres(80), "quatre-vingts");
    CHECK_EQ(enLettres(81), "quatre-vingt-un");
    CHECK_EQ(enLettres(91), "quatre-vingt-onze");
    CHECK_EQ(enLettres(180), "cent quatre-vingts");
    CHECK_EQ(enLettres(200), "deux cents");
    CHECK_EQ(enLettres(201), "deux cent un");
    CHECK_EQ(enLettres(80000), "quatre-vingt mille");
    CHECK_EQ(enLettres(180000), "cent quatre-vingt mille");
    CHECK_EQ(enLettres(200000), "deux cent mille");

    GROUPE("nombres simples");
    CHECK_EQ(enLettres(0), "zero");
    CHECK_EQ(enLettres(1), "un");
    CHECK_EQ(enLettres(16), "seize");
    CHECK_EQ(enLettres(17), "dix-sept");
    CHECK_EQ(enLettres(70), "soixante-dix");
    CHECK_EQ(enLettres(77), "soixante-dix-sept");
    CHECK_EQ(enLettres(99), "quatre-vingt-dix-neuf");
    CHECK_EQ(enLettres(100), "cent");
    CHECK_EQ(enLettres(1000), "mille");
    CHECK_EQ(enLettres(2000), "deux mille");

    GROUPE("montantEnLettres");
    CHECK_EQ(montantEnLettres(894017), "huit cent quatre-vingt-quatorze mille dix-sept francs CFA");
    CHECK_EQ(montantEnLettres(0), "zero franc CFA");
    CHECK_EQ(montantEnLettres(1), "un franc CFA");
    CHECK_EQ(montantEnLettres(2), "deux francs CFA");
    CHECK_EQ(montantEnLettres(-5), "");
    CHECK_EQ(enLettres(-1), "");

    return terminer("ex3");
}
