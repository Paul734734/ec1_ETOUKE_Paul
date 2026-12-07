// montants.cpp -- EXERCICE 1 : A COMPLETER (lire montants.hpp, qui contient les specifications)
#include "montants.hpp"

#include <limits>   // std::numeric_limits<std::int64_t>::max() donne le plus grand int64_t

bool montantLigne(std::int64_t quantite, std::int64_t personnes, Montant prixUnitaire,
                  Montant& resultat, std::string& erreur)
{
    // TODO : controler dans l'ordre indique, detecter le depassement AVANT de multiplier
    //        (a * b tient dans un int64_t  <=>  a <= MAX / b, pour a, b > 0), puis calculer.
    (void)quantite; (void)personnes; (void)prixUnitaire; (void)resultat;
    erreur = "A FAIRE";
    return false;
}

Montant appliquerTaux(Montant base, std::int64_t tauxCentiemes)
{
    // TODO : base x taux / 10000, arrondi half-up, en entiers (aucun double !).
    (void)base; (void)tauxCentiemes;
    return 0;
}

Montant montantRemise(Montant htBrut, std::int64_t remiseCentiemes)
{
    // TODO : reutiliser appliquerTaux.
    (void)htBrut; (void)remiseCentiemes;
    return 0;
}

Montant montantTVA(Montant htNet, bool exonere)
{
    // TODO : 0 si exonere, sinon appliquerTaux avec TAUX_TVA_CENTIEMES.
    (void)htNet; (void)exonere;
    return 0;
}
