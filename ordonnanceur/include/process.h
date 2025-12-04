#ifndef PROCESS_H
#define PROCESS_H

typedef struct {
    int id;            // Numéro du processus (nécessaire pour l'affichage)
    char name[20];     // (optionnel) nom du processus
    int arrival;       // Temps d'arrivée
    int burst;         // Durée
    int priority;      // Priorité (pour les algos priorité)
    int remaining;     // Temps restant (pour SRTF, RR, SJF, préemptif)
} Process;

// Fonction pour lire les processus depuis un fichier
int lire_fichier_processus(char *filename, Process p[], int *n);

#endif
