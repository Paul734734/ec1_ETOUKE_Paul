//  EXERCICE 1 : Montants exacts
#include "montants.hpp"

#include <limits>   // std::numeric_limits<std::int64_t>::max() donne le plus grand int64_t

bool montantLigne(std::int64_t quantite, std::int64_t personnes, Montant prixUnitaire,
                  Montant& resultat, std::string& erreur)
{
    const std::int64_t MAX = std::numeric_limits<std::int64_t>::max();

    // 1) Controles, dans l'ordre du sujet
    if (quantite <= 0) {
        erreur = "quantite invalide";
        return false;
    }
    if (personnes <= 0) {
        erreur = "nombre de personnes invalide";
        return false;
    }
    if (prixUnitaire <= 0) {
        erreur = "prix unitaire invalide";
        return false;
    }

    // 2) Debordement : on teste AVANT de multiplier (a * b tient <=> a <= MAX / b)
    if (quantite > MAX / personnes) {
        erreur = "depassement de capacite";
        return false;
    }
    std::int64_t quantiteTotale = quantite * personnes;   // sans danger apres le test
    if (quantiteTotale > MAX / prixUnitaire) {
        erreur = "depassement de capacite";
        return false;
    }

    // 3) Tout est bon
    resultat = quantiteTotale * prixUnitaire;
    erreur.clear();
    return true;
}

Montant appliquerTaux(Montant base, std::int64_t tauxCentiemes)
{
    // base x taux / 10000, arrondi half-up : on ajoute la moitie du diviseur (5000)
    // avant la division entiere. Avec base <= 10^12 et taux <= 10^4, le produit
    // reste inferieur a 10^16 : il tient largement dans un int64_t.
    return (base * tauxCentiemes + 5000) / 10000;
}

Montant montantRemise(Montant htBrut, std::int64_t remiseCentiemes)
{
    return appliquerTaux(htBrut, remiseCentiemes);
}

Montant montantTVA(Montant htNet, bool exonere)
{
    if (exonere) {
        return 0;
    }
    return appliquerTaux(htNet, TAUX_TVA_CENTIEMES);
}
