// numeros.cpp -- EXERCICE 2 : A COMPLETER (lire numeros.hpp, qui contient les specifications)
#include "numeros.hpp"

// Vous pouvez ajouter ici des fonctions auxiliaires (de preference dans un namespace anonyme).

std::string genererNumero(const std::string& type, int annee, int sequence)
{
    // TODO : valider, puis construire "TYPE-ANNEE-SSSS" (zeros a gauche jusqu'a 4 chiffres).
    (void)type; (void)annee; (void)sequence;
    return "";
}

bool analyserNumero(const std::string& texte, std::string& type, int& annee, int& sequence,
                    std::string& erreur)
{
    // TODO : decouper sur '-' (en gardant les morceaux vides), puis controler dans l'ordre indique.
    (void)texte; (void)type; (void)annee; (void)sequence;
    erreur = "A FAIRE";
    return false;
}

bool sansTrou(const std::vector<std::string>& numeros, std::string& erreur)
{
    // TODO : parcourir la liste ; reutiliser analyserNumero ; attendu = 1, 2, 3, ...
    (void)numeros;
    erreur = "A FAIRE";
    return false;
}
