#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#define MAX_PEOPLE 10

int readPayment(const char *text, long *amount)
{
    char *end;
    errno = 0;
    long value = strtol(text, &end, 10);
    if (errno || end == text || *end != '\0' || value < 0 || value > 100000)
        return 0;
    *amount = value * 100;
    return 1;
}

long shareFor(long total, int count, int index)
{
    long share = total / count;
    if (index < total % count)
        share++;
    return share;
}

void printMoney(long paise)
{
    printf("Rs %ld.%02ld", paise / 100, paise % 100);
}

int main(int argc, char *argv[])
{
    int count = argc - 1;
    long paid[MAX_PEOPLE], total = 0;

    if (count < 2 || count > MAX_PEOPLE) {
        puts("Enter payments for 2 to 10 people. Example: split 200 100 0");
        return 1;
    }

    for (int i = 0; i < count; i++) {
        if (!readPayment(argv[i + 1], &paid[i])) {
            printf("Person %d: enter whole rupees from 0 to 100000.\n", i + 1);
            return 1;
        }
        total += paid[i];
    }

    printf("Total for %d people: ", count);
    printMoney(total);
    puts("\n");
    for (int i = 0; i < count; i++) {
        long share = shareFor(total, count, i);
        long balance = paid[i] - share;
        printf("Person %d | Share: ", i + 1);
        printMoney(share);
        if (balance == 0) {
            puts(" | Settled");
        } else {
            printf(" | %s ", balance > 0 ? "Gets back" : "Owes");
            printMoney(labs(balance));
            putchar('\n');
        }
    }
    return 0;
}
