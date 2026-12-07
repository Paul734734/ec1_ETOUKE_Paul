// lettres.cpp -- EXERCICE 3 : A COMPLETER (lire lettres.hpp, qui contient les specifications)
#include "lettres.hpp"

namespace {

// Tables fournies (inutile de les retaper).
const char* const UNITES[20] = {"zero", "un", "deux", "trois", "quatre", "cinq", "six", "sept",
                                "huit", "neuf", "dix", "onze", "douze", "treize", "quatorze",
                                "quinze", "seize", "dix-sept", "dix-huit", "dix-neuf"};
const char* const DIZAINES[7] = {"", "", "vingt", "trente", "quarante", "cinquante", "soixante"};

// Suggestion de decoupage (a vous de decider) :
//   std::string sousCent(int n, bool final);    // 1..99
//   std::string sousMille(int n, bool final);   // 1..999
// 'final' vaut true si le groupe est le DERNIER mot du nombre : « quatre-vingts » et « deux cents »
// prennent un 's' seulement a la fin, et jamais devant « mille ».

}  // namespace

std::string enLettres(std::int64_t n)
{
    // TODO
    (void)n; (void)UNITES; (void)DIZAINES;
    return "";
}

std::string montantEnLettres(Montant n)
{
    // TODO : enLettres(n) + " franc CFA" ou " francs CFA" (voir lettres.hpp).
    (void)n;
    return "";
}
