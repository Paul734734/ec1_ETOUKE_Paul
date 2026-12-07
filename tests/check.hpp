/*
 * check.hpp -- mini-cadre de tests FOURNI (ne pas modifier).
 * Chaque test_exN.cpp affiche ses echecs, un resume lisible, puis une ligne machine "@@exN ok total".
 * Code de retour : 0 si tous les tests de l'exercice passent, 1 sinon.
 */
#ifndef EC1_CHECK_HPP
#define EC1_CHECK_HPP

#include <iostream>
#include <sstream>
#include <string>

struct Compteur { int ok = 0, total = 0; };
inline Compteur& principal() { static Compteur c; return c; }
inline Compteur& bonus()     { static Compteur c; return c; }
inline Compteur*& courant()  { static Compteur* p = &principal(); return p; }

#define GROUPE(titre)  std::cout << "  - " << (titre) << "\n"
#define MODE_BONUS()   (courant() = &bonus())

template <class A, class B>
inline void verifierEgal(const A& obtenu, const B& attendu, const char* expr, int ligne)
{
    ++courant()->total;
    if (obtenu == attendu) { ++courant()->ok; return; }
    std::ostringstream o, a;
    o << obtenu; a << attendu;
    std::cout << "    ECHEC (ligne " << ligne << ") " << expr << "\n        obtenu  : [" << o.str()
              << "]\n        attendu : [" << a.str() << "]\n";
}

#define CHECK(cond)                                                                   \
    do {                                                                              \
        ++courant()->total;                                                           \
        if (cond) ++courant()->ok;                                                    \
        else std::cout << "    ECHEC (ligne " << __LINE__ << ") " #cond "\n";         \
    } while (0)

#define CHECK_EQ(obtenu, attendu) verifierEgal((obtenu), (attendu), #obtenu, __LINE__)

inline int terminer(const char* nom)
{
    std::cout << "[" << nom << "] " << principal().ok << " / " << principal().total << " tests reussis\n";
    std::cout << "@@" << nom << " " << principal().ok << " " << principal().total << "\n";
    if (bonus().total > 0) {
        std::cout << "[" << nom << " bonus] " << bonus().ok << " / " << bonus().total << " tests reussis\n";
        std::cout << "@@" << nom << "_bonus " << bonus().ok << " " << bonus().total << "\n";
    }
    return (principal().ok == principal().total) ? 0 : 1;
}
#endif
