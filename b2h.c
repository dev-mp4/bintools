#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char*  version = "0.0.1";

void b2h_print_help(char* first_arg)
{
    printf("bin2hex %s: convert binary number to hexadecimal\n\n"
        "Usage: %s [--help|-f <bits>] 0x<number>\n"
        "\t--help: Print this message\n"
        "\t-f <bits>: Set output symbols amount e. g. %s -f 32 1101: 0x0000000D\n\n", version, first_arg, first_arg);
}

// Simple algorithm to parse binary number from string to integer
int parse_binary(char* str)
{
    unsigned long long result = 0;

    while (*str) {
        result = result * 2 + (*str - '0');
        str++;
    }

    return result;
}

int main(int argc, char* argv[])
{
    int bits = 0;

    if (argc == 2 && !strcmp(argv[1], "--help"))
    {
        b2h_print_help(argv[0]);
        return 0;
    }

    int x = 0;
    for (int i = 0; i < argc; i++)
    {
        if (!strcmp(argv[i], "-f"))
        {
            if (argv[i + 1] == NULL)
            {
                fprintf(stderr, "Usage: %s -f <bits> <number>\n", argv[0]);
                return 1;
            }
            bits = atoi(argv[i + 1]);
            i++;
        } else if (*argv[i] == '0' || *argv[i] == '1') {
            x = i;
        }
    }

    if (x == 0)
    {
        fprintf(stderr, "Usage: %s [-f <bits>] <number>\n", argv[0]);
        return 1;
    }

    if (bits == 0) printf("0x%X\n", parse_binary(argv[x]));
    else printf("0x%0*X\n", bits, parse_binary(argv[x]));

    return 0;
}