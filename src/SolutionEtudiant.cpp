
#include <iostream>
#include <ctime> // time_t time()
#include <unistd.h> // entre autres : usleep
#include <semaphore.h>

#include "SolutionEtudiant.hpp"
#include "Header_Prof.h"

/// Chacune des 2 solutions doit implémenter les fonctions initialisation,
/// vieDuPhilosophe, actualiser... et terminerProgramme
/// Vous pouvez re-définir toutes ces fonctions dans #ifdef SOLUTION_1 ... #endif
/// puis plus loin dans #ifdef SOLUTION_2 ... #endif
///
/// Ou alors: déclarer 1 seule fois chaque fonction, et utiliser les defines dans
/// le corps même de l'implémentation de chaque fonction
#ifdef SOLUTION_1


void initialisation()
{
    instantDebut = time(NULL);

    pthread_mutex_init(&mutexEtats, NULL);
    pthread_mutex_init(&mutexCout, NULL);

    etatsPhilosophes = new char[NB_PHILOSOPHES];
    for (int i = 0; i < NB_PHILOSOPHES; i++) {
        etatsPhilosophes[i] = P_PENSE;
    }

    semFourchettes = new sem_t*[NB_PHILOSOPHES];
    for (int i = 0; i < NB_PHILOSOPHES; i++) {
        std::string nomSem = getNomSemFourchette(i);
        sem_unlink(nomSem.c_str());
        semFourchettes[i] = sem_open(nomSem.c_str(), O_CREAT | O_EXCL, 0644, 1);
    }
    std::cout << "Initialisation des " << NB_PHILOSOPHES << " fourchettes OK." << std::endl;
}


void* vieDuPhilosophe(void* idPtr)
{
    int id = * ((int*)idPtr);
    
    // Configuration du thread : il sera annulable à partir de n'importe quel point de préemption
    // (appel bloquant, appel système, etc...)
    pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);
    pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);
    
    while(1) {
        
        // ***** À implémenter : *****
        // - structure permettant le contrôle du philosphe
        // - prise/relâchement des fourchettes de gauche et de droite, au bon moment
        // - ordres de changement d'état et d'actualisation de l'affichage dans la foulée
        //     (grâce à : void actualiserEtAfficherEtatsPhilosophes(int, char))
        // - simulation des actions "manger" et "penser" par des appels à usleep(...)
        
        
        
        
        
        
        
        pthread_testcancel(); // point où l'annulation du thread est permise
    }
    
    return NULL;
}


void actualiserEtAfficherEtatsPhilosophes(int idPhilosopheChangeant, char nouvelEtat)
{
    // ***** À IMPLÉMENTER : PROTECTION ÉTATS *****
    // ***** À IMPLÉMENTER : PROTECTION CONSOLE *****
    
    etatsPhilosophes[idPhilosopheChangeant] = nouvelEtat;
    
    for (int i=0;i<NB_PHILOSOPHES;i++) {
        if (i==idPhilosopheChangeant)
            std::cout << "*";
        else
            std::cout << " ";
        std::cout << etatsPhilosophes[i];
        if (i==idPhilosopheChangeant)
            std::cout << "* ";
        else
            std::cout << "  ";
    }
    std::cout << "          (t=" << difftime(time(NULL), instantDebut) << ")" << std::endl;
}


void terminerProgramme()
{
    if (semFourchettes != NULL) {
        for (int i = 0; i < NB_PHILOSOPHES; i++) {
            if (semFourchettes[i] != NULL && semFourchettes[i] != SEM_FAILED) {
                sem_close(semFourchettes[i]);
                std::string nomSem = getNomSemFourchette(i);
                sem_unlink(nomSem.c_str());
            }
        }
        delete[] semFourchettes;
        semFourchettes = NULL;
    }

    if (etatsPhilosophes != NULL) {
        delete[] etatsPhilosophes;
        etatsPhilosophes = NULL;
    }

    pthread_mutex_destroy(&mutexEtats);
    pthread_mutex_destroy(&mutexCout);

    std::cout << "Nettoyage des ressources terminé." << std::endl;
}


#endif  // #ifdef OLUTION_1
