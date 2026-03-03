#include <UnitTest++.h>

// 2. Inclure le fichier (.hpp) de la classe que l'on veut tester
// Exemple : #include "../../src/models/Player.hpp"

// 3. Définir une SUITE (C'est comme un "dossier" de tests pour bien ranger les résultats)
SUITE(NomDeLaClasseTest) {

    // 4. Écrire les tests (Un TEST = Une vérification précise)
    TEST(NomDuTest_CeQuiDoitSePasser) {
        
        // --- ÉTAPE 1 : PRÉPARATION (Arrange) ---
        // Exemple : Player p(1, "Anmol");
        int resultatAttendu = 5;

        // --- ÉTAPE 2 : ACTION (Act) ---
        // Exemple : p.addMoney(100);
        int resultatReel = 2 + 3;

        // --- ÉTAPE 3 : VÉRIFICATION (Assert) ---
        // On demande à UnitTest++ de vérifier si c'est correct
        CHECK_EQUAL(resultatAttendu, resultatReel); 
        
        // Autres vérifications possibles :
        // CHECK(unBooleen == true);
        // CHECK_CLOSE(3.14, valeurFloat, 0.01); // Pour les nombres à virgule
    }

}
