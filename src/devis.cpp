// devis.cpp  EXERCICE 4 : calcul d'un devis
#include "devis.hpp"

#include <limits>

#include "montants.hpp"   // montantLigne, montantRemise, montantTVA (exercice 1)

bool validerLigne(const Ligne& l, std::string& erreur)
{
    // Controles dans l'ordre du sujet
    if (l.designation.empty()) {
        erreur = "designation vide";
        return false;
    }

    // L'unite doit etre dans la liste fermee UNITES_AUTORISEES
    bool uniteConnue = false;
    for (const std::string& u : UNITES_AUTORISEES) {
        if (l.unite == u) {
            uniteConnue = true;
        }
    }
    if (!uniteConnue) {
        erreur = "unite inconnue : " + l.unite;
        return false;
    }

    if (l.quantite <= 0) {
        erreur = "quantite invalide";
        return false;
    }
    if (l.personnes <= 0) {
        erreur = "nombre de personnes invalide";
        return false;
    }
    if (l.prixUnitaire <= 0) {
        erreur = "prix unitaire invalide";
        return false;
    }
    if (l.genre == Genre::Fourniture && l.personnes != 1) {
        erreur = "personnes doit valoir 1 pour une fourniture";
        return false;
    }
    if (l.genre == Genre::MainOeuvre && l.unite != "j" && l.unite != "h") {
        erreur = "unite de main-d'oeuvre : j ou h";
        return false;
    }

    erreur.clear();
    return true;
}

bool sousTotal(const Section& s, Montant& resultat, std::string& erreur)
{
    const Montant MAX = std::numeric_limits<Montant>::max();
    Montant somme = 0;

    for (std::size_t i = 0; i < s.lignes.size(); ++i) {
        const Ligne& l = s.lignes[i];
        std::string prefixe = "ligne " + std::to_string(i + 1) + " : ";
        std::string motif;

        if (!validerLigne(l, motif)) {
            erreur = prefixe + motif;
            return false;
        }

        Montant montant = 0;
        if (!montantLigne(l.quantite, l.personnes, l.prixUnitaire, montant, motif)) {
            erreur = prefixe + motif;
            return false;
        }

        // On verifie que somme + montant tient dans un int64_t AVANT d'additionner
        if (montant > MAX - somme) {
            erreur = "depassement de capacite";
            return false;
        }
        somme += montant;
    }

    resultat = somme;   // section vide : somme vaut 0
    erreur.clear();
    return true;
}

bool calculerDevis(const Devis& d, Totaux& totaux, std::vector<Montant>& sousTotaux,
                   std::string& erreur)
{
    const Montant MAX = std::numeric_limits<Montant>::max();

    if (d.sections.empty()) {
        erreur = "devis vide";
        return false;
    }
    if (d.remiseCentiemes < 0 || d.remiseCentiemes > TAUX_MAX_CENTIEMES) {
        erreur = "remise invalide";
        return false;
    }

    // On travaille sur des variables locales : totaux et sousTotaux ne sont
    // modifies qu'en cas de succes.
    std::vector<Montant> sousTotauxLocaux;
    Montant htBrut = 0;

    for (std::size_t i = 0; i < d.sections.size(); ++i) {
        Montant st = 0;
        std::string motif;
        if (!sousTotal(d.sections[i], st, motif)) {
            erreur = "section " + std::to_string(i + 1) + " : " + motif;
            return false;
        }
        if (st > MAX - htBrut) {
            erreur = "depassement de capacite";
            return false;
        }
        htBrut += st;
        sousTotauxLocaux.push_back(st);
    }

    if (htBrut == 0) {
        erreur = "devis vide";
        return false;
    }

    // appliquerTaux calcule base x taux : il faut que ca tienne dans un int64_t
    if (htBrut > (MAX - 5000) / TAUX_MAX_CENTIEMES) {
        erreur = "depassement de capacite";
        return false;
    }

    Totaux t;
    t.htBrut = htBrut;
    t.remise = montantRemise(htBrut, d.remiseCentiemes);
    t.htNet = t.htBrut - t.remise;
    t.tva = montantTVA(t.htNet, d.exonere);
    t.ttc = t.htNet + t.tva;

    totaux = t;
    sousTotaux = sousTotauxLocaux;
    erreur.clear();
    return true;
}

const Ligne* ligneLaPlusChere(const Section& s)
{
    if (s.lignes.empty()) {
        return nullptr;
    }

    // On garde l'adresse d'un element de s.lignes (jamais celle d'une copie).
    const Ligne* meilleure = &s.lignes[0];
    for (std::size_t i = 1; i < s.lignes.size(); ++i) {
        // '>' strict : en cas d'egalite, la PREMIERE reste la meilleure
        if (montantBrut(s.lignes[i]) > montantBrut(*meilleure)) {
            meilleure = &s.lignes[i];
        }
    }
    return meilleure;
}

void trierParMontantDecroissant(Section& s)
{
    // Tri par insertion : stable, car on ne deplace une ligne que si
    // sa voisine de gauche est STRICTEMENT plus petite.
    for (std::size_t i = 1; i < s.lignes.size(); ++i) {
        Ligne courante = s.lignes[i];
        std::size_t j = i;
        while (j > 0 && montantBrut(s.lignes[j - 1]) < montantBrut(courante)) {
            s.lignes[j] = s.lignes[j - 1];
            --j;
        }
        s.lignes[j] = courante;
    }
}
