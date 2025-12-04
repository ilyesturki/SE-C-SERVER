/* #include <stdio.h>
#include "../include/process.h"

void priority_nonpreemptive(Process p[], int n) {
    // Initialiser le champ remaining
    for(int i = 0; i < n; i++) {
        p[i].remaining = p[i].burst;
    }

    int completed = 0;
    int time = 0;

    printf("\nOrdonnancement Priorité Non Préemptive :\n");

    while(completed < n) {
        int best = -1;

        // Chercher le processus disponible avec la plus haute priorité
        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].remaining > 0) {
                if(best == -1 || p[i].priority < p[best].priority) {
                    best = i;
                }
            }
        }

        if(best != -1) {
            // Affichage du processus choisi
            printf("t=%d → %s\n", time, p[best].name);

            // Exécuter le processus jusqu’à la fin (non préemptif)
            time += p[best].remaining;
            p[best].remaining = 0;
            completed++;
        } else {
            // Aucun processus disponible → avancer le temps
            time++;
        }
    }

    printf("\nFin de l'ordonnancement Priorité Non Préemptive.\n");
}
*/
#include <stdio.h>
#include "../include/process.h"
#include "../include/colors.h"

void priority_nonpreemptive(Process p[], int n) {
    int waiting[n], turnaround[n], completed = 0;
    int is_completed[n];

    for(int i = 0; i < n; i++) is_completed[i] = 0;

    // Trier les processus par arrival time pour commencer
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if(p[i].arrival > p[j].arrival) {
                Process tmp = p[i];
                p[i] = p[j];
                p[j] = tmp;
            }
        }
    }

    printf("\n================ Priority Non-Preemptive Scheduler =================\n");

    // Tableau des processus
    printf("%-5s %-10s %-8s %-6s %-8s\n", "ID", "Process", "Arrival", "Burst", "Priority");
    printf("-------------------------------------------------------------\n");
    for(int i = 0; i < n; i++)
        printf("%-5d %-10s %-8d %-6d %-8d\n", i+1, p[i].name, p[i].arrival, p[i].burst, p[i].priority);

    // Calcul du temps total pour le Gantt chart
    int total_time = 0;
    for(int i = 0; i < n; i++)
        if(total_time < p[i].arrival) total_time = p[i].arrival;
    for(int i = 0; i < n; i++) total_time += p[i].burst;

    // Gantt Chart
    printf("\nGantt Chart:\n");
    printf("Time : ");
    for(int t = 0; t < total_time; t++) printf("%2d ", t);
    printf("\n");

    int gantt_time = 0;
    while(completed < n) {
        int idx = -1;
        int highest_priority = 1e9;

        // Chercher le processus disponible avec la plus haute priorité (plus petit nombre = priorité élevée)
        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= gantt_time && !is_completed[i]) {
                if(p[i].priority < highest_priority) {
                    highest_priority = p[i].priority;
                    idx = i;
                }
            }
        }

        if(idx != -1) {
            // Affichage ligne Gantt pour ce processus
            printf("%-6s: ", p[idx].name);
            for(int t = 0; t < total_time; t++) {
                if(t >= gantt_time && t < gantt_time + p[idx].burst)
                    printf("%s█%s ", colors[idx % 6], RESET);
                else
                    printf(" . ");
            }
            printf("\n");

            // Calcul waiting et turnaround
            waiting[idx] = gantt_time - p[idx].arrival;
            if(waiting[idx] < 0) waiting[idx] = 0;
            turnaround[idx] = waiting[idx] + p[idx].burst;

            // Mise à jour du temps
            gantt_time += p[idx].burst;
            is_completed[idx] = 1;
            completed++;
        } else {
            gantt_time++; // Avancer le temps si aucun processus n'est prêt
        }
    }

    // Résumé
    printf("\nSummary:\n");
    printf("%-10s %-10s %-10s\n", "Process", "Waiting", "Turnaround");
    for(int i = 0; i < n; i++)
        printf("%-10s %-10d %-10d\n", p[i].name, waiting[i], turnaround[i]);

    printf("================================================\n");
    printf("End of Priority Non-Preemptive scheduling.\n\n");
}
