#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int readCount(const char *prompt, int low, int high)
{
    char line[80], *end;
    for (;;) {
        printf("%s: ", prompt);
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin))
            exit(EXIT_FAILURE);

        if (!strchr(line, '\n') && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        } else {
            errno = 0;
            long value = strtol(line, &end, 10);
            if (end != line && !errno && value >= low && value <= high) {
                while (*end == ' ' || *end == '\t')
                    end++;
                if (*end == '\n' || *end == '\0')
                    return (int)value;
            }
        }
        printf("Enter a whole number from %d to %d.\n", low, high);
    }
}

int classesNeeded(int attended, int held)
{
    int extra = 0;
    while (4 * attended < 3 * held) {
        attended++;
        held++;
        extra++;
    }
    return extra;
}

int main(void)
{
    puts("Attendance Planner | Target 75%");
    int held = readCount("Classes held", 1, 10000);
    int attended = readCount("Classes attended", 0, held);
    double percent = 100.0 * attended / held;
    int extra = classesNeeded(attended, held);

    printf("Current attendance: %.2f%%\n", percent);
    if (extra == 0)
        puts("Target reached.");
    else {
        printf("Consecutive classes needed: %d\n", extra);
        printf("After attending: %d out of %d (75%%)\n",
               attended + extra, held + extra);
    }
    return 0;
}
