#include <stdio.h>

#define MAXD 11      /* up to 10 digits (10^9) */
#define MAXS 82      /* digit sum 0..81 */

long long dp[MAXD][MAXS];

/* Tabulation (bottom-up):
   dp[i][s] = number of ways to fill i free digits (0-9 each) with sum s */
void buildTable(void) {
    for (int i = 0; i < MAXD; i++)
        for (int s = 0; s < MAXS; s++)
            dp[i][s] = 0;

    dp[0][0] = 1;                          /* zero digits -> sum 0 in one way */
    for (int i = 1; i < MAXD; i++) {
        for (int s = 0; s < MAXS; s++) {
            for (int d = 0; d <= 9 && d <= s; d++)
                dp[i][s] += dp[i - 1][s - d];
        }
    }
}

/* Count integers in [0, X] whose digit sum equals S */
long long countUpTo(long long X, int S) {
    if (X < 0) return 0;

    int digits[12], n = 0;
    if (X == 0) digits[n++] = 0;
    while (X > 0) {                        /* digits[] is least significant first */
        digits[n++] = (int)(X % 10);
        X /= 10;
    }

    long long result = 0;
    int prefix = 0;                        /* sum of the digits already fixed */
    for (int i = n - 1; i >= 0; i--) {     /* walk from the most significant digit */
        int rem = i;                       /* free digits after this position */
        for (int d = 0; d < digits[i]; d++) {
            int need = S - prefix - d;
            if (need >= 0 && need < MAXS)
                result += dp[rem][need];
        }
        prefix += digits[i];
        if (prefix > S) return result;     /* no further number can match */
    }
    if (prefix == S) result++;             /* X itself */
    return result;
}

int main(int argc, char *argv[]) {
    FILE *fp = fopen(argc > 1 ? argv[1] : "input.txt", "r");
    if (!fp) fp = stdin;                   /* read from keyboard if no file */

    long long L, R;
    int S;
    fscanf(fp, "%lld %lld %d", &L, &R, &S);
    if (fp != stdin) fclose(fp);

    buildTable();
    long long ans = countUpTo(R, S) - countUpTo(L - 1, S);
    printf("Count: %lld\n", ans);
    return 0;
}
