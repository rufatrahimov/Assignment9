
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int timestamp;
    float temperature;
    float altitude;
    int status_code;
} TelemetryFrame;

int main(void) {
    FILE *fp;
    TelemetryFrame frame;

    long fileSize;
    long frameCount;
    int k = 2;

    // Open file in read and write binary mode
    fp = fopen("telemetry.bin", "r+b");

    if (fp == NULL) {
        printf("Error: Cannot open telemetry.bin\n");
        return 1;
    }

    // Move to the end of the file
    if (fseek(fp, 0, SEEK_END) != 0) {
        printf("Error seeking to end of file.\n");
        fclose(fp);
        return 1;
    }

    // Get total file size
    fileSize = ftell(fp);

    if (fileSize == -1L) {
        printf("Error getting file size.\n");
        fclose(fp);
        return 1;
    }

    // Calculate number of complete frames
    frameCount = fileSize / sizeof(TelemetryFrame);

    printf("File size: %ld bytes\n", fileSize);
    printf("Frame size: %zu bytes\n", sizeof(TelemetryFrame));
    printf("Total frames: %ld\n", frameCount);

    // Check whether the third frame exists
    if (k >= frameCount) {
        printf("Error: Third frame does not exist.\n");
        fclose(fp);
        return 1;
    }

    // Seek to the third frame (index 2)
    if (fseek(fp, k * sizeof(TelemetryFrame), SEEK_SET) != 0) {
        printf("Error seeking to frame.\n");
        fclose(fp);
        return 1;
    }

    // Read one telemetry frame
    if (fread(&frame, sizeof(TelemetryFrame), 1, fp) != 1) {
        printf("Error reading frame.\n");
        fclose(fp);
        return 1;
    }

    // Display original status code
    printf("Original status_code: %d\n", frame.status_code);

    // Update status code
    frame.status_code = 100;

    // Seek back one record
    if (fseek(fp, -(long)sizeof(TelemetryFrame), SEEK_CUR) != 0) {
        printf("Error seeking backward.\n");
        fclose(fp);
        return 1;
    }

    // Overwrite the modified frame
    if (fwrite(&frame, sizeof(TelemetryFrame), 1, fp) != 1) {
        printf("Error writing frame.\n");
        fclose(fp);
        return 1;
    }

    printf("Third frame updated successfully!\n");
    printf("New status_code: %d\n", frame.status_code);

    fclose(fp);

    return 0;
}
