#include <stdio.h>
#include <string.h>

int main() {
    char a[30], fs[100] = "";
    char t[3], sd, ed, s[3], d[3];
    int i;

    printf("Enter characters to be stuffed: ");
    scanf("%s", a);

    printf("Enter a character that represents starting delimiter: ");
    scanf(" %c", &sd);

    printf("Enter a character that represents ending delimiter: ");
    scanf(" %c", &ed);

    s[0] = sd; s[1] = sd; s[2] = '\0';
    d[0] = ed; d[1] = ed; d[2] = '\0';

    strcat(fs, s); // Add starting delimiter

    for (i = 0; i < strlen(a); i++) {
        t[0] = a[i];
        t[1] = '\0';
        if (a[i] == sd)
            strcat(fs, s); // Stuff starting delimiter
        else if (a[i] == ed)
            strcat(fs, d); // Stuff ending delimiter
        else
            strcat(fs, t); // Normal character
    }

    strcat(fs, d); // Add ending delimiter

    printf("\nAfter stuffing: %s\n", fs);

    return 0;
}

