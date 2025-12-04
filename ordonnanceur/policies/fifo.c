/* #include <stdio.h>
#include "../include/process.h"

// FIFO avec paramètres
void fifo(Process p[], int n) {
    int time = 0;

    printf("\nOrdonnancement FIFO :\n");

    for(int i = 0; i < n; i++) {
        // Si le processus n'est pas encore arrivé, attendre
        if(time < p[i].arrival)
            time = p[i].arrival;

        printf("t=%d → %s\n", time, p[i].name);

        // Avancer le temps selon le burst du processus
        time += p[i].burst;
    }

    printf("\nFin de l'ordonnancement FIFO.\n");
}




#include <stdio.h>
#include "../include/process.h"

// ANSI color codes (optional)
#define GREEN "\x1B[32m"
#define RESET "\x1B[0m"

void fifo(Process p[], int n) {
    int time = 0;

    printf("\n================ FIFO Scheduler ================\n");
    printf("%-5s %-10s %-8s %-6s %-8s\n", "Time", "Process", "Arrival", "Burst", "Remaining");
    printf("------------------------------------------------\n");

    for(int i = 0; i < n; i++) {
        if(time < p[i].arrival)
            time = p[i].arrival;

        // Print process info in table
        printf("%-5d %-10s %-8d %-6d %-8d\n", time, p[i].name, p[i].arrival, p[i].burst, p[i].remaining);

        // Timeline visualization
        printf("t=%d |", time);
        for(int j = 0; j < p[i].burst; j++) {
            printf(GREEN "=" RESET);
        }
        printf(" %s\n", p[i].name);

        time += p[i].burst;
    }

    printf("================================================\n");
    printf("End of FIFO scheduling.\n\n");
}




#include <stdio.h>
#include "../include/process.h"

#define RESET "\x1B[0m"
#define RED   "\x1B[31m"
#define GREEN "\x1B[32m"
#define YELLOW "\x1B[33m"
#define BLUE  "\x1B[34m"

void fifo(Process p[], int n) {
    int time = 0;

    printf("\n================ FIFO Scheduler =================\n");
    printf("%-5s %-10s %-8s %-6s\n", "Time", "Process", "Arrival", "Burst");
    printf("------------------------------------------------\n");

    for(int i = 0; i < n; i++) {
        if(time < p[i].arrival)
            time = p[i].arrival;

        printf("%-5d %-10s %-8d %-6d\n", time, p[i].name, p[i].arrival, p[i].burst);

        // Timeline for current process
        printf("t=%d |", time);
        for(int j = 0; j < p[i].burst; j++) {
            printf(GREEN "█" RESET);
        }
        printf(" %s\n\n", p[i].name);

        time += p[i].burst;
    }

    // Full Gantt chart at the end
    printf("\nGantt Chart: ");
    for(int i = 0; i < n; i++) {
        printf(" %s ", p[i].name);
        for(int j = 0; j < p[i].burst; j++)
            printf("█");
    }

    printf("\n================================================\n");
    printf("End of FIFO scheduling.\n\n");
}


*/

#include <stdio.h>
#include <string.h>
#include "../include/process.h"
#include "../include/colors.h"



