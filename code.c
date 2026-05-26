#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <pthread.h>

pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;  // mutex to protect the buffer
pthread_cond_t cv_producer = PTHREAD_COND_INITIALIZER;  // condition variable for producer
pthread_cond_t cv_consumer = PTHREAD_COND_INITIALIZER;  // condition variable for consumer

#define MAX_SIZE 100

#define BUFFER_SIZE 10000

int buffer[BUFFER_SIZE];  // shared buffer between consumer and producer
int add_pos = 0;  // Pos in buffer to add a value
int remove_pos = 0; // POs in buffer to remove a value
char number_string[15];
char output_files[6][15] = {"even.out", "odd.out", "positive.out", "negative.out", "square.out", "cube.out"};
int value_array[6] = {0, 0, 0, 0, 0, 0};
bool flag;
FILE *f_read;
FILE *f_write_e, *f_write_o, *f_write_p, *f_write_n, *f_write_s, *f_write_c;
FILE *all_files[6];
int pos, neg, even, odd, sqr, cube;
double x, y, z;

void compute_type(int value, char output_val[15]) {
    if (value < 0) {
        fprintf(all_files[3], "%s\n", output_val);
    } else if (value > 0) {
        fprintf(all_files[2], "%s\n", output_val);
    }

    if (value % 2 == 0) {
        fprintf(all_files[0], "%s\n", output_val);
    } else {
        fprintf(all_files[1], "%s\n", output_val);
    }

    x = sqrt(value);
    y = ceil(x);
    z = floor(x);
    if ((y * y) == (z * z)) {
        fprintf(all_files[4], "%s\n", output_val);
    }

    int cube_root = (int)round(pow(abs(value), 1.0 / 3.0));
    if ((cube_root * cube_root * cube_root) == abs(value)) {
        fprintf(all_files[5], "%s\n", output_val);
    }
}

void *read_data(void *arg) {

    // Reading the content using fgets 
    char content[MAX_SIZE];    
    flag = false;
    // Since fgets only reads the first line, looping until it no longer sees any data to print all of the lines
    while(fgets(content, MAX_SIZE, f_read)) {
        int i = 0;
        number_string[0] = '\0';

        // Copying the values of content to number_string for easier char to int conversion
        while (content[i] != '\n') {
            number_string[i] = content[i];
            i++;
        }
        number_string[i] = '\0';
        
        pthread_mutex_lock(&mtx);

        while (add_pos == (remove_pos + 1000) % BUFFER_SIZE) { // same problem as consumer removepos = (addpos + 1) % Buffersize
            pthread_cond_wait(&cv_producer, &mtx);
        }
        buffer[add_pos] = atoi(number_string); // Threads meet here, everyhting before - local to thread
        add_pos = (add_pos + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mtx);

        pthread_cond_signal(&cv_consumer);  // notify the consumer that a new item is available

    }

    flag = true;
    add_pos += 1;
    pthread_cond_signal(&cv_consumer);

    // printf("PRODUCER FINISHED\n");

    return NULL;
}

void *write_data(void *arg) {

    while (flag == false || remove_pos != add_pos) { // add and remove != add
        
        // First see if buffer empty, then run this, Compute where the value goes
        pthread_mutex_lock(&mtx);

        while (remove_pos == add_pos) { // if add pos = 0, addpos -  1 = -1
            pthread_cond_wait(&cv_consumer, &mtx);
        }

        if (!flag) {
            // Convert and copy the integer value in buffer array to string
            char output[15];
            sprintf(output, "%d", buffer[remove_pos]);
            compute_type(buffer[remove_pos], output);

            remove_pos = (remove_pos + 1) % BUFFER_SIZE;
            // add_pos = add_pos % BUFFER_SIZE;
            pthread_mutex_unlock(&mtx);        
            
            pthread_cond_signal(&cv_producer); 

        } else
            remove_pos = (remove_pos + 1) % BUFFER_SIZE;
        
    }

    // printf("CONSUMER FINISHED\n");
    return NULL;

}

int main(int argc, char *argv[]) {

    clock_t start, end;
    double cpu_time_used;
     
    start = clock();

    // Check if exactly two arguments are present in the command line, if not, return appropriate error message
    if (argc != 2) {
        printf("The command line only takes 2 arguments, the complied file name and the input file.\n");
        exit(1);
    }


    // Opening the input file through a file ptr
    f_read = fopen(argv[1], "r");
    f_write_e = fopen("even.out", "w");
    f_write_o = fopen("odd.out", "w");
    f_write_p = fopen("positive.out", "w");
    f_write_n = fopen("negative.out", "w");
    f_write_s = fopen("square.out", "w");
    f_write_c = fopen("cube.out", "w");

    all_files[0] = f_write_e;
    all_files[1] = f_write_o;
    all_files[2] = f_write_p;
    all_files[3] = f_write_n;
    all_files[4] = f_write_s;
    all_files[5] = f_write_c;
    
    pthread_t prod, cons;

    pthread_create(&prod, NULL, read_data, NULL);
    pthread_create(&cons, NULL, write_data, NULL);
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);
    
    fclose(f_read);
    fclose(f_write_e);
    fclose(f_write_o);
    fclose(f_write_p);
    fclose(f_write_n);
    fclose(f_write_s);
    fclose(f_write_c);

    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("The program took %.4f seconds to run\n", cpu_time_used);
    // printf("Counter: %d\n", counter);
    // printf("P: %d N: %d E: %d O: %d S: %d C: %d\n", pos, neg, even, odd, sqr, cube);
    // printf("P: 4922 N: 5078 E: 5064 O: 4936 S: 1 C: 0\n");
    // printf("%d %d %d %d %d %d %d %d %d %d \n", buffer[0], buffer[1], buffer[2], buffer[3], buffer[4], buffer[5], buffer[6], buffer[7], buffer[8], buffer[9]);
    // O: 4936 
    return 0;
}