
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main(void) {
    FILE *input = fopen("events.log", "r");
    FILE *output;

    int ch;
    int TC = 0, TL = 0, TEL = 0;
    int WARN = 0, INFO = 0, ERR = 0;

    int lineHasContent = 0;
    char line[1024];

    if (input == NULL) {
        printf("Error: Cannot open events.log\n");
        return 1;
    }

    while (fgets(line, sizeof(line), input) != NULL) {

        int length = strlen(line);
        int hasNonWhitespace = 0;

        // Count non-whitespace characters
        for (int i = 0; i < length; i++) {
            if (!isspace((unsigned char)line[i])) {
                TC++;
                hasNonWhitespace = 1;
            }
        }

        // Count non-empty and empty lines
        if (hasNonWhitespace) {
            TL++;
        } else {
            TEL++;
        }

        // Count alert tags
        if (strstr(line, "WARN") != NULL)
            WARN++;

        if (strstr(line, "INFO") != NULL)
            INFO++;

        if (strstr(line, "ERR") != NULL)
            ERR++;
    }

    // Check for file reading errors
    if (ferror(input)) {
        printf("Error while reading the file.\n");
        fclose(input);
        return 1;
    }

    fclose(input);

    // Open report.txt for writing
    output = fopen("report.txt", "w");

    if (output == NULL) {
        printf("Error: Cannot create report.txt\n");
        return 1;
    }

    // Write results to report.txt
    fprintf(output,
            "TC: %d, TL: %d, WARN: %d, INFO: %d, ERR: %d, TEL: %d\n",
            TC, TL, WARN, INFO, ERR, TEL);

    fclose(output);

    printf("Report successfully created!\n");

    return 0;
}
