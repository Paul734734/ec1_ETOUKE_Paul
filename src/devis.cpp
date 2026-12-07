// devis.cpp -- EXERCICE 4 : A COMPLETER (lire devis.hpp, qui contient les specifications)
#include "devis.hpp"

#include "montants.hpp"   // montantLigne, montantRemise, montantTVA (exercice 1)

bool validerLigne(const Ligne& l, std::string& erreur)
{
    // TODO : controles dans l'ordre indique ; UNITES_AUTORISEES (types.hpp) liste les unites valides.
    (void)l;
    erreur = "A FAIRE";
    return false;
}

bool sousTotal(const Section& s, Montant& resultat, std::string& erreur)
{
    // TODO : pour chaque ligne : validerLigne puis montantLigne ; cumuler en surveillant le depassement.
    (void)s; (void)resultat;
    erreur = "A FAIRE";
    return false;
}

bool calculerDevis(const Devis& d, Totaux& totaux, std::vector<Montant>& sousTotaux,
                   std::string& erreur)
{
    // TODO : ne modifier totaux et sousTotaux qu'en cas de SUCCES.
    (void)d; (void)totaux; (void)sousTotaux;
    erreur = "A FAIRE";
    return false;
}

const Ligne* ligneLaPlusChere(const Section& s)
{
    // TODO : retourner l'ADRESSE d'un element de s.lignes (jamais d'une copie locale !).
    (void)s;
    return nullptr;
}

void trierParMontantDecroissant(Section& s)
{
    // TODO : tri stable (le tri a bulles, ou un tri par insertion, l'est si on echange sur « strictement < »).
    (void)s;
}
