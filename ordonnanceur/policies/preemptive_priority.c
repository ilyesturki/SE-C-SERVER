/*#include <stdio.h>
#include "../include/process.h"

void priority_preemptive(Process p[], int n) {
    // Initialiser le champ remaining
    for(int i = 0; i < n; i++) {
        p[i].remaining = p[i].burst;
    }

    int completed = 0;
    int time = 0;
    int current = -1;

    printf("\nOrdonnancement Priorité Préemptive :\n");

    while(completed < n) {
        int best = -1;

        // Trouver le processus le plus prioritaire disponible
        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].remaining > 0) {
                if(best == -1 || p[i].priority < p[best].priority) {
                    best = i;
                }
            }
        }

        if(best != -1) {
            // Préemption : changement de processus si priorité plus haute
            if(current != best) {
                printf("t=%d → %s\n", time, p[best].name);
                current = best;
            }

            // Exécuter une unité de temps
            p[best].remaining--;

            // Si fini
            if(p[best].remaining == 0) {
                completed++;
            }
        }

        time++;
    }

    printf("\nFin de l'ordonnancement Priorité Préemptive.\n");
}
*/

/*

#include <stdio.h>
#include "../include/process.h"
#include "../include/colors.h"

void priority_preemptive(Process p[], int n) {
    // Initialiser le champ remaining
    for(int i = 0; i < n; i++) {
        p[i].remaining = p[i].burst;
    }

    int completed = 0;
    int time = 0;
    int current = -1;

    // Pour le Gantt chart
    int gantt_time = 0;
    int total_time = 0;
    for(int i = 0; i < n; i++) total_time += p[i].burst;

    char gantt[n][total_time];
    for(int i = 0; i < n; i++)
        for(int t = 0; t < total_time; t++)
            gantt[i][t] = '.';

    printf("\n================ Priority Preemptive Scheduler =================\n");

    while(completed < n) {
        int best = -1;

        // Trouver le processus le plus prioritaire disponible
        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].remaining > 0) {
                if(best == -1 || p[i].priority < p[best].priority) {
                    best = i;
                }
            }
        }

        if(best != -1) {
            // Préemption : changement de processus si priorité plus haute
            if(current != best) {
                if(current != -1)
                    printf("t=%d → Changement vers %s\n", time, p[best].name);
                else
                    printf("t=%d → Début %s\n", time, p[best].name);
                current = best;
            }

            // Exécuter une unité de temps
            gantt[best][gantt_time] = '#';
            p[best].remaining--;
            gantt_time++;

            // Si fini
            if(p[best].remaining == 0) {
                completed++;
                printf("t=%d → %s terminé\n", time+1, p[best].name);
            }
        } else {
            // Idle
            gantt_time++;
        }

        time++;
    }

    // Affichage du Gantt chart
    printf("\nGantt Chart:\nTime : ");
    for(int t = 0; t < gantt_time; t++) printf("%2d ", t);
    printf("\n");

    for(int i = 0; i < n; i++) {
        printf("%-6s: ", p[i].name);
        for(int t = 0; t < gantt_time; t++)
            printf("%s%c%s ", (gantt[i][t] == '#' ? colors[i % 6] : ""), gantt[i][t], (gantt[i][t] == '#' ? RESET : ""));
        printf("\n");
    }

    printf("\nFin de l'ordonnancement Priorité Préemptive.\n");
    printf("================================================\n");
}
*/
#include <stdio.h>
#include "../include/process.h"
#include "../include/colors.h"

void priority_preemptive(Process p[], int n) {
    // Initialiser le champ remaining
    for(int i = 0; i < n; i++) {
        p[i].remaining = p[i].burst;
    }

    int completed = 0;
    int time = 0;
    int current = -1;

    // Calculer le temps total pour le Gantt chart
    int gantt_time = 0;
    int total_time = 0;
    for(int i = 0; i < n; i++) total_time += p[i].burst;

    char gantt[n][total_time];
    for(int i = 0; i < n; i++)
        for(int t = 0; t < total_time; t++)
            gantt[i][t] = '.';  // point vide

    printf("\n================ Priority Preemptive Scheduler =================\n");

    while(completed < n) {
        int best = -1;

        // Trouver le processus le plus prioritaire disponible
        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].remaining > 0) {
                if(best == -1 || p[i].priority < p[best].priority) {
                    best = i;
                }
            }
        }

        if(best != -1) {
            // Préemption : changement de processus si priorité plus haute
            if(current != best) {
                if(current != -1)
                    printf("t=%d → Changement vers %s\n", time, p[best].name);
                else
                    printf("t=%d → Début %s\n", time, p[best].name);
                current = best;
            }

            // Exécuter une unité de temps
            gantt[best][gantt_time] = 'X';  // marqueur temporaire
            p[best].remaining--;
            gantt_time++;

            // Si fini
            if(p[best].remaining == 0) {
                completed++;
                printf("t=%d → %s terminé\n", time+1, p[best].name);
            }
        } else {
            // Temps idle
            gantt_time++;
        }

        time++;
    }

    // Affichage du Gantt chart avec █
    printf("\nGantt Chart:\nTime : ");
    for(int t = 0; t < gantt_time; t++) printf("%2d ", t);
    printf("\n");

    for(int i = 0; i < n; i++) {
        printf("%-6s: ", p[i].name);
        for(int t = 0; t < gantt_time; t++)
            printf("%s%s%s ", (gantt[i][t] == 'X' ? colors[i % 6] : ""), (gantt[i][t] == 'X' ? "█" : "."), (gantt[i][t] == 'X' ? RESET : ""));
        printf("\n");
    }

    printf("\nFin de l'ordonnancement Priorité Préemptive.\n");
    printf("================================================\n");
}
