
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

inline std::string getNomSemFourchette(int id) {
    return "/sem_fourchette_" + std::to_string(id);
}

#endif /* SolutionEtudiant_hpp */
