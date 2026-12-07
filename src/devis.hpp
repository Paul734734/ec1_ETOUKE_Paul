/*  devis.hpp -- EXERCICE 4 : calcul d'un devis (séances 4, 5 et 6).  */
#ifndef EC1_DEVIS_HPP
#define EC1_DEVIS_HPP

#include <string>
#include <vector>

#include "types.hpp"

// Valide une ligne. Retourne true, ou false + motif dans 'erreur'. Contrôles, dans cet ordre :
//   "designation vide"
//   "unite inconnue : <u>"                         (u absente de UNITES_AUTORISEES)
//   "quantite invalide"                            (quantite <= 0)
//   "nombre de personnes invalide"                 (personnes <= 0)
//   "prix unitaire invalide"                       (prixUnitaire <= 0)
//   "personnes doit valoir 1 pour une fourniture"  (genre Fourniture et personnes != 1)
//   "unite de main-d'oeuvre : j ou h"              (genre MainOeuvre et unite ni "j" ni "h")
bool validerLigne(const Ligne& l, std::string& erreur);

// Sous-total d'une section = somme des montants de ses lignes (utilise validerLigne et montantLigne).
// Section vide : sousTotal = 0, retourne true.
// Première ligne en défaut : retourne false, erreur = "ligne <k> : <motif>"  (k commence à 1).
// Dépassement de la somme : erreur = "depassement de capacite".
bool sousTotal(const Section& s, Montant& resultat, std::string& erreur);

// Calcule tous les totaux d'un devis (formules du cahier des charges §8) :
//   htBrut = somme des sous-totaux ; remise = montantRemise ; htNet = htBrut - remise ;
//   tva = montantTVA(htNet, exonere) ; ttc = htNet + tva.
// 'sousTotaux' reçoit un sous-total par section (dans l'ordre).
// Erreurs (retour false, 'totaux' non modifié) :
//   "devis vide"          (aucune section, ou htBrut == 0)
//   "remise invalide"     (remiseCentiemes hors de 0..10000)
//   "section <k> : <motif de sousTotal>"   (k commence à 1)
bool calculerDevis(const Devis& d, Totaux& totaux, std::vector<Montant>& sousTotaux,
                   std::string& erreur);

// Pointeur vers la ligne de montant le plus élevé (la PREMIERE en cas d'égalité),
// ou nullptr si la section est vide. Les lignes sont supposées valides.
const Ligne* ligneLaPlusChere(const Section& s);

// Trie les lignes par montant DECROISSANT. Tri STABLE : à montant égal, l'ordre initial est conservé.
void trierParMontantDecroissant(Section& s);

#endif
