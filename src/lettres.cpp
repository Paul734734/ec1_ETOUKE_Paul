// lettres.cpp EXERCICE 3 : montant en lettres
#include "lettres.hpp"

namespace {

// Tables fournies (inutile de les retaper).
const char* const UNITES[20] = {"zero", "un", "deux", "trois", "quatre", "cinq", "six", "sept",
                                "huit", "neuf", "dix", "onze", "douze", "treize", "quatorze",
                                "quinze", "seize", "dix-sept", "dix-huit", "dix-neuf"};
const char* const DIZAINES[7] = {"", "", "vingt", "trente", "quarante", "cinquante", "soixante"};

// 'final' vaut true si le groupe est le DERNIER mot du nombre : « quatre-vingts » et
// « deux cents » prennent un 's' seulement a la fin, et jamais devant « mille ».

// De 1 a 99
std::string sousCent(int n, bool final)
{
    if (n < 20) {
        return UNITES[n];
    }

    int dizaine = n / 10;
    int unite = n % 10;

    if (dizaine <= 6) {                       // 20 a 69
        std::string texte = DIZAINES[dizaine];
        if (unite == 1) {
            texte += " et un";                // vingt et un, trente et un...
        } else if (unite > 1) {
            texte += "-" + std::string(UNITES[unite]);
        }
        return texte;
    }

    if (dizaine == 7) {                       // 70 a 79 : soixante + (10 a 19)
        if (unite == 1) {
            return "soixante et onze";
        }
        return "soixante-" + std::string(UNITES[10 + unite]);
    }

    // 80 a 99 : quatre-vingt + (0 a 19)
    if (n == 80) {
        return final ? "quatre-vingts" : "quatre-vingt";
    }
    return "quatre-vingt-" + std::string(UNITES[n - 80]);
}

// De 1 a 999
std::string sousMille(int n, bool final)
{
    int centaines = n / 100;
    int reste = n % 100;

    if (centaines == 0) {
        return sousCent(reste, final);
    }

    std::string texte;
    if (centaines == 1) {
        texte = "cent";
    } else {
        texte = std::string(UNITES[centaines]) + " cent";
        if (reste == 0 && final) {
            texte += "s";                     // deux cents (mais deux cent un, deux cent mille)
        }
    }
    if (reste > 0) {
        texte += " " + sousCent(reste, final);
    }
    return texte;
}

// Ajoute 'morceau' a 'texte' avec un espace entre les deux.
void ajouter(std::string& texte, const std::string& morceau)
{
    if (!texte.empty()) {
        texte += " ";
    }
    texte += morceau;
}

}  // namespace

std::string enLettres(std::int64_t n)
{
    if (n < 0 || n > 999999999) {
        return "";
    }
    if (n == 0) {
        return "zero";
    }

    int millions = static_cast<int>(n / 1000000);
    int milliers = static_cast<int>((n / 1000) % 1000);
    int reste = static_cast<int>(n % 1000);

    std::string texte;

    if (millions > 0) {
        // « million » est un nom : le groupe qui le precede est donc accorde (final = true)
        ajouter(texte, sousMille(millions, true) + (millions == 1 ? " million" : " millions"));
    }
    if (milliers > 0) {
        if (milliers == 1) {
            ajouter(texte, "mille");          // jamais « un mille »
        } else {
            ajouter(texte, sousMille(milliers, false) + " mille");
        }
    }
    if (reste > 0) {
        ajouter(texte, sousMille(reste, true));
    }
    return texte;
}

std::string montantEnLettres(Montant n)
{
    if (n < 0 || n > 999999999) {
        return "";
    }
    std::string texte = enLettres(n);

    if (n == 0 || n == 1) {
        return texte + " franc CFA";
    }
    if (n >= 1000000 && n % 1000000 == 0) {
        return texte + " de francs CFA";      // deux millions de francs CFA
    }
    return texte + " francs CFA";
}
