/*  affichage.hpp -- EXERCICE 5 : formatage, lecture robuste d'un devis (séance 6).  */
#ifndef EC1_AFFICHAGE_HPP
#define EC1_AFFICHAGE_HPP

#include <cstdint>
#include <istream>
#include <string>
#include <vector>

#include "types.hpp"

// Lit un entier décimal signé. Syntaxe acceptée : un '-' facultatif, puis AU MOINS un chiffre, rien d'autre.
// Refusés : "", "-", "12abc", " 12", "12 ", "+5", "1e3", "0x10", "--5", et tout nombre hors int64_t.
// Retourne true et écrit 'v' si le texte est valide ; sinon false et 'v' n'est pas modifié.
bool lireEntier(const std::string& texte, std::int64_t& v);

// "1988000" -> "1 988 000" (un espace tous les 3 chiffres) ; -15300 -> "-15 300" ; 0 -> "0".
std::string formaterMontant(Montant m);

// Complète avec des espaces pour atteindre 'largeur' OCTETS (aDroite : espaces à gauche ;
// aGauche : espaces à droite). Si s est déjà au moins aussi long, retourne s inchangée.
std::string aDroite(const std::string& s, std::size_t largeur);
std::string aGauche(const std::string& s, std::size_t largeur);

// Bloc des totaux, 5 lignes, chacune de la forme  aGauche(libelle, 22) + aDroite(montant, 12) + "\n" :
//   Total HT brut / Remise (montant précédé de '-') / Net HT / TVA 19,25 % (ou "TVA (exonere)") / Total TTC
std::string afficherTotaux(const Totaux& t, bool exonere);

// Lit un devis au format texte (voir le sujet, annexe A). Efface d et erreurs au départ.
// Retourne true si AUCUNE erreur n'a été trouvée. Chaque erreur est ajoutée à 'erreurs' sous la forme
// "ligne <n> : <motif>" ; la lecture continue après une erreur. Détail des motifs : voir le sujet.
bool lireDevis(std::istream& in, Devis& d, std::vector<std::string>& erreurs);

// ---- FOURNIS (affichage_fourni.cpp) : ne pas modifier ----
std::vector<std::string> decouper(const std::string& s, char separateur);   // garde les champs vides
void afficherDevis(std::ostream& out, const Devis& d, const std::vector<Montant>& sousTotaux);

#endif
