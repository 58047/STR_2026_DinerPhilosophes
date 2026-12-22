
#ifndef SolutionEtudiant_hpp
#define SolutionEtudiant_hpp

#include <iostream>
#include <string>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>      // Pour O_CREAT, O_EXCL
#include <sys/stat.h>   // Pour les droits d'accès (0644)
#include <cstdlib>		// Random

extern int* idsPhilosophes;
extern pthread_t threadOrdonnanceur;
extern sem_t** semPeutToucherFourchettes;
extern sem_t* semFiniManger;

inline std::string getNomSemFourchette(int id) {
    return "/sem_fourchette_" + std::to_string(id);
}

inline std::string getNomSemAutorisation(int id) {
    return "/sem_autorisation_" + std::to_string(id);
}

#define _SEM_FINI_MANGER "/sem_fini_miammiam"

void* fctOrdonnanceur(void* arg);

#endif /* SolutionEtudiant_hpp */
