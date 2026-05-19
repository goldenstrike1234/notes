#include <stdio.h>
#include <limits.h>

long long power10(int n) {
    long long result = 1;
    while (n--) {
        result *= 10;
    }
    return result;
}

int countDigits(long long n) {
    if (n == 0) return 1;

    int count = 0;
    while (n != 0) {
        count++;
        n /= 10;
    }
    return count;
}

long long karatsuba(long long x, long long y) {
    if (x < 10 || y < 10)
        return x * y;
    
    int n = countDigits(x);
    if (countDigits(y) > n)
        n = countDigits(y);

    int half = n / 2;
    long long base = power10(half);

    long long a = x / base;
    
     long long b = x % base;
    long long c = y / base;
    long long d = y % base;

    long long ac = karatsuba(a, c);
    long long bd = karatsuba(b, d);
    long long ad_bc = karatsuba(a + b, c + d) - ac -  bd;

    return ac * power10(2 * half) + ad_bc * base + bd;
}

int main() {
    long long x, y;
    char extra;

     
    while (1) {
        printf("Enter two numbers (<= 1,000,000,000): ");

        int result = scanf("%lld %lld%c", &x, &y, &extra);

        if (result != 3 || extra != '\n') {
            printf("Invalid input! Enter exactly two integers.\n");
        } 
        else if (x < 0 || y < 0) {
            printf("Error: Only non-negative numbers allowed.\n");
        } 
        else if (x > 1000000000LL || y > 1000000000LL) {
            printf("Out of range! Use values <= 1,000,000,000\n");
        } 
        else {
            break;  
        }

       
        while (getchar() != '\n');
    }

    long long result = karatsuba(x, y);
    printf("Result = %lld\n", result);

    return 0;
}