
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

int* idsPhilosophes = NULL;

void initialisation()
{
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

    threadsPhilosophes = new pthread_t[NB_PHILOSOPHES];
	idsPhilosophes = new int[NB_PHILOSOPHES];
    instantDebut = time(NULL);

	for (int i = 0; i < NB_PHILOSOPHES; i++) {
		idsPhilosophes[i] = i;
		pthread_create(&threadsPhilosophes[i], NULL, vieDuPhilosophe, &idsPhilosophes[i]);
	}
}


void* vieDuPhilosophe(void* idPtr)
{
    int id = * ((int*)idPtr);

    pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);
    pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);

    pthread_mutex_lock(&mutexCout);
    std::cout << "Philosophe " << id << " démarré." << std::endl;
    pthread_mutex_unlock(&mutexCout);

    while(1) {
        usleep(10000000);
        pthread_testcancel();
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
	if (threadsPhilosophes != NULL) {
		for (int i = 0; i < NB_PHILOSOPHES; i++) {
			pthread_cancel(threadsPhilosophes[i]);
		}
		for (int i = 0; i < NB_PHILOSOPHES; i++) {
			pthread_join(threadsPhilosophes[i], NULL);
		}
		delete[] threadsPhilosophes;
		threadsPhilosophes = NULL;
	}

	if (idsPhilosophes != NULL) {
		delete[] idsPhilosophes;
		idsPhilosophes = NULL;
	}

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
