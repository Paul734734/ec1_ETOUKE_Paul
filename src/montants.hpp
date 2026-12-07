/*  montants.hpp -- EXERCICE 1 : arithmétique exacte des montants (séance 2).  */
#ifndef EC1_MONTANTS_HPP
#define EC1_MONTANTS_HPP

#include <string>

#include "types.hpp"

// Calcule quantite x personnes x prixUnitaire.
//  - retourne true et écrit 'resultat' si tout est valide ;
//  - sinon retourne false, écrit le motif dans 'erreur' et NE MODIFIE PAS 'resultat'.
// Motifs (dans cet ordre de contrôle) :
//   "quantite invalide"                (quantite <= 0)
//   "nombre de personnes invalide"     (personnes <= 0)
//   "prix unitaire invalide"           (prixUnitaire <= 0)
//   "depassement de capacite"          (le produit ne tient pas dans un int64_t)
bool montantLigne(std::int64_t quantite, std::int64_t personnes, Montant prixUnitaire,
                  Montant& resultat, std::string& erreur);

// base x taux / 10000, arrondi à l'unité, demi-unité vers le HAUT (half-up),
// en arithmétique ENTIERE uniquement. Précondition : 0 <= base <= 10^12, 0 <= taux <= 10000.
Montant appliquerTaux(Montant base, std::int64_t tauxCentiemes);

// Montant de la remise : appliquerTaux(htBrut, remiseCentiemes).
Montant montantRemise(Montant htBrut, std::int64_t remiseCentiemes);

// TVA à 19,25 % de htNet ; 0 si le document est exonéré.
Montant montantTVA(Montant htNet, bool exonere);

#endif
