/*
 * =====================================================================
 *  affichage_fourni.cpp  --  FOURNI, NE PAS MODIFIER
 *  decouper() et afficherDevis() : utilisés par main.cpp et par les tests.
 * =====================================================================
 */
#include <ostream>

#include "affichage.hpp"

std::vector<std::string> decouper(const std::string& s, char separateur)
{
    std::vector<std::string> champs(1);
    for (char c : s) {
        if (c == separateur) champs.emplace_back();
        else                 champs.back().push_back(c);
    }
    return champs;
}

void afficherDevis(std::ostream& out, const Devis& d, const std::vector<Montant>& sousTotaux)
{
    static const char* const ROMAINS[] = {"I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X"};
    out << "DEVIS pour : " << d.client << "\n";
    for (std::size_t i = 0; i < d.sections.size(); ++i) {
        const Section& s = d.sections[i];
        out << "\n" << (i < 10 ? ROMAINS[i] : "?") << " - " << s.titre << "\n";
        for (std::size_t k = 0; k < s.lignes.size(); ++k) {
            const Ligne& l = s.lignes[k];
            const std::string qte = l.genre == Genre::MainOeuvre
                ? std::to_string(l.quantite) + "x" + std::to_string(l.personnes)
                : std::to_string(l.quantite);
            out << aDroite(std::to_string(k + 1), 3) << " " << aGauche(l.designation, 34) << " "
                << aGauche(l.unite, 3) << aDroite(qte, 6) << aDroite(formaterMontant(l.prixUnitaire), 10)
                << aDroite(formaterMontant(montantBrut(l)), 12) << "\n";
        }
        if (i < sousTotaux.size())
            out << aGauche("    Sous-total " + std::string(i < 10 ? ROMAINS[i] : "?"), 55)
                << aDroite(formaterMontant(sousTotaux[i]), 12) << "\n";
    }
    out << "\n";
}
