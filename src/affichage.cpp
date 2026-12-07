// affichage.cpp -- EXERCICE 5 : formatage et lecture robuste d'un devis
#include "affichage.hpp"

#include <limits>

#include "devis.hpp"   // validerLigne (exercice 4) sera utile a lireDevis

bool lireEntier(const std::string& texte, std::int64_t& v)
{
    // Syntaxe : un '-' facultatif, puis au moins un chiffre, rien d'autre.
    // On verifie tout nous-memes (stoll accepte des espaces et un '+').
    std::size_t debut = 0;
    bool negatif = false;
    if (!texte.empty() && texte[0] == '-') {
        negatif = true;
        debut = 1;
    }
    if (debut >= texte.size()) {
        return false;   // "" ou "-"
    }

    // Plus grande valeur absolue permise : 2^63 - 1 (ou 2^63 si negatif)
    const unsigned long long MAX_POS =
        static_cast<unsigned long long>(std::numeric_limits<std::int64_t>::max());
    const unsigned long long limite = negatif ? MAX_POS + 1 : MAX_POS;

    unsigned long long valeur = 0;
    for (std::size_t i = debut; i < texte.size(); ++i) {
        char c = texte[i];
        if (c < '0' || c > '9') {
            return false;
        }
        unsigned long long chiffre = static_cast<unsigned long long>(c - '0');
        // valeur * 10 + chiffre ne doit pas depasser la limite
        if (valeur > (limite - chiffre) / 10) {
            return false;
        }
        valeur = valeur * 10 + chiffre;
    }

    if (!negatif) {
        v = static_cast<std::int64_t>(valeur);
    } else if (valeur == MAX_POS + 1) {
        v = std::numeric_limits<std::int64_t>::min();
    } else {
        v = -static_cast<std::int64_t>(valeur);
    }
    return true;
}

std::string formaterMontant(Montant m)
{
    bool negatif = (m < 0);
    // Valeur absolue calculee en non signe (valable meme pour le plus petit int64_t)
    unsigned long long absolu = negatif ? 0ULL - static_cast<unsigned long long>(m)
                                        : static_cast<unsigned long long>(m);
    std::string chiffres = std::to_string(absolu);

    std::string resultat;
    int compteur = 0;
    // On parcourt de droite a gauche et on met un espace tous les 3 chiffres
    for (std::size_t i = chiffres.size(); i > 0; --i) {
        if (compteur == 3) {
            resultat = " " + resultat;
            compteur = 0;
        }
        resultat = chiffres[i - 1] + resultat;
        ++compteur;
    }
    if (negatif) {
        resultat = "-" + resultat;
    }
    return resultat;
}

std::string aDroite(const std::string& s, std::size_t largeur)
{
    if (s.size() >= largeur) {
        return s;
    }
    return std::string(largeur - s.size(), ' ') + s;
}

std::string aGauche(const std::string& s, std::size_t largeur)
{
    if (s.size() >= largeur) {
        return s;
    }
    return s + std::string(largeur - s.size(), ' ');
}

std::string afficherTotaux(const Totaux& t, bool exonere)
{
    std::string libelleTva = exonere ? "TVA (exonere)" : "TVA 19,25 %";
    std::string texte;
    texte += aGauche("Total HT brut", 22) + aDroite(formaterMontant(t.htBrut), 12) + "\n";
    texte += aGauche("Remise", 22) + aDroite(formaterMontant(-t.remise), 12) + "\n";   // 0 reste "0"
    texte += aGauche("Net HT", 22) + aDroite(formaterMontant(t.htNet), 12) + "\n";
    texte += aGauche(libelleTva, 22) + aDroite(formaterMontant(t.tva), 12) + "\n";
    texte += aGauche("Total TTC", 22) + aDroite(formaterMontant(t.ttc), 12) + "\n";
    return texte;
}

namespace {

// Texte situe apres le premier ';' de la ligne (vide s'il n'y a pas de ';').
// Sert pour CLIENT et SECTION : « tout le reste de la ligne », ';' compris.
std::string resteDeLaLigne(const std::string& ligne)
{
    std::size_t pos = ligne.find(';');
    if (pos == std::string::npos) {
        return "";
    }
    return ligne.substr(pos + 1);
}

}  // namespace

