/*  lettres.hpp -- EXERCICE 3 : montant en lettres (séances 3, 4 et 6).  */
#ifndef EC1_LETTRES_HPP
#define EC1_LETTRES_HPP

#include <string>

#include "types.hpp"

// Nombre en toutes lettres, orthographe française traditionnelle (cahier des charges §8) :
//   21 -> "vingt et un"        71 -> "soixante et onze"     80 -> "quatre-vingts"
//   81 -> "quatre-vingt-un"    91 -> "quatre-vingt-onze"   200 -> "deux cents"
//  201 -> "deux cent un"    80000 -> "quatre-vingt mille"  200000 -> "deux cent mille"
//    0 -> "zero" (sans accent dans cet exercice)    1000 -> "mille" (jamais "un mille")
// Domaine exigé : 0 <= n <= 999 999.  n < 0 -> retourne "".
// BONUS : 1 000 000 <= n <= 999 999 999  ("un million", "deux millions", ...).
std::string enLettres(std::int64_t n);

// enLettres(n) + " francs CFA".  Singulier si n vaut 0 ou 1 : "zero franc CFA", "un franc CFA".
// n < 0 -> "".  BONUS : un nombre ROND de millions prend « de » : "deux millions de francs CFA".
std::string montantEnLettres(Montant n);

#endif
