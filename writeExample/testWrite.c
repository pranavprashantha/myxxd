#include <stdio.h>

int main(void) {
    unsigned char value = 65;

    FILE *a = fopen("text.bin", "wb");
    fprintf(a, "%d", value);   // formats 65 as text, then writes it
    fclose(a);

    FILE *b = fopen("hex.bin", "wb");
    fprintf(b, "%02x", value); // formats 65 as hex text, then writes it
    fclose(b);

    FILE *c = fopen("raw.bin", "wb");
    fwrite(&value, 1, 1, c);   // writes the byte itself, no formatting
    fclose(c);

    return 0;
}
