#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void help(const char *program_name);
static void compress(void);
static void decompress(void);

char *HELP_ABBR = "-h";
char *HELP_FULL = "--help";

char *COMPRESS_ABBR = "-c";
char *COMPRESS_FULL = "--compress";

char *DECOMPRESS_ABBR = "-d";
char *DECOMPRESS_FULL = "--decompress";

int main(int argc, char *argv[]) {
    if(argc > 2) {
        help(argv[0]);
        return EXIT_FAILURE;
    }

    if( 0
        || argc == 1
        || !strncmp(COMPRESS_ABBR, argv[1], strlen(COMPRESS_ABBR))
        || !strncmp(COMPRESS_FULL, argv[1], strlen(COMPRESS_FULL))
    ) {
        compress();
    } else if( 0
        || !strncmp(DECOMPRESS_ABBR, argv[1], strlen(DECOMPRESS_ABBR))
        || !strncmp(DECOMPRESS_FULL, argv[1], strlen(DECOMPRESS_FULL))
    ) {
        decompress();
    } else if( 0
        || !strncmp(HELP_ABBR, argv[1], strlen(HELP_ABBR))
        || !strncmp(HELP_FULL, argv[1], strlen(HELP_FULL))
    ) {
        help(argv[0]);
    } else {
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}

void help(const char *program_name) {
    fprintf(stderr, "Usage: %s [OPTION]\n", program_name);

    fprintf(stderr, "\nDescription:\n");
    fprintf(stderr, "  Reads data from standard input and writes to standard output.\n");
    fprintf(stderr, "  By default, compresses the input stream.\n");

    fprintf(stderr, "\nOptions:\n");
    fprintf(stderr, "  %s, %s\t\tCompress input (default behavior)\n", COMPRESS_ABBR, COMPRESS_FULL);
    fprintf(stderr, "  %s, %s\t\tDecompress input\n", DECOMPRESS_ABBR, DECOMPRESS_FULL);
    fprintf(stderr, "  %s, %s\t\tShow this help message and exit\n", HELP_ABBR, HELP_FULL);

    fprintf(stderr, "\nExamples:\n");
    fprintf(stderr, "  cat file.txt | %s > file.cmp\n", program_name);
    fprintf(stderr, "      Compress file.txt into file.cmp\n\n");

    fprintf(stderr, "  cat file.cmp | %s %s > file.txt\n", program_name, DECOMPRESS_ABBR);
    fprintf(stderr, "      Decompress file.cmp into file.txt\n\n");

    fprintf(stderr, "  %s < file.txt > file.cmp\n", program_name);
    fprintf(stderr, "      Compress using redirection\n\n");

    fprintf(stderr, "  %s %s < file.cmp > file.txt\n", program_name, DECOMPRESS_ABBR);
    fprintf(stderr, "      Decompress using redirection\n");
}

void compress(void) {
    int c;
    int prev;
    int first = !0;
    int count = 0;

    while((c = getchar()) != EOF) {
        if(first) {
            prev = c;
            first = 0;
            continue;
        }
        count++;
        if(c != prev || count == 0377) {
            putchar(prev);
            putchar(count);
            prev = c;
            count = 0;
        }
    }
}

void decompress(void) {
    int c;
    int t;

    while((c = getchar()) != EOF) {
        t = getchar();
        if(t == EOF) t = 1;
        for(int i = 0; i < t; i++) {
            putchar(c);
        }
    }
}