bool lireDevis(std::istream& in, Devis& d, std::vector<std::string>& erreurs)
{
    d = Devis();
    erreurs.clear();

    bool clientDefini = false;
    std::string ligne;
    int numero = 0;

    while (std::getline(in, ligne)) {
        ++numero;

        // Fin de ligne Windows acceptee
        if (!ligne.empty() && ligne[ligne.size() - 1] == '\r') {
            ligne.erase(ligne.size() - 1);
        }
        // Lignes vides et commentaires : ignores (mais deja comptes)
        if (ligne.empty() || ligne[0] == '#') {
            continue;
        }

        std::string prefixe = "ligne " + std::to_string(numero) + " : ";
        std::vector<std::string> champs = decouper(ligne, ';');
        const std::string& mot = champs[0];

        if (mot == "CLIENT") {
            std::string nom = resteDeLaLigne(ligne);
            if (nom.empty()) {
                erreurs.push_back(prefixe + "nom de client vide");
            } else if (clientDefini) {
                erreurs.push_back(prefixe + "client deja defini");
            } else {
                d.client = nom;
                clientDefini = true;
            }
        } else if (mot == "SECTION") {
            std::string titre = resteDeLaLigne(ligne);
            if (titre.empty()) {
                erreurs.push_back(prefixe + "titre de section vide");
            } else {
                Section s;
                s.titre = titre;
                d.sections.push_back(s);
            }
        } else if (mot == "FOURNITURE" || mot == "MAINOEUVRE") {
            bool fourniture = (mot == "FOURNITURE");

            // Ordre des controles : champs, section ouverte, entiers, validerLigne
            if (champs.size() != 5) {
                erreurs.push_back(prefixe + "nombre de champs incorrect (attendu 5)");
                continue;
            }
            if (d.sections.empty()) {
                erreurs.push_back(prefixe + "ligne hors section");
                continue;
            }

            Ligne l;
            l.designation = champs[1];
            std::int64_t a = 0, b = 0, c = 0;
            bool entiersOk = true;
            std::string fautif;   // premier entier illisible, lu de gauche a droite

            if (fourniture) {
                l.genre = Genre::Fourniture;
                l.unite = champs[2];
                l.personnes = 1;
                if (!lireEntier(champs[3], a)) {
                    entiersOk = false;
                    fautif = champs[3];
                } else if (!lireEntier(champs[4], b)) {
                    entiersOk = false;
                    fautif = champs[4];
                } else {
                    l.quantite = a;
                    l.prixUnitaire = b;
                }
            } else {
                l.genre = Genre::MainOeuvre;
                l.unite = "j";
                if (!lireEntier(champs[2], a)) {
                    entiersOk = false;
                    fautif = champs[2];
                } else if (!lireEntier(champs[3], b)) {
                    entiersOk = false;
                    fautif = champs[3];
                } else if (!lireEntier(champs[4], c)) {
                    entiersOk = false;
                    fautif = champs[4];
                } else {
                    l.quantite = a;
                    l.personnes = b;
                    l.prixUnitaire = c;
                }
            }
            if (!entiersOk) {
                erreurs.push_back(prefixe + "entier invalide : '" + fautif + "'");
                continue;
            }

            std::string motif;
            if (!validerLigne(l, motif)) {
                erreurs.push_back(prefixe + motif);
                continue;
            }
            d.sections.back().lignes.push_back(l);
        } else if (mot == "REMISE") {
            if (champs.size() != 2) {
                erreurs.push_back(prefixe + "nombre de champs incorrect (attendu 2)");
                continue;
            }
            std::int64_t valeur = 0;
            if (!lireEntier(champs[1], valeur)) {
                erreurs.push_back(prefixe + "entier invalide : '" + champs[1] + "'");
            } else if (valeur < 0 || valeur > TAUX_MAX_CENTIEMES) {
                erreurs.push_back(prefixe + "remise invalide");
            } else {
                d.remiseCentiemes = valeur;
            }
        } else if (mot == "TVA") {
            if (champs.size() == 2 && champs[1] == "OUI") {
                d.exonere = false;
            } else if (champs.size() == 2 && champs[1] == "NON") {
                d.exonere = true;
            } else {
                erreurs.push_back(prefixe + "valeur TVA invalide (OUI ou NON)");
            }
        } else {
            erreurs.push_back(prefixe + "mot-cle inconnu : " + mot);
        }
    }

    if (!clientDefini && d.sections.empty()) {
    erreurs.push_back("client manquant");
    }
    return erreurs.empty();
}
