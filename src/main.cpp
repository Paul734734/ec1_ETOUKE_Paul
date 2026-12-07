/*
 * =====================================================================
 *  main.cpp  --  FOURNI, NE PAS MODIFIER
 *  Lit un devis sur l'entrée standard, calcule et affiche le document.
 *    ./devis < data/devis_ct01.txt        code de retour : 0 = ok, 1 = erreurs de lecture, 2 = calcul impossible
 * =====================================================================
 */
#include <iostream>

#include "affichage.hpp"
#include "devis.hpp"
#include "lettres.hpp"

int main()
{
    Devis d;
    std::vector<std::string> erreurs;
    if (!lireDevis(std::cin, d, erreurs)) {
        for (const std::string& e : erreurs) std::cerr << e << "\n";
        return 1;
    }
    Totaux t;
    std::vector<Montant> sousTotaux;
    std::string erreur;
    if (!calculerDevis(d, t, sousTotaux, erreur)) {
        std::cerr << "calcul impossible : " << erreur << "\n";
        return 2;
    }
    afficherDevis(std::cout, d, sousTotaux);
    std::cout << afficherTotaux(t, d.exonere);
    std::cout << "\nArrete a la somme de : " << montantEnLettres(t.ttc) << "\n";
    return 0;
}
