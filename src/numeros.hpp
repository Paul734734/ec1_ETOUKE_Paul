/*  numeros.hpp -- EXERCICE 2 : numéros de documents (séance 6, chaînes).
 *  Format (RG-14) : TYPE-ANNEE-SEQUENCE   ex. FAC-2026-0001
 *    TYPE in {DEV, FAC, AV} ; ANNEE sur 4 chiffres (2000..2999) ;
 *    SEQUENCE : chiffres seulement, au moins 4 chiffres (zéros à gauche), valeur >= 1.  */
#ifndef EC1_NUMEROS_HPP
#define EC1_NUMEROS_HPP

#include <string>
#include <vector>

// Construit le numéro. Retourne "" si type, annee ou sequence est invalide
// (sequence valide : 1..999999 ; elle est complétée à gauche par des zéros jusqu'à 4 chiffres).
std::string genererNumero(const std::string& type, int annee, int sequence);

// Analyse un numéro. Retourne true et remplit type/annee/sequence si le numéro est valide.
// Sinon retourne false, écrit le motif dans 'erreur' ; type/annee/sequence ne sont pas modifiés.
// Motifs, contrôlés dans cet ordre :
//   "format invalide"    (il n'y a pas exactement 3 morceaux séparés par '-')
//   "type inconnu"       (type différent de DEV, FAC, AV ; la casse compte)
//   "annee invalide"     (pas 4 chiffres, ou hors 2000..2999)
//   "sequence invalide"  (vide, non numérique, moins de 4 chiffres, plus de 9 chiffres, ou valeur 0)
bool analyserNumero(const std::string& texte, std::string& type, int& annee, int& sequence,
                    std::string& erreur);

// Vérifie qu'une liste de numéros, DANS L'ORDRE D'EMISSION, est sans trou ni doublon (RG-14) :
// même type, même année, séquences 1, 2, 3, ... Retourne true si la liste est vide.
// Sinon false et 'erreur' (premier problème rencontré) :
//   "numero invalide : <numero> (<motif d'analyserNumero>)"
//   "type ou annee different : <numero>"
//   "trou avant : <numero>"             (séquence plus grande que celle attendue)
//   "doublon ou desordre : <numero>"    (séquence plus petite que celle attendue)
bool sansTrou(const std::vector<std::string>& numeros, std::string& erreur);

#endif
