#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 10000
#define RUNS 100
#define MAX_VAL 1000000

static inline int rand_int(void) {
    return rand() % (MAX_VAL + 1);
}

void insertion_sort_count(int *a, int n, long long *comp) {
    for (int i = 1; i < n; ++i) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && (++(*comp), a[j] > key)) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = key;
    }
}

void shell_sort_halving_count(int *a, int n, long long *comp) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; ++i) {
            int temp = a[i];
            int j = i;
            while (j >= gap && (++(*comp), a[j - gap] > temp)) {
                a[j] = a[j - gap];
                j -= gap;
            }
            a[j] = temp;
        }
    }
}

int build_tokuda_gaps(int n, int *gaps, int max_gaps) {
    int count = 0;
    long long pow9 = 9;
    long long pow4 = 4;
    long long pow4_prev = 1;
    while (1) {
        long long numer = pow9 - pow4;
        long long denom = 5LL * pow4_prev;
        long long h = (numer + denom - 1) / denom;
        if (h >= n) break;
        if (count < max_gaps) gaps[count++] = (int)h;
        pow9 *= 9;
        pow4 *= 4;
        pow4_prev *= 4;
        if (pow9 > 1000000000000000000LL || pow4 > 1000000000000000000LL) break;
    }
    return count;
}

void shell_sort_tokuda_count(int *a, int n, long long *comp) {
    int gaps[64];
    int gcount = build_tokuda_gaps(n, gaps, 64);
    for (int gi = gcount - 1; gi >= 0; --gi) {
        int gap = gaps[gi];
        for (int i = gap; i < n; ++i) {
            int temp = a[i];
            int j = i;
            while (j >= gap && (++(*comp), a[j - gap] > temp)) {
                a[j] = a[j - gap];
                j -= gap;
            }
            a[j] = temp;
        }
    }
}

int main(void) {
    srand((unsigned)time(NULL));

    int *base = (int*)malloc(sizeof(int) * N);
    int *arr_ins = (int*)malloc(sizeof(int) * N);
    int *arr_shell_half = (int*)malloc(sizeof(int) * N);
    int *arr_shell_tok = (int*)malloc(sizeof(int) * N);
    if (!base || !arr_ins || !arr_shell_half || !arr_shell_tok) {
        fprintf(stderr, "메모리 할당 실패\n");
        free(base); free(arr_ins); free(arr_shell_half); free(arr_shell_tok);
        return 1;
    }

    long long sum_comp_ins = 0;
    long long sum_comp_shell_half = 0;
    long long sum_comp_shell_tok = 0;

    for (int run = 0; run < RUNS; ++run) {
        for (int i = 0; i < N; ++i) base[i] = rand_int();

        memcpy(arr_ins,        base, sizeof(int) * N);
        memcpy(arr_shell_half, base, sizeof(int) * N);
        memcpy(arr_shell_tok,  base, sizeof(int) * N);

        long long c1 = 0, c2 = 0, c3 = 0;

        insertion_sort_count(arr_ins, N, &c1);
        shell_sort_halving_count(arr_shell_half, N, &c2);
        shell_sort_tokuda_count(arr_shell_tok, N, &c3);

        sum_comp_ins += c1;
        sum_comp_shell_half += c2;
        sum_comp_shell_tok += c3;
    }

    double avg_ins = (double)sum_comp_ins / RUNS;
    double avg_shell_half = (double)sum_comp_shell_half / RUNS;
    double avg_shell_tok = (double)sum_comp_shell_tok / RUNS;

    printf("실행 %d회, N=%d, 값 범위=[0,%d]\n", RUNS, N, MAX_VAL);
    printf("단순 삽입 정렬 평균 비교 횟수               : %.2f\n", avg_ins);
    printf("쉘 정렬(간격 N/2, N/4, ..., 1) 평균 비교 횟수 : %.2f\n", avg_shell_half);
    printf("쉘 정렬(Tokuda 간격) 평균 비교 횟수          : %.2f\n", avg_shell_tok);

    free(base);
    free(arr_ins);
    free(arr_shell_half);
    free(arr_shell_tok);
    return 0;
}