#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <strings.h>

#define Files_Nums 20
#define LINE_SIZE 1024

const char *files[Files_Nums] = {
    "xaa.csv", "xab.csv", "xac.csv", "xad.csv", "xae.csv",
    "xaf.csv", "xag.csv", "xah.csv", "xai.csv", "xaj.csv",
    "xak.csv", "xal.csv", "xam.csv", "xan.csv", "xao.csv",
    "xap.csv", "xaq.csv", "xar.csv", "xas.csv", "xat.csv"};

char *load_file_to_memory(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
        return NULL;

    if (fseek(fp, 0, SEEK_END) != 0)
    {
        fclose(fp);
        return NULL;
    }

    long size = ftell(fp);
    if (size < 0)
    {
        fclose(fp);
        return NULL;
    }

    rewind(fp);

    char *buffer = (char *)malloc(size + 1);
    if (!buffer)
    {
        fclose(fp);
        return NULL;
    }

    size_t read_bytes = fread(buffer, 1, size, fp);
    buffer[read_bytes] = '\0';

    fclose(fp);
    return buffer;
}

int main()
{
    char choice;
    char val[150];
    int column;

    char *file_data[Files_Nums];

    clock_t serial_start = clock();

    printf("a. Region.\n");
    printf("b. Country.\n");
    printf("c. Item type.\n");
    printf("d. Sales channel.\n");
    printf("\nEnter choice: ");
    scanf(" %c", &choice);

    switch (choice)
    {
    case 'a':
        column = 0;
        break;
    case 'b':
        column = 1;
        break;
    case 'c':
        column = 2;
        break;
    case 'd':
        column = 3;
        break;
    default:
        return 1;
    }

    scanf(" %149s", val);

    for (int i = 0; i < Files_Nums; i++)
    {
        file_data[i] = load_file_to_memory(files[i]);
        if (!file_data[i])
            printf("Could not open %s\n", files[i]);
    }

    clock_t serial_end = clock();
    double serial_time = (double)(serial_end - serial_start) / CLOCKS_PER_SEC;

    double tot_orders = 0.0;
    double tot_revenue = 0.0;
    double tot_profit = 0.0;

    clock_t parallel_start = clock();

    for (int f = 0; f < Files_Nums; f++)
    {
        if (!file_data[f])
            continue;

        char *buffer = file_data[f];
        char *saveptr_line;
        char *line = strtok_r(buffer, "\n", &saveptr_line);

        if (line != NULL)
            line = strtok_r(NULL, "\n", &saveptr_line);

        while (line)
        {
            char *cols[20];
            int col = 0;

            char *saveptr_col;
            char *token = strtok_r(line, ",\n", &saveptr_col);
            while (token && col < 20)
            {
                cols[col++] = token;
                token = strtok_r(NULL, ",\n", &saveptr_col);
            }

            if (col > column && strcasecmp(cols[column], val) == 0)
            {
                tot_orders++;
                if (col > 11)
                    tot_revenue += atof(cols[11]);
                if (col > 13)
                    tot_profit += atof(cols[13]);
            }

            line = strtok_r(NULL, "\n", &saveptr_line);
        }
    }

    clock_t parallel_end = clock();
    double parallel_time = (double)(parallel_end - parallel_start) / CLOCKS_PER_SEC;

    double total_time = serial_time + parallel_time;
    double s = serial_time / total_time;

    printf("\n===== Final Results (naive, in-memory) =====\n");
    printf("Total matching orders : %.0f\n", tot_orders);
    printf("Total revenue         : %.2f\n", tot_revenue);
    printf("Total profit          : %.2f\n", tot_profit);

    printf("\nSerial time           : %.6f s\n", serial_time);
    printf("Parallel time         : %.6f s\n", parallel_time);
    printf("Total time            : %.6f s\n", total_time);
    printf("Serial fraction (s)   : %.6f\n", s);

    for (int i = 0; i < Files_Nums; i++)
        free(file_data[i]);

    return 0;
}
