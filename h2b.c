#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char*  version = "0.0.1";

void h2b_print_help(char* first_arg)
{
    printf("hex2bin %s: convert hexadecimal number to binary\n\n"
        "Usage: %s [--help|-f <bits>] <number>\n"
        "\t--help: Print this message\n"
        "\t-f <bits>: Set output symbols amount e. g. %s -f 8 0xD: 00001101\n\n", version, first_arg, first_arg);
}

// Simple algorithm to generate binary number string
char* int_to_bin_width(unsigned long long n, int width) {
    int bits = 0;
    unsigned long long temp = n;
    if (temp == 0) bits = 1;
    else {
        while (temp > 0) {
            temp /= 2;
            bits++;
        }
    }

    int final_width = (width > bits) ? width : bits;

    char* buf = (char*)malloc(final_width + 1);
    if (!buf) return NULL;

    buf[final_width] = '\0';

    for (int i = final_width - 1; i >= 0; i--) {
        buf[i] = (n & 1) ? '1' : '0';
        n >>= 1;
    }

    return buf;
}

// Simple algorithm to parse hex number from string to integer
int parse_hex(char* str)
{
    unsigned long long result = 0;
    str += 2; // Skip 0x

    while (*str) {
        char c = *str;
        unsigned int value;

        if (c >= '0' && c <= '9')
            value = c - '0';
        else if (c >= 'A' && c <= 'F')
            value = 10 + (c - 'A');
        else if (c >= 'a' && c <= 'f')
            value = 10 + (c - 'a');
        else {
            // Wrong symbol
            break;
        }

        result = result * 16 + value;
        str++;
    }

    return result;
}

int main(int argc, char* argv[])
{
    int bits = 0;

    if (argc == 2 && !strcmp(argv[1], "--help"))
    {
        h2b_print_help(argv[0]);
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
        } else if (*argv[i] == '0' && *(argv[i] + 1) == 'x') {
            x = i;
        }
    }

    if (x == 0)
    {
        fprintf(stderr, "Usage: %s [-f <bits>] 0x<number>\n", argv[0]);
        return 1;
    }

    int num = parse_hex(argv[x]);

    char* string = int_to_bin_width(num, bits);

    printf("%s\n", string);

    free(string);

    return 0;
}