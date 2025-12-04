/*
#include <stdio.h>
#include "../include/process.h"

void srtf(Process p[], int n) {
    int completed = 0;
    int time = 0;
    int current = -1;

    printf("\nOrdonnancement SRTF :\n");

    while (completed < n) {
        int best = -1;

        // Trouver le processus disponible avec le plus petit temps restant
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && p[i].remaining > 0) {
                if (best == -1 || p[i].remaining < p[best].remaining) {
                    best = i;
                }
            }
        }

        if (best != -1) {
            // Préemption si changement de processus
            if (current != best) {
                printf("t=%d → Processus %d\n", time, p[best].id);
                current = best;
            }

            p[best].remaining--;

            if (p[best].remaining == 0) {
                completed++;
            }
        }

        time++;
    }

    printf("\nFin de l'ordonnancement SRTF.\n");
}
*/

#include <stdio.h>
#include "../include/process.h"
#include "../include/colors.h"  // tableau colors[] et RESET

void srtf(Process p[], int n) {
    int remaining[n];
    int waiting[n], turnaround[n];
    int completed = 0;
    int time = 0;

    // Initialisation des tableaux
    for(int i = 0; i < n; i++) {
        remaining[i] = p[i].burst;
        waiting[i] = 0;
        turnaround[i] = 0;
    }

    printf("\n================ SRTF Scheduler (Preemptive) =================\n");

    // Tableau des processus
    printf("%-5s %-10s %-8s %-6s\n", "ID", "Process", "Arrival", "Burst");
    printf("-----------------------------------------------\n");
    for(int i = 0; i < n; i++)
        printf("%-5d %-10s %-8d %-6d\n", i+1, p[i].name, p[i].arrival, p[i].burst);

    // Calcul du temps total pour le Gantt chart
    int total_time = 0;
    for(int i = 0; i < n; i++)
        if(total_time < p[i].arrival) total_time = p[i].arrival;
    for(int i = 0; i < n; i++)
        total_time += p[i].burst;

    printf("\nGantt Chart:\n");
    printf("Time : ");
    for(int t = 0; t < total_time; t++) printf("%2d ", t);
    printf("\n");

    // Gantt chart process lines
    int gantt[n][total_time]; // 1 si le processus tourne à t, 0 sinon
    for(int i = 0; i < n; i++)
        for(int t = 0; t < total_time; t++)
            gantt[i][t] = 0;

    // Simulation SRTF
    while(completed < n) {
        int idx = -1;
        int min_remaining = 1e9;

        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= time && remaining[i] > 0) {
                if(remaining[i] < min_remaining) {
                    min_remaining = remaining[i];
                    idx = i;
                }
            }
        }

        if(idx != -1) {
            // Marquer l'exécution dans le Gantt chart
            gantt[idx][time] = 1;

            remaining[idx]--;
            if(remaining[idx] == 0) {
                completed++;
                turnaround[idx] = time + 1 - p[idx].arrival;
                waiting[idx] = turnaround[idx] - p[idx].burst;
            }
        }

        time++;
    }

    // Affichage des lignes Gantt par processus avec couleurs
    for(int i = 0; i < n; i++) {
        printf("%-6s: ", p[i].name);
        for(int t = 0; t < total_time; t++) {
            if(gantt[i][t])
                printf("%s█%s ", colors[i % 6], RESET);
            else
                printf(" . ");
        }
        printf("\n");
    }

    // Résumé
    printf("\nSummary:\n");
    printf("%-10s %-10s %-10s\n", "Process", "Waiting", "Turnaround");
    for(int i = 0; i < n; i++)
        printf("%-10s %-10d %-10d\n", p[i].name, waiting[i], turnaround[i]);

    printf("================================================\n");
    printf("End of SRTF scheduling.\n\n");
}