// FIFO Scheduler
void fifo(Process p[], int n) {
    //int time = 0;
    int waiting[n], turnaround[n];

    // Trier les processus par arrival time
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if(p[i].arrival > p[j].arrival) {
                Process tmp = p[i];
                p[i] = p[j];
                p[j] = tmp;
            }
        }
    }

    int total_time = 0;
    for(int i = 0; i < n; i++) {
        if(total_time < p[i].arrival)
            total_time = p[i].arrival;
        total_time += p[i].burst;
    }

    for(int i = 0; i < n; i++) {
        waiting[i] = 0;
        turnaround[i] = 0;
    }

    printf("\n================ FIFO Scheduler =================\n");

    // Tableau des processus
    printf("%-5s %-10s %-8s %-6s\n", "ID", "Process", "Arrival", "Burst");
    printf("-----------------------------------------------\n");
    for(int i = 0; i < n; i++) {
        printf("%-5d %-10s %-8d %-6d\n", i+1, p[i].name, p[i].arrival, p[i].burst);
    }

    // Gantt chart
    printf("\nGantt Chart:\n");

    // Affichage de l'axe du temps
    printf("Time : ");
    for(int t = 0; t < total_time; t++)
        printf("%2d ", t);
    printf("\n");

    // Pour chaque processus, remplir les blocs selon le temps global
    int gantt_time = 0;
    for(int i = 0; i < n; i++) {
        printf("%-6s: ", p[i].name);

        // Points pour le temps avant l'arrivée du processus ou avant son exécution
        for(int t = 0; t < total_time; t++) {
            if(t >= gantt_time && t < gantt_time + p[i].burst) {
                printf("%s█%s ", colors[i % 6], RESET); // exécution
            } else {
                printf(" . ");
            }
        }
        printf("\n");

        // Mise à jour du temps global
        if(gantt_time < p[i].arrival)
            gantt_time = p[i].arrival;
        gantt_time += p[i].burst;

        // Calcul waiting et turnaround
        waiting[i] = gantt_time - p[i].arrival - p[i].burst;
        turnaround[i] = gantt_time - p[i].arrival;
    }

    // Résumé
    printf("\nSummary:\n");
    printf("%-10s %-10s %-10s\n", "Process", "Waiting", "Turnaround");
    for(int i = 0; i < n; i++) {
        printf("%-10s %-10d %-10d\n", p[i].name, waiting[i], turnaround[i]);
    }

    printf("================================================\n");
    printf("End of FIFO scheduling.\n\n");
}

/*

#include <stdio.h>
#include <string.h>
#include "../include/process.h"

// ANSI colors
#define RESET "\x1B[0m"
#define RED   "\x1B[31m"
#define GREEN "\x1B[32m"
#define YELLOW "\x1B[33m"
#define BLUE  "\x1B[34m"
#define MAGENTA "\x1B[35m"
#define CYAN "\x1B[36m"

const char* colors[] = {RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN};

void fifo(Process p[], int n) {
    int time = 0;
    int waiting[n], turnaround[n];

    // Initialize waiting time and turnaround
    for(int i = 0; i < n; i++) {
        waiting[i] = 0;
        turnaround[i] = 0;
    }

    printf("\n================ FIFO Scheduler =================\n");

    // Table header
    printf("%-5s %-10s %-8s %-6s\n", "ID", "Process", "Arrival", "Burst");
    printf("-----------------------------------------------\n");
    for(int i = 0; i < n; i++) {
        printf("%-5d %-10s %-8d %-6d\n", i+1, p[i].name, p[i].arrival, p[i].burst);
    }

    printf("\nGantt Chart:\nTime:  ");

    // Calculate total time
    int total_time = 0;
    for(int i = 0; i < n; i++) {
        if(time < p[i].arrival)
            time = p[i].arrival;
        total_time = time + p[i].burst;
        time += p[i].burst;
    }

    // Print time axis
    for(int t = 0; t <= total_time; t++)
        printf("%2d ", t);
    printf("\n");

    // Reset time
    time = 0;

    // Print Gantt chart line
    printf("Proc:  ");
    for(int i = 0; i < n; i++) {
        // Wait if process hasn't arrived yet
        while(time < p[i].arrival) {
            printf(" . ");
            time++;
        }

        // Execution bar
        for(int b = 0; b < p[i].burst; b++) {
            printf("%s█%s ", colors[i % 6], RESET);
            time++;
        }

        // Calculate waiting & turnaround
        waiting[i] = time - p[i].arrival - p[i].burst;
        turnaround[i] = time - p[i].arrival;
    }

    // Summary
    printf("\n\nSummary:\n");
    printf("%-10s %-10s %-10s\n", "Process", "Waiting", "Turnaround");
    for(int i = 0; i < n; i++) {
        printf("%-10s %-10d %-10d\n", p[i].name, waiting[i], turnaround[i]);
    }

    printf("================================================\n");
    printf("End of FIFO scheduling.\n\n");
}
*/