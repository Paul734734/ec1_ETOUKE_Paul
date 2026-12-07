// Tests de l'exercice 5 (affichage.cpp)
#include <sstream>

#include "check.hpp"
#include "../src/affichage.hpp"

namespace {
const char* const DEVIS_CT01 =
    "# Devis de reference CT-01\n"
    "CLIENT;Societe Exemple SARL (fictive)\n"
    "SECTION;Fournitures\n"
    "FOURNITURE;Disjoncteur DPN 16A;U;13;4500\n"
    "FOURNITURE;Cable TH 2,5 mm2;RQ;9;25000\n"
    "FOURNITURE;Interrupteur va-et-vient;U;23;1500\n"
    "FOURNITURE;Prise de courant 2P+T;U;28;1500\n"
    "FOURNITURE;Piquet de terre 2 m;U;4;20000\n"
    "SECTION;Main-d'oeuvre\n"
    "MAINOEUVRE;Saignees et passage des gaines;5;3;10000\n"
    "MAINOEUVRE;Pose des appareillages;7;2;12500\n"
    "REMISE;200\n"
    "TVA;OUI\n";

const char* const DEVIS_ERREURS =
    "# Devis volontairement faux\n"                       // ligne 1
    "FOURNITURE;Cable orphelin;ml;10;100\n"               // 2
    "CLIENT;Client Test (fictif)\n"                       // 3
    "SECTION;Fournitures\n"                               // 4
    "FOURNITURE;Prise;U;abc;1500\n"                       // 5
    "FOURNITURE;Interrupteur;U;12abc;1500\n"              // 6
    "FOURNITURE;Disjoncteur;U;-2;4500\n"                  // 7
    "FOURNITURE;Cable;ml;10;0\n"                          // 8
    "FOURNITURE;Lampe;PIECE;3;2000\n"                     // 9
    "FOURNITURE;Lampe;U;3\n"                              // 10
    "MAINOEUVRE;Pose;5;0;10000\n"                         // 11
    "REMISE;150\n"                                        // 12 (valide)
    "REMISE;12000\n"                                      // 13
    "TVA;PEUT-ETRE\n"                                     // 14
    "PEINTURE;mur;1\n"                                    // 15
    "FOURNITURE;Cable valide;ml;10;350\n";                // 16

bool lire(const std::string& texte, Devis& d, std::vector<std::string>& err)
{
    std::istringstream in(texte);
    return lireDevis(in, d, err);
}
}  // namespace

int main()
{
    std::cout << "Exercice 5 : formatage et lecture robuste\n";
    std::int64_t v = 99;

    GROUPE("lireEntier");
    CHECK(lireEntier("42", v));            CHECK_EQ(v, 42);
    CHECK(lireEntier("-15300", v));        CHECK_EQ(v, -15300);
    CHECK(!lireEntier("", v));
    CHECK(!lireEntier("12abc", v));
    CHECK(!lireEntier("abc", v));
    v = 99;
    CHECK(!lireEntier("12abc", v));        CHECK_EQ(v, 99);

    GROUPE("formaterMontant, aDroite, aGauche");
    CHECK_EQ(formaterMontant(0), "0");
    CHECK_EQ(formaterMontant(999), "999");
    CHECK_EQ(formaterMontant(1000), "1 000");
    CHECK_EQ(formaterMontant(1988000), "1 988 000");
    CHECK_EQ(formaterMontant(-15300), "-15 300");
    CHECK_EQ(aDroite("42", 6), "    42");
    CHECK_EQ(aGauche("42", 6), "42    ");
    CHECK_EQ(aDroite("123456", 4), "123456");

    GROUPE("afficherTotaux (devis CT-01)");
    Totaux t; t.htBrut = 765000; t.remise = 15300; t.htNet = 749700; t.tva = 144317; t.ttc = 894017;
    const std::string attendu =
        "Total HT brut              765 000\n"
        "Remise                     -15 300\n"
        "Net HT                     749 700\n"
        "TVA 19,25 %                144 317\n"
        "Total TTC                  894 017\n";
    CHECK_EQ(afficherTotaux(t, false), attendu);

    GROUPE("lireDevis : devis correct");
    Devis d; std::vector<std::string> err;
    CHECK(lire(DEVIS_CT01, d, err));
    CHECK(err.empty());
    CHECK_EQ(d.client, "Societe Exemple SARL (fictive)");
    CHECK_EQ(d.sections.size(), 2u);
    if (d.sections.size() == 2) {
        CHECK_EQ(d.sections[0].lignes.size(), 5u);
        CHECK_EQ(d.sections[1].lignes.size(), 2u);
        if (!d.sections[1].lignes.empty()) {
            const Ligne& l = d.sections[1].lignes[0];
            CHECK(l.genre == Genre::MainOeuvre);
            CHECK_EQ(l.quantite, 5); CHECK_EQ(l.personnes, 3); CHECK_EQ(l.prixUnitaire, 10000); CHECK_EQ(l.unite, "j");
        }
    }
    CHECK_EQ(d.remiseCentiemes, 200);
    CHECK(!d.exonere);

    GROUPE("lireDevis : lignes fautives signalees sans arreter la lecture");
    CHECK(!lire(DEVIS_ERREURS, d, err));
    CHECK_EQ(err.size(), 11u);
    if (err.size() == 11u) {
        CHECK_EQ(err[0], "ligne 2 : ligne hors section");
        CHECK_EQ(err[1], "ligne 5 : entier invalide : 'abc'");
        CHECK_EQ(err[2], "ligne 6 : entier invalide : '12abc'");
        CHECK_EQ(err[3], "ligne 7 : quantite invalide");
        CHECK_EQ(err[4], "ligne 8 : prix unitaire invalide");
        CHECK_EQ(err[5], "ligne 9 : unite inconnue : PIECE");
        CHECK_EQ(err[6], "ligne 10 : nombre de champs incorrect (attendu 5)");
        CHECK_EQ(err[7], "ligne 11 : nombre de personnes invalide");
        CHECK_EQ(err[8], "ligne 13 : remise invalide");
        CHECK_EQ(err[9], "ligne 14 : valeur TVA invalide (OUI ou NON)");
        CHECK_EQ(err[10], "ligne 15 : mot-cle inconnu : PEINTURE");
    }
    CHECK_EQ(d.sections.size(), 1u);
    if (d.sections.size() == 1) CHECK_EQ(d.sections[0].lignes.size(), 1u);     // seule la ligne 16 est retenue
    CHECK_EQ(d.remiseCentiemes, 150);

    GROUPE("lireDevis : saisie hostile (CT-08)");
    CHECK(lire("CLIENT;O'Brien'); DROP TABLE client;--\nSECTION;S\nFOURNITURE;Cable;ml;100;350\n", d, err));
    CHECK_EQ(d.client, "O'Brien'); DROP TABLE client;--");

    return terminer("ex5");
}
