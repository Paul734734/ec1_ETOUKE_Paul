// Tests de l'exercice 4 (devis.cpp)
#include "check.hpp"
#include "../src/devis.hpp"

namespace {
Ligne fourniture(const std::string& d, const std::string& u, std::int64_t q, Montant pu)
{
    Ligne l; l.genre = Genre::Fourniture; l.designation = d; l.unite = u; l.quantite = q; l.personnes = 1; l.prixUnitaire = pu;
    return l;
}
Ligne mainOeuvre(const std::string& d, std::int64_t jours, std::int64_t pers, Montant pj)
{
    Ligne l; l.genre = Genre::MainOeuvre; l.designation = d; l.unite = "j"; l.quantite = jours; l.personnes = pers; l.prixUnitaire = pj;
    return l;
}
Devis devisCT01()
{
    Devis d; d.client = "Societe Exemple SARL (fictive)"; d.remiseCentiemes = 200;
    Section s1; s1.titre = "Fournitures";
    s1.lignes = {fourniture("Disjoncteur DPN 16A", "U", 13, 4500), fourniture("Cable TH 2,5 mm2", "RQ", 9, 25000),
                 fourniture("Interrupteur va-et-vient", "U", 23, 1500), fourniture("Prise de courant 2P+T", "U", 28, 1500),
                 fourniture("Piquet de terre 2 m", "U", 4, 20000)};
    Section s2; s2.titre = "Main-d'oeuvre";
    s2.lignes = {mainOeuvre("Saignees", 5, 3, 10000), mainOeuvre("Pose", 7, 2, 12500)};
    d.sections = {s1, s2};
    return d;
}
}  // namespace

int main()
{
    std::cout << "Exercice 4 : calcul d'un devis\n";
    std::string e;
    const Devis ct01 = devisCT01();

    GROUPE("validerLigne");
    CHECK(validerLigne(ct01.sections[0].lignes[0], e));
    CHECK(validerLigne(ct01.sections[1].lignes[0], e));
    CHECK(!validerLigne(fourniture("", "U", 1, 10), e));        CHECK_EQ(e, "designation vide");
    CHECK(!validerLigne(fourniture("x", "PIECE", 1, 10), e));   CHECK_EQ(e, "unite inconnue : PIECE");
    CHECK(!validerLigne(fourniture("x", "U", 0, 10), e));       CHECK_EQ(e, "quantite invalide");
    CHECK(!validerLigne(fourniture("x", "U", 1, 0), e));        CHECK_EQ(e, "prix unitaire invalide");

    GROUPE("sousTotal");
    Montant m = 0;
    CHECK(sousTotal(ct01.sections[0], m, e));   CHECK_EQ(m, 440000);
    CHECK(sousTotal(ct01.sections[1], m, e));   CHECK_EQ(m, 325000);
    Section vide; vide.titre = "vide";
    CHECK(sousTotal(vide, m, e));               CHECK_EQ(m, 0);
    Section fautive; fautive.lignes = {fourniture("ok", "U", 1, 10), fourniture("x", "U", -1, 10)};
    CHECK(!sousTotal(fautive, m, e));           CHECK_EQ(e, "ligne 2 : quantite invalide");

    GROUPE("calculerDevis : devis de reference CT-01");
    Totaux t; std::vector<Montant> st;
    CHECK(calculerDevis(ct01, t, st, e));
    CHECK_EQ(t.htBrut, 765000); CHECK_EQ(t.remise, 15300); CHECK_EQ(t.htNet, 749700);
    CHECK_EQ(t.tva, 144317);    CHECK_EQ(t.ttc, 894017);
    CHECK_EQ(st.size(), 2u);
    if (st.size() == 2) { CHECK_EQ(st[0], 440000); CHECK_EQ(st[1], 325000); }

    GROUPE("calculerDevis : refus");
    Devis sansSection; CHECK(!calculerDevis(sansSection, t, st, e)); CHECK_EQ(e, "devis vide");
    Devis r = ct01; r.remiseCentiemes = 10001;
    CHECK(!calculerDevis(r, t, st, e));         CHECK_EQ(e, "remise invalide");
    Devis f = ct01; f.sections[1].lignes[0].quantite = -2;
    CHECK(!calculerDevis(f, t, st, e));         CHECK_EQ(e, "section 2 : ligne 1 : quantite invalide");

    GROUPE("ligneLaPlusChere et tri");
    const Ligne* p = ligneLaPlusChere(ct01.sections[0]);
    CHECK(p != nullptr);
    if (p != nullptr) CHECK_EQ(p->designation, "Cable TH 2,5 mm2");
    CHECK(ligneLaPlusChere(vide) == nullptr);
    Section tri = ct01.sections[0];
    trierParMontantDecroissant(tri);
    CHECK_EQ(tri.lignes.size(), 5u);
    if (tri.lignes.size() == 5) {
        CHECK_EQ(tri.lignes[0].designation, "Cable TH 2,5 mm2");
        CHECK_EQ(tri.lignes[1].designation, "Piquet de terre 2 m");
        CHECK_EQ(tri.lignes[2].designation, "Disjoncteur DPN 16A");
        CHECK_EQ(tri.lignes[3].designation, "Prise de courant 2P+T");
        CHECK_EQ(tri.lignes[4].designation, "Interrupteur va-et-vient");
    }

    return terminer("ex4");
}
