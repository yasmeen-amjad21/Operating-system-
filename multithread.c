#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h> 
#include <pthread.h>
#include <time.h>

#define Files_Nums 20
#define LINE_SIZE 1024
#define NUM_THREADS 20

char *files[Files_Nums] = {
    "xaa.csv", "xab.csv", "xac.csv", "xad.csv", "xae.csv",
    "xaf.csv", "xag.csv", "xah.csv", "xai.csv", "xaj.csv",
    "xak.csv", "xal.csv", "xam.csv", "xan.csv", "xao.csv",
    "xap.csv", "xaq.csv", "xar.csv", "xas.csv", "xat.csv"};

int column;
char val[150];
typedef struct
{
    int start_file;
    int end_file;
    double orders;
    double revenue;
    double profit;
} ThreadData;

void *worker(void *arg)
{
    ThreadData *data = (ThreadData *)arg;

    double child_orders = 0.0;
    double child_revenue = 0.0;
    double child_profit = 0.0;

    for (int j = data->start_file; j < data->end_file; j++)
    {
        FILE *fp = fopen(files[j], "r");
        if (!fp)
        {
            printf("Could not open %s\n", files[j]);
            continue;
        }

        char line[LINE_SIZE];

        
        if (!fgets(line, sizeof(line), fp))
        {
            fclose(fp);
            continue;
        }

        while (fgets(line, sizeof(line), fp))
        {
            char *cols[20];
            int col_count = 0;

            char *saveptr;
            char *token = strtok_r(line, ",\n", &saveptr);

            while (token && col_count < 20)
            {
                cols[col_count++] = token;
                token = strtok_r(NULL, ",\n", &saveptr);
            }

            if (col_count <= column)
                continue;

            if (strcasecmp(cols[column], val) == 0)
            {
                child_orders++;
                if (col_count > 11)
                    child_revenue += atof(cols[11]);
                if (col_count > 13)
                    child_profit += atof(cols[13]);
            }
        }

        fclose(fp);
    }

    data->orders = child_orders;
    data->revenue = child_revenue;
    data->profit = child_profit;

    return NULL;
}

int main()
{
    if (NUM_THREADS > Files_Nums)
    {
        printf("NUM_THREADS cannot be greater than Files_Nums.\n");
        return 1;
    }

    char choice;

    printf("a. Region.\n");
    printf("b. Country.\n");
    printf("c. Item type.\n");
    printf("d. Sales channel.\n");
    printf("\nEnter choice: ");
    scanf(" %c", &choice);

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

    pthread_t threads[NUM_THREADS];
    ThreadData tdata[NUM_THREADS];

    clock_t start = clock();

 
    for (int i = 0; i < NUM_THREADS; i++)
    {
        tdata[i].start_file = i * (Files_Nums / NUM_THREADS);
        tdata[i].end_file = (i + 1) * (Files_Nums / NUM_THREADS);
        if (i == NUM_THREADS - 1)
            tdata[i].end_file = Files_Nums;

        tdata[i].orders = tdata[i].revenue = tdata[i].profit = 0.0;

        pthread_create(&threads[i], NULL, worker, &tdata[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
        tot_orders += tdata[i].orders;
        tot_revenue += tdata[i].revenue;
        tot_profit += tdata[i].profit;
    }

    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\n===== Final Results for multithreading =====\n");
    printf("Total matching orders : %.0f\n", tot_orders);
    printf("Total revenue         : %.2f\n", tot_revenue);
    printf("Total profit          : %.2f\n", tot_profit);
    printf("Threads time          : %.6f seconds\n", time_taken);

    return 0;
}
