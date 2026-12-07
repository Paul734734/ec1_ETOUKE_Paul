# Makefile -- Evaluation continue pratique (ISTILE, C/C++ et POO)
#   make          construit le programme ./devis
#   make test     construit et lance les tests visibles (un executable par exercice)
#   make recette  compare ./devis aux sorties attendues (dossier attendu/)
#   make asan     tests sous AddressSanitizer + UBSan
#   make clean
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O1 -g -Isrc -Itests
SRC      := src/montants.cpp src/numeros.cpp src/lettres.cpp src/devis.cpp src/affichage.cpp src/affichage_fourni.cpp
EX       := ex1 ex2 ex3 ex4 ex5

all: devis

devis: $(SRC) src/main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

# Chaque exercice a son test, lie uniquement aux fichiers dont il a besoin.
bin/ex1: tests/test_ex1.cpp src/montants.cpp
bin/ex2: tests/test_ex2.cpp src/numeros.cpp
bin/ex3: tests/test_ex3.cpp src/lettres.cpp
bin/ex4: tests/test_ex4.cpp src/devis.cpp src/montants.cpp
bin/ex5: tests/test_ex5.cpp src/affichage.cpp src/affichage_fourni.cpp src/devis.cpp src/montants.cpp
bin/ex%:
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ $^

test: $(addprefix bin/,$(EX))
	@for e in $(EX); do ./bin/$$e || true; done
	@echo; echo "Les tests visibles ne sont qu'une partie du bareme (des cas supplementaires sont executes a la correction)."

recette: devis
	@./devis < data/devis_ct01.txt    | diff -u attendu/devis_ct01.out -    && echo "ct01     : IDENTIQUE"
	@./devis < data/devis_exonere.txt | diff -u attendu/devis_exonere.out -  && echo "exonere  : IDENTIQUE"
	@./devis < data/devis_hostile.txt | diff -u attendu/devis_hostile.out -  && echo "hostile  : IDENTIQUE"
	@./devis < data/devis_erreurs.txt 2>&1 >/dev/null | diff -u attendu/devis_erreurs.err - && echo "erreurs  : IDENTIQUE"

asan: CXXFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer
asan: clean test

clean:
	rm -rf bin devis
.PHONY: all test recette asan clean
