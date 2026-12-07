/*
 * =====================================================================
 *  types.hpp  --  FOURNI, NE PAS MODIFIER
 *  Types communs du noyau « Factures & Devis » (projet ISTILE 2026-27).
 * =====================================================================
 */
#ifndef EC1_TYPES_HPP
#define EC1_TYPES_HPP

#include <cstdint>
#include <string>
#include <vector>

// Un montant en FCFA est un ENTIER exact : jamais de float ni de double (EOO-05).
using Montant = std::int64_t;

// Taux exprimés en CENTIEMES de pour cent : 1925 = 19,25 % ; 200 = 2 % ; 10000 = 100 %.
constexpr std::int64_t TAUX_TVA_CENTIEMES = 1925;
constexpr std::int64_t TAUX_MAX_CENTIEMES = 10000;

// Liste fermée des unités (RG-5).
const std::vector<std::string> UNITES_AUTORISEES = {"U", "ml", "m2", "RQ", "FF", "kg", "h", "j"};

enum class Genre { Fourniture, MainOeuvre };

// Une ligne de document.
//   fourniture   : quantite x prixUnitaire            (personnes vaut 1)
//   main-d'oeuvre: quantite = jours, personnes, prixUnitaire = prix journalier (RG-10)
// Dans les deux cas : montant = quantite x personnes x prixUnitaire.
struct Ligne {
    Genre genre = Genre::Fourniture;
    std::string designation;
    std::string unite;
    std::int64_t quantite = 0;
    std::int64_t personnes = 1;
    Montant prixUnitaire = 0;
};

struct Section {
    std::string titre;
    std::vector<Ligne> lignes;
};

struct Devis {
    std::string client;
    std::vector<Section> sections;
    std::int64_t remiseCentiemes = 0;   // 200 = remise de 2 %
    bool exonere = false;               // true : TVA = 0
};

struct Totaux {
    Montant htBrut = 0;
    Montant remise = 0;
    Montant htNet = 0;
    Montant tva = 0;
    Montant ttc = 0;
};

// Montant d'une ligne SANS aucune vérification (à n'utiliser que sur des lignes déjà validées).
inline Montant montantBrut(const Ligne& l) { return l.quantite * l.personnes * l.prixUnitaire; }

#endif
