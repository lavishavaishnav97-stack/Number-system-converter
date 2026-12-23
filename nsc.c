#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#ifdef _WIN32
#include <conio.h>
#define CLEAR "cls"
#else
#include <termios.h>
#include <unistd.h>
#define CLEAR "clear"
/* Linux/macOS replacement for conio's getch(): read one key without Enter */
static int getch(void)
{
    struct termios oldt, newt;
    int ch;
    fflush(stdout);
    if (tcgetattr(STDIN_FILENO, &oldt) != 0) {   /* input is not a terminal */
        ch = getchar();                           /* piped input: take one line */
        if (ch != EOF && ch != '\n') { int rest; while ((rest = getchar()) != '\n' && rest != EOF) { } }
        return ch;
    }
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif

static void quit(void)
{
    printf("\n\nThanks for Using My App..\n\nUse Again......\n");
    exit(0);
}

/* Reads a whole line and converts it from the given base.
   Asks again if the input is empty, invalid or too large. */
static unsigned long long readNumber(const char *name, int base)
{
    char line[100];
    for (;;) {
        printf("Enter a %s Number -- ", name);
        if (!fgets(line, sizeof line, stdin)) quit();
        if (!strchr(line, '\n')) {               /* discard an over-long line */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf("Too long, try again.\n");
            continue;
        }
        line[strcspn(line, "\r\n")] = '\0';

        unsigned long long value = 0;
        int ok = line[0] != '\0';
        for (int i = 0; ok && line[i]; i++) {
            int ch = toupper((unsigned char)line[i]);
            int d = isdigit(ch) ? ch - '0' : (ch >= 'A' && ch <= 'F') ? ch - 'A' + 10 : 99;
            if (d >= base || value > (ULLONG_MAX - d) / base) ok = 0;
            else value = value * base + d;
        }
        if (ok) return value;
        printf("Invalid or too large, try again.\n");
    }
}

static void printInBase(const char *name, unsigned long long value, int base)
{
    char out[65];
    int i = 64;
    out[i] = '\0';
    do {                                         /* do-while so that 0 prints "0" */
        out[--i] = "0123456789ABCDEF"[value % base];
        value /= base;
    } while (value > 0);
    printf("\n%s is -- %s\n", name, &out[i]);
}

static void decimalToBinary(void)
{
    printf("Decimal To Binary\n\n");
    printInBase("Binary", readNumber("Decimal", 10), 2);
}

static void decimalToOctal(void)
{
    printf("Decimal To Octal\n\n");
    printInBase("Octal", readNumber("Decimal", 10), 8);
}

static void decimalToHexaDecimal(void)
{
    printf("Decimal To HexaDecimal\n\n");
    printInBase("HexaDecimal", readNumber("Decimal", 10), 16);
}

static void binaryToDecimal(void)
{
    printf("Binary To Decimal\n\n");
    printInBase("Decimal", readNumber("Binary", 2), 10);
}

static void binaryToOctal(void)
{
    printf("Binary To Octal\n\n");
    printInBase("Octal", readNumber("Binary", 2), 8);
}

static void binaryToHexaDecimal(void)
{
    printf("Binary To HexaDecimal\n\n");
    printInBase("HexaDecimal", readNumber("Binary", 2), 16);
}

static void octalToDecimal(void)
{
    printf("Octal To Decimal\n\n");
    printInBase("Decimal", readNumber("Octal", 8), 10);
}

static void octalToBinary(void)
{
    printf("Octal To Binary\n\n");
    printInBase("Binary", readNumber("Octal", 8), 2);
}

static void octalToHexaDecimal(void)
{
    printf("Octal To HexaDecimal\n\n");
    printInBase("HexaDecimal", readNumber("Octal", 8), 16);
}

static void hexaDecimalToDecimal(void)
{
    printf("HexaDecimal To Decimal\n\n");
    printInBase("Decimal", readNumber("HexaDecimal", 16), 10);
}

static void hexaDecimalToBinary(void)
{
    printf("HexaDecimal To Binary\n\n");
    printInBase("Binary", readNumber("HexaDecimal", 16), 2);
}

static void hexaDecimalToOctal(void)
{
    printf("HexaDecimal To Octal\n\n");
    printInBase("Octal", readNumber("HexaDecimal", 16), 8);
}

int main(void)
{
    void (*convert[])(void) = {
        decimalToBinary,
        decimalToOctal,
        decimalToHexaDecimal,
        binaryToDecimal,
        binaryToOctal,
        binaryToHexaDecimal,
        octalToDecimal,
        octalToBinary,
        octalToHexaDecimal,
        hexaDecimalToDecimal,
        hexaDecimalToBinary,
        hexaDecimalToOctal,
    };
    const char *keys = "123456789ABC";

    for (;;) {
        system(CLEAR);
        printf("Number System Converter\n");
        printf("1. Decimal To Binary\n");
        printf("2. Decimal To Octal\n");
        printf("3. Decimal To HexaDecimal\n");
        printf("4. Binary To Decimal\n");
        printf("5. Binary To Octal\n");
        printf("6. Binary To HexaDecimal\n");
        printf("7. Octal To Decimal\n");
        printf("8. Octal To Binary\n");
        printf("9. Octal To HexaDecimal\n");
        printf("A. HexaDecimal To Decimal\n");
        printf("B. HexaDecimal To Binary\n");
        printf("C. HexaDecimal To Octal\n");
        printf("E. Exit\n");
        printf("Enter Your Choice..");

        int c = getch();
        if (c == EOF || toupper(c) == 'E') quit();

        const char *p = c ? strchr(keys, toupper(c)) : NULL;
        if (!p) continue;                        /* unknown key: show menu again */

        do {
            system(CLEAR);
            convert[p - keys]();
            printf("\nPress 1 to Continue, 2 for Main Menu, 3 to Exit\n");
            do { c = getch(); } while (c != '1' && c != '2' && c != '3' && c != EOF);
        } while (c == '1');

        if (c != '2') quit();
    }
}
