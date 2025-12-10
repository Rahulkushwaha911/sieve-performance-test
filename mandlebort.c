
#include <stdio.h> 
#include <stdlib.h> 
#include <math.h>
#include <time.h>

#define FILE_NAME "performance.csv"
#define NO_OF_TESTS 14 // Total of 22 test cases, can choose as many test cases as we like

typedef double microseconds;
typedef double miliseconds;

miliseconds benchmark(unsigned (*function)(unsigned), unsigned input, unsigned output);
void test(unsigned (*func_ptr)(unsigned), unsigned inputs[], unsigned outputs[]);

// The functions to be tested
unsigned sieve_using_char(unsigned num);
unsigned brute_force(unsigned num);

int main() 
{ 


    // unsigned inputs[]  = {10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000};
    // unsigned outputs[] = { 4,  25,  168,  1229,   9592,   78498,   664579,   5761455};
    unsigned inputs[]  = {8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, 131072, 262144, 524288, 1048576, 2097152, 4194304, 8388608, 16777216};
    unsigned outputs[] = {4,  6, 11, 18,  31,  54,  97,  172,  309,  564, 1028,  1900,  3512,  6542,  12251,  23000,  43390,   82025,  155611,  295947,  564163,  1077871};


    test(&sieve_using_char, inputs, outputs);

    return 0;
} 


void test(unsigned (*sieve_using_char)(unsigned), unsigned inputs[], unsigned outputs[]) {

    // Test wherether the function returns correct values
    for (int i = 0; i < NO_OF_TESTS; i++) {
        // sieve_using_char(100)
        // int  a = 100;
        // int *ptr = &a;
        // (*ptr)++;
        if ((*sieve_using_char)(inputs[i]) != outputs[i]) {
            printf("Wrong answer for %u", inputs[i]);
            exit(1);
        }
    }

    // Write the benchmarks to the csv file
    FILE *file_ptr; 
	file_ptr = fopen(FILE_NAME, "w");

    fprintf(file_ptr, ", Expected, Time\n");

    for (int i = 0; i < NO_OF_TESTS; i++) {
        microseconds time = 1000.0 * benchmark(sieve_using_char, inputs[i], outputs[i]);
        microseconds expected = inputs[i] * log2(log2(inputs[i])) / 800.0;
        fprintf(file_ptr, "%.1e, %lf, %lf\n", (double)inputs[i], expected, time);
        // printf("%.1e, %lf, %lf\n", (double)inputs[i], expected, time);
    }

    fclose(file_ptr);
}

miliseconds benchmark(unsigned (*function)(unsigned), unsigned input, unsigned output) {
    // Reiterate to get more accurate results but don't take more than one second

    clock_t start = clock();
    unsigned no_of_runs = 0;

    while (clock() - start < 1000L) {
        (*function)(input);
        no_of_runs++;
    }
    clock_t end = clock();
    return (miliseconds) (end - start) / no_of_runs;
}


unsigned sieve_using_char(unsigned num) {
    int small_answer[] = {0, 0, 1, 2, 2};
    if (num < 5) return small_answer[num];
    unsigned list_length = (num - 1) / 2, number_of_primes = 1;
    char* list = malloc(list_length * sizeof(char));

    // Initially all numbers are considered to be prime
    // We are only considering odd numbers
    for (unsigned i = 0; i < list_length; i++) {
        list[i] = 1;   // 1 is prime 0 is not prime
    }

    // Sieve of Eratosthenes
    for (unsigned i = 0; i < sqrt(num - 1) / 2 + 1; i++) {
        if (list[i]) {
            for (unsigned j = 2*i*i + 6*i + 3; j < list_length; j += 2*i + 3) {
                list[j] = 0;
            }
        }
    }

    // Counting the number of primes
    for (unsigned i = 0; i < list_length; i++) {
        number_of_primes += list[i];
    }

  

    return number_of_primes;
}




int is_prime(unsigned num) {
    int primality[] = {0, 0, 1, 1, 0};

    if (num < 5) return primality[num];
    if (num % 2 == 0) return 0;

    int limit = sqrt(num);
    for (int i = 3; i <= limit; i += 2) {
        if (num % i == 0) return 0;
    }
    return 1;
}

unsigned brute_force(unsigned num) {
    unsigned c = 0;
    for (unsigned i = 0; i <= num; i++) {
        c += is_prime(i);
    }
    return c;
}
