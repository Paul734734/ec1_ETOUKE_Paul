// numeros.cpp  EXERCICE 2 : numeros de documents
#include "numeros.hpp"

namespace {

// Decoupe 's' sur le caractere 'sep' en gardant les morceaux vides.
// "FAC--0001" -> {"FAC", "", "0001"} ; "" -> {""}
std::vector<std::string> decouperSur(const std::string& s, char sep)
{
    std::vector<std::string> morceaux;
    std::string courant;
    for (char c : s) {
        if (c == sep) {
            morceaux.push_back(courant);
            courant.clear();
        } else {
            courant += c;
        }
    }
    morceaux.push_back(courant);   // le dernier morceau (peut etre vide)
    return morceaux;
}

// Vrai si 's' n'est pas vide et ne contient que des chiffres.
bool toutChiffres(const std::string& s)
{
    if (s.empty()) return false;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

bool typeValide(const std::string& type)
{
    return type == "DEV" || type == "FAC" || type == "AV";
}

}  // namespace

std::string genererNumero(const std::string& type, int annee, int sequence)
{
    if (!typeValide(type)) return "";
    if (annee < 2000 || annee > 2999) return "";
    if (sequence < 1 || sequence > 999999) return "";

    // Sequence completee a gauche par des zeros jusqu'a 4 chiffres
    std::string seq = std::to_string(sequence);
    while (seq.size() < 4) {
        seq = "0" + seq;
    }
    return type + "-" + std::to_string(annee) + "-" + seq;
}

bool analyserNumero(const std::string& texte, std::string& type, int& annee, int& sequence,
                    std::string& erreur)
{
    std::vector<std::string> morceaux = decouperSur(texte, '-');

    // 1) Il faut exactement 3 morceaux
    if (morceaux.size() != 3) {
        erreur = "format invalide";
        return false;
    }

    // 2) Type
    if (!typeValide(morceaux[0])) {
        erreur = "type inconnu";
        return false;
    }

    // 3) Annee : exactement 4 chiffres, entre 2000 et 2999 (donc elle commence par 2)
    const std::string& a = morceaux[1];
    if (a.size() != 4 || !toutChiffres(a) || a[0] != '2') {
        erreur = "annee invalide";
        return false;
    }
    int valeurAnnee = std::stoi(a);   // 4 chiffres : pas de risque de depassement

    // 4) Sequence : chiffres seulement, de 4 a 9 chiffres, valeur >= 1
    const std::string& s = morceaux[2];
    if (!toutChiffres(s) || s.size() < 4 || s.size() > 9) {
        erreur = "sequence invalide";
        return false;
    }
    int valeurSeq = std::stoi(s);     // 9 chiffres maximum : tient dans un int
    if (valeurSeq == 0) {
        erreur = "sequence invalide";
        return false;
    }

    // Tout est bon : on ne modifie les parametres qu'a la fin
    type = morceaux[0];
    annee = valeurAnnee;
    sequence = valeurSeq;
    erreur.clear();
    return true;
}

bool sansTrou(const std::vector<std::string>& numeros, std::string& erreur)
{
    std::string typeRef;
    int anneeRef = 0;

    for (std::size_t i = 0; i < numeros.size(); ++i) {
        std::string type, motif;
        int annee = 0, sequence = 0;

        // Numero invalide ?
        if (!analyserNumero(numeros[i], type, annee, sequence, motif)) {
            erreur = "numero invalide : " + numeros[i] + " (" + motif + ")";
            return false;
        }

        // Le premier numero fixe le type et l'annee de reference
        if (i == 0) {
            typeRef = type;
            anneeRef = annee;
        } else if (type != typeRef || annee != anneeRef) {
            erreur = "type ou annee different : " + numeros[i];
            return false;
        }

        // Sequence attendue : 1, 2, 3, ...
        int attendu = static_cast<int>(i) + 1;
        if (sequence > attendu) {
            erreur = "trou avant : " + numeros[i];
            return false;
        }
        if (sequence < attendu) {
            erreur = "doublon ou desordre : " + numeros[i];
            return false;
        }
    }

    erreur.clear();
    return true;
}
