/*#include <stdio.h>
#include "../include/process.h"

#define MAX_LEVELS 3
#define AGING_TIME 5

void multilevel(Process p[], int n, int quantum) {
    int level[n];  // niveau actuel
    int wait[n];   // attente pour aging

    for(int i = 0; i < n; i++) {
        level[i] = p[i].priority;  // priorité statique initiale
        wait[i] = 0;
        p[i].remaining = p[i].burst;
    }

    int completed = 0;
    int time = 0;

    printf("\nOrdonnancement Multi-Level avec Aging :\n");

    while(completed < n) {
        int best = -1;

        // Chercher le processus avec priorité la plus haute
        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].remaining > 0) {
                if(best == -1 || level[i] < level[best]) {
                    best = i;
                }
            }
        }

        if(best != -1) {
            printf("t=%d → %s (niveau %d)\n", time, p[best].name, level[best]);
            
            // Exécuter une unité de temps
            p[best].remaining--;
            if(p[best].remaining == 0) completed++;

            wait[best] = 0; // reset attente pour processus exécuté
        }

        // Aging
        for(int i = 0; i < n; i++) {
            if(p[i].remaining > 0 && i != best) {
                wait[i]++;
                if(wait[i] >= AGING_TIME && level[i] > 0) {
                    level[i]--; // promotion
                    wait[i] = 0;
                }
            }
        }

        time++;
    }

    printf("\nFin de l'ordonnancement Multi-Level.\n");
}






#include <stdio.h>
#include "../include/process.h"

#define MAX_LEVELS 3
#define AGING_TIME 5

// Codes couleurs ANSI
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define GREY "\033[90m"

const char* levelColor(int level) {
    switch(level) {
        case 0: return RED;       // plus haute priorité
        case 1: return YELLOW;
        case 2: return GREEN;     // plus basse priorité
        default: return RESET;
    }
}

void multilevel(Process p[], int n, int quantum) {
    int level[n];
    int wait[n];
    int completed = 0;
    int time = 0;

    for(int i = 0; i < n; i++) {
        level[i] = p[i].priority;
        wait[i] = 0;
        p[i].remaining = p[i].burst;
    }

    printf("\n--- Ordonnancement Multi-Level avec Aging (Couleurs) ---\n\n");

    printf("Gantt Chart (Time -> Processes)\n");
    printf("------------------------------------------------\n");

    while(completed < n) {
        int best = -1;

        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].remaining > 0) {
                if(best == -1 || level[i] < level[best]) {
                    best = i;
                }
            }
        }

        if(best != -1) {
            printf("| t=%2d %s%-6s(L%d)%s", time, levelColor(level[best]), p[best].name, level[best], RESET);
            p[best].remaining--;
            if(p[best].remaining == 0) completed++;
            wait[best] = 0;
        } else {
            printf("| t=%2d %sIdle%s   ", time, GREY, RESET);
        }

        // Aging et promotions
        for(int i = 0; i < n; i++) {
            if(p[i].remaining > 0 && i != best) {
                wait[i]++;
                if(wait[i] >= AGING_TIME && level[i] > 0) {
                    level[i]--;
                    wait[i] = 0;
                    printf("  %s%s promoted to L%d%s", GREEN, p[i].name, level[i], RESET);
                }
            }
        }

        printf("\n");
        time++;
    }

    printf("------------------------------------------------\n");
    printf("--- Fin de l'ordonnancement Multi-Level ---\n");
}

*/




/*

#include <stdio.h>
#include "../include/process.h"

#define MAX_LEVELS 3
#define AGING_TIME 5

void multilevel(Process p[], int n, int quantum) {
    int level[n];  // niveau actuel
    int wait[n];   // attente pour aging

    for(int i = 0; i < n; i++) {
        level[i] = p[i].priority;  // priorité statique initiale
        wait[i] = 0;
        p[i].remaining = p[i].burst;
    }

    int completed = 0;
    int time = 0;

    printf("\nOrdonnancement Multi-Level avec Aging :\n");

    while(completed < n) {
        int best = -1;

        // Chercher le processus avec priorité la plus haute parmi les arrivés
        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].remaining > 0) {
                if(best == -1 || level[i] < level[best]) {
                    best = i;
                }
            }
        }

        if(best != -1) {
            printf("t=%d → %s (niveau %d)\n", time, p[best].name, level[best]);

            // Exécuter une unité de temps
            p[best].remaining--;
            if(p[best].remaining == 0) completed++;

            wait[best] = 0; // reset attente pour processus exécuté
        }

        // Aging : vérifier uniquement les processus déjà arrivés et non exécutés
        for(int i = 0; i < n; i++) {
            if(i != best && p[i].remaining > 0 && p[i].arrival <= time) {
                wait[i]++;
                if(wait[i] >= AGING_TIME && level[i] > 0) {
                    level[i]--;   // promotion
                    wait[i] = 0;  // reset après promotion
                    printf("      %s promu à niveau %d\n", p[i].name, level[i]);
                }
            }
        }

        time++;
    }

    printf("\nFin de l'ordonnancement Multi-Level.\n");
}
*/



#include <stdio.h>
#include "../include/process.h"

#define MAX_LEVELS 3
#define AGING_TIME 5

// Codes couleur ANSI
#define RESET "\033[0m"
#define RED "\033[31m"
#define YELLOW "\033[33m"
#define GREEN "\033[32m"

// Fonction pour choisir la couleur selon le niveau
const char* levelColor(int level) {
    switch(level) {
        case 0: return RED;      // priorité la plus haute
        case 1: return YELLOW;   // niveau intermédiaire
        case 2: return GREEN;    // priorité la plus basse
        default: return RESET;
    }
}

void multilevel(Process p[], int n, int quantum) {
    int level[n];  // niveau actuel
    int wait[n];   // attente pour aging

    for(int i = 0; i < n; i++) {
        level[i] = p[i].priority;  // priorité statique initiale
        wait[i] = 0;
        p[i].remaining = p[i].burst;
    }

    int completed = 0;
    int time = 0;

    printf("\nOrdonnancement Multi-Level avec Aging :\n");

    while(completed < n) {
        int best = -1;

        // Chercher le processus avec priorité la plus haute parmi les arrivés
        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].remaining > 0) {
                if(best == -1 || level[i] < level[best]) {
                    best = i;
                }
            }
        }

        if(best != -1) {
            printf("t=%d → %s%s%s (niveau %s%d%s)\n", 
                time, 
                levelColor(level[best]), p[best].name, RESET,
                levelColor(level[best]), level[best], RESET
            );

            // Exécuter une unité de temps
            p[best].remaining--;
            if(p[best].remaining == 0) completed++;

            wait[best] = 0; // reset attente pour processus exécuté
        }

        // Aging : vérifier uniquement les processus déjà arrivés et non exécutés
        for(int i = 0; i < n; i++) {
            if(i != best && p[i].remaining > 0 && p[i].arrival <= time) {
                wait[i]++;
                if(wait[i] >= AGING_TIME && level[i] > 0) {
                    level[i]--;   // promotion
                    wait[i] = 0;  // reset après promotion
                    printf("      %s%s%s promu à niveau %s%d%s\n", 
                        levelColor(level[i]), p[i].name, RESET,
                        levelColor(level[i]), level[i], RESET
                    );
                }
            }
        }

        time++;
    }

    printf("\nFin de l'ordonnancement Multi-Level.\n");
}
