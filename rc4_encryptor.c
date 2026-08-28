#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void rc4(unsigned char *data, size_t length,
         const unsigned char *key, size_t key_length)
{
    unsigned char S[256];
    unsigned char temp;
    int j = 0;
    int i = 0;

    // Initialize S
    for (i = 0; i < 256; i++)
        S[i] = i;

    // Key Scheduling Algorithm (KSA)
    for (i = 0; i < 256; i++) {
        j = (j + S[i] + key[i % key_length]) % 256;

        temp = S[i];
        S[i] = S[j];
        S[j] = temp;
    }

    // Pseudo-Random Generation Algorithm (PRGA)
    i = 0;
    j = 0;

    for (size_t n = 0; n < length; n++) {
        i = (i + 1) % 256;
        j = (j + S[i]) % 256;

        temp = S[i];
        S[i] = S[j];
        S[j] = temp;

        unsigned char k = S[(S[i] + S[j]) % 256];

        data[n] ^= k;
    }
}

int main(void)
{
    const unsigned char key[] = "TeamDelta_RC4_Key";
    const size_t key_length = strlen((const char *)key);

    FILE *file;
    unsigned char *buffer;
    long file_size;

    // Open file in binary read mode
    file = fopen("file.txt", "rb");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Find file size
    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    rewind(file);

    if (file_size < 0) {
        fclose(file);
        return 1;
    }

    // Allocate memory
    buffer = malloc(file_size);

    if (buffer == NULL && file_size > 0) {
        fclose(file);
        printf("Memory allocation failed.\n");
        return 1;
    }

    // Read file into memory
    size_t bytes_read = fread(buffer, 1, file_size, file);
    fclose(file);

    if (bytes_read != (size_t)file_size) {
        free(buffer);
        printf("Error reading file.\n");
        return 1;
    }

    // Encrypt
    rc4(buffer, bytes_read, key, key_length);

    // Write encrypted data back
    file = fopen("file.txt", "wb");

    if (file == NULL) {
        perror("Error opening file for writing");
        free(buffer);
        return 1;
    }

    fwrite(buffer, 1, bytes_read, file);
    fclose(file);

    free(buffer);

    printf("file.txt encrypted successfully.\n");

    return 0;
}