/* #include <stdio.h>
#include "../include/process.h"

void round_robin(Process p[], int n, int quantum) {

    // Initialiser remaining
    for(int i = 0; i < n; i++) {
        p[i].remaining = p[i].burst;
    }

    int time = 0;
    int completed = 0;

    printf("\nOrdonnancement Round Robin (quantum = %d) :\n", quantum);

    while(completed < n) {
        int done = 1;

        for(int i = 0; i < n; i++) {

            if(p[i].remaining > 0 && p[i].arrival <= time) {
                done = 0;

                printf("t=%d → %s\n", time, p[i].name);

                if(p[i].remaining > quantum) {
                    time += quantum;
                    p[i].remaining -= quantum;
                } else {
                    time += p[i].remaining;
                    p[i].remaining = 0;
                    completed++;
                }
            }
        }

        // Si aucun processus disponible → avancer le temps
        if(done) {
            time++;
        }
    }

    printf("\nFin de l'ordonnancement Round Robin.\n");
}
*/
#include <stdio.h>
#include "../include/process.h"
#include "../include/colors.h"

void round_robin(Process p[], int n, int quantum) {
    int remaining[n], waiting[n], turnaround[n];
    int completed = 0;
    //int time = 0;

    // Initialisation
    for(int i = 0; i < n; i++) {
        remaining[i] = p[i].burst;
        waiting[i] = 0;
        turnaround[i] = 0;
    }

    // Trier par arrival time pour commencer
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if(p[i].arrival > p[j].arrival) {
                Process tmp = p[i];
                p[i] = p[j];
                p[j] = tmp;
            }
        }
    }

    // Calcul du temps total pour le Gantt chart
    int total_time = 0;
    for(int i = 0; i < n; i++) {
        if(total_time < p[i].arrival) total_time = p[i].arrival;
        total_time += p[i].burst;
    }

    printf("\n================ Round Robin Scheduler (Quantum = %d) =================\n", quantum);

    // Tableau des processus
    printf("%-5s %-10s %-8s %-6s\n", "ID", "Process", "Arrival", "Burst");
    printf("-----------------------------------------------\n");
    for(int i = 0; i < n; i++)
        printf("%-5d %-10s %-8d %-6d\n", i+1, p[i].name, p[i].arrival, p[i].burst);

    // Gantt Chart
    printf("\nGantt Chart:\n");
    printf("Time : ");
    for(int t = 0; t < total_time; t++) printf("%2d ", t);
    printf("\n");

    int gantt_time = 0;
    int done_any;
    while(completed < n) {
        done_any = 0;
        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= gantt_time && remaining[i] > 0) {
                done_any = 1;

                printf("%-6s: ", p[i].name);
                for(int t = 0; t < total_time; t++) {
                    if(t >= gantt_time && t < gantt_time + (remaining[i] > quantum ? quantum : remaining[i]))
                        printf("%s█%s ", colors[i % 6], RESET);
                    else
                        printf(" . ");
                }
                printf("\n");

                if(remaining[i] > quantum) {
                    remaining[i] -= quantum;
                    gantt_time += quantum;
                } else {
                    gantt_time += remaining[i];
                    remaining[i] = 0;
                    turnaround[i] = gantt_time - p[i].arrival;
                    waiting[i] = turnaround[i] - p[i].burst;
                    completed++;
                }
            }
        }

        if(!done_any) gantt_time++; // avancer le temps si aucun processus prêt
    }

    // Résumé
    printf("\nSummary:\n");
    printf("%-10s %-10s %-10s\n", "Process", "Waiting", "Turnaround");
    for(int i = 0; i < n; i++)
        printf("%-10s %-10d %-10d\n", p[i].name, waiting[i], turnaround[i]);

    printf("================================================\n");
    printf("End of Round Robin scheduling.\n\n");
}
