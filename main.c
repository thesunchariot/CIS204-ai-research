#include "helpers.h"

void readLine(char *text, int size)
{
    fgets(text, size, stdin);

    text[strcspn(text, "\n")] = '\0';
}

int main(void)
{
    return 0;
}
