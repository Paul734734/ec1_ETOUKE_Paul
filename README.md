# Evaluation continue pratique -- ISTILE C/C++ -- ETOUKE Paul (matricule 4869)

Projet : noyau de calcul « Factures & Devis ».

## Compiler et tester

    make            # construit ./devis
    make test       # tests visibles, un executable par exercice
    make recette    # compare ./devis aux sorties attendues
    make asan       # tests avec AddressSanitizer et UBSan

## Etat d'avancement (a mettre a jour avant de rendre)

| Exercice               | Etat (fait / partiel / non fait) | Remarque                                                                                      |
| ---------------------- | -------------------------------- | --------------------------------------------------------------------------------------------- |
| 1 Montants             | fait                             | tests visibles 29/29, debordement detecte avant la multiplication, arrondi half-up en entiers |
| 2 Numeros              | fait                             | tests visibles 29/29, motifs de refus dans l'ordre du sujet                                   |
| 3 Lettres              | fait                             | tests visibles 27/27, bonus millions inclus                                                   |
| 4 Devis                | fait                             | tests visibles 42/42, tri stable (insertion), pointeur vers un element du vecteur             |
| 5 Affichage et lecture | fait                             | tests visibles 49/49, make recette identique sur les 4 fichiers                               |

## Declaration.

Epreuve individuelle. Aucune aide humaine ni outil d'IA utilises : oui / non (precisez).
