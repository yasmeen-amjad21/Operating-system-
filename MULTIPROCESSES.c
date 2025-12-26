#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/shm.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#define Files_Nums 20
#define LINE_SIZE 1024
#define NUM_PROC 20

char *files[Files_Nums] = {
    "xaa.csv", "xab.csv", "xac.csv", "xad.csv", "xae.csv",
    "xaf.csv", "xag.csv", "xah.csv", "xai.csv", "xaj.csv",
    "xak.csv", "xal.csv", "xam.csv", "xan.csv", "xao.csv",
    "xap.csv", "xaq.csv", "xar.csv", "xas.csv", "xat.csv"};

int main()
{
    char choice;
    char val[150];

    printf("a. Region.\n");
    printf("b. Country.\n");
    printf("c. Item type.\n");
    printf("d. Sales channel.\n");
    printf("\nEnter choice: ");
    scanf(" %c", &choice);

    int column;
    switch (choice)
    {
    case 'a':
        printf("\nEnter the region name: ");
        column = 0;
        break;
    case 'b':
        printf("\nEnter the country's name: ");
        column = 1;
        break;
    case 'c':
        printf("\nEnter the item type: ");
        column = 2;
        break;
    case 'd':
        printf("\nEnter the sales channel (Online/Offline): ");
        column = 3;
        break;
    default:
        printf("\nInvalid choice.\n");
        return 1;
    }

    scanf(" %149s", val);

    double tot_orders = 0.0;
    double tot_revenue = 0.0;
    double tot_profit = 0.0;

    clock_t start = clock();

    pid_t child_pid = 0;
    int pipes[NUM_PROC][2];

    for (int i = 0; i < NUM_PROC; i++)
    {
        if (pipe(pipes[i]) == -1)
        {
            printf("\npipes failed.");
            return 1;
        }

        child_pid = fork();
        if (child_pid == 0)
        {
            int start_file = i * (Files_Nums / NUM_PROC);
            int end_file = (i + 1) * (Files_Nums / NUM_PROC);

            double child_orders = 0.0;
            double child_revenue = 0.0;
            double child_profit = 0.0;

            if (i == NUM_PROC - 1)
                end_file = Files_Nums;

            for (int j = start_file; j < end_file; j++)
            {
                FILE *fp = fopen(files[j], "r");
                if (!fp)
                {
                    printf("Could not open %s\n", files[j]);
                    continue;
                }
                char line[LINE_SIZE];
                fgets(line, sizeof(line), fp);

                while (fgets(line, sizeof(line), fp))
                {
                    char *cols[20];
                    int col = 0;
                    char *token = strtok(line, ",\n");
                    while (token && col < 20)
                    {
                        cols[col++] = token;
                        token = strtok(NULL, ",\n");
                    }

                    if (col <= column)
                        continue;

                    if (strcasecmp(cols[column], val) == 0)
                    {
                        child_orders++;
                        if (col > 11)
                            child_revenue += atof(cols[11]);
                        if (col > 13)
                            child_profit += atof(cols[13]);
                    }
                }

                fclose(fp);
            }
            double result[3];
            result[0] = child_orders;
            result[1] = child_revenue;
            result[2] = child_profit;
            write(pipes[i][1], result, sizeof(result));
            close(pipes[i][1]);
            _exit(0);
        }
        else
        {
            close(pipes[i][1]);
        }
    }
    for (int i = 0; i < NUM_PROC; i++)
    {
        double result[3] = {0.0, 0.0, 0.0};

        read(pipes[i][0], result, sizeof(result));
        close(pipes[i][0]);
        wait(NULL);

        tot_orders += result[0];
        tot_revenue += result[1];
        tot_profit += result[2];
    }
    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\n===== Final Results for multiprocess =====\n");
    printf("Total matching orders : %.0f\n", tot_orders);
    printf("Total revenue         : %.2f\n", tot_revenue);
    printf("Total profit          : %.2f\n", tot_profit);
    printf("Naive time            : %.6f seconds\n", time_taken);

    return 0;
}