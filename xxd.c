#include <stdio.h>
#include <limits.h>
#include <stdlib.h>

int toHex(int lineCount, int offset, int limit, FILE* file, FILE* fileWrite) {
    
    if(fseek(file, offset, SEEK_SET) != 0) {
        perror("fseek");
        fclose(file);
        fclose(fileWrite);
        return 1;
    }
 
    unsigned char buffer[lineCount];

    size_t size = fread(buffer, 1, lineCount, file);
    while(limit > 0 && size > 0) {
        fprintf(fileWrite, "%08x: ", offset);

        char finalOutput[lineCount+1];

        for(int i = 0; i < size; i++) {
            if(buffer[i] == 0xA) {
                fprintf(fileWrite, "0a");
            } else {
                fprintf(fileWrite, "%02x", buffer[i]);
            }
            
            if(i % 2 == 1 || i == size-1) {
                fprintf(fileWrite, " ");
            }

            if(buffer[i] >= 0x20 && buffer[i] <= 0x7e) {
                finalOutput[i] = buffer[i];
            } else {
                finalOutput[i] = '.';
            }
        }

        int spaces = (lineCount-size) * 2 + (lineCount-size) / 2;
        for(int j = 0; j < spaces; j++) {
            fprintf(fileWrite, " ");
        }
        fprintf(fileWrite, " ");

        finalOutput[size] = '\0';

        fprintf(fileWrite, finalOutput);
        fprintf(fileWrite, "\n");

        offset += lineCount;
        limit -= size;

        if(lineCount < limit) {
            size = fread(buffer, 1, lineCount, file);
        } else {
            size = fread(buffer, 1, limit, file);
        }
    }
    fclose(file);
    fclose(fileWrite);
    return 0;
}

bool isFlag(char* flag) {
    if (flag[0] == '-') {
        return true;
    }
    return false;
}

int main(int argc, char *argv[]) {

    int lineCount = 16;
    int offset = 0;

    int limit = INT_MAX;

    FILE* file;
    bool fileGiven = false;
    char* fileName;

    FILE* fileWrite;
    bool fileReturnGiven = false;
    char* fileReturn;

    bool reverse = false;

    //parsing through command line args
    int iter = 1;
    while(iter < argc) {
        if (isFlag(argv[iter])) {
            switch(argv[iter][1]) {
                case 'r':
                    reverse = true;
                    iter+=1;
                    break;
                case 'c':
                    if(atoi(argv[iter+1]) != 0) {
                        lineCount = atoi(argv[iter+1]);
                    }
                    iter+=2;
                    break;
                case 'l':
                    if(atoi(argv[iter+1]) != 0) {
                        limit = atoi(argv[iter+1]);
                    }
                    iter+=2;
                    break;
                case 's':
                    char* end;
                    offset += strtol(argv[iter+1], &end, 0);
                    iter+=2;
                    break;
            }
        } else {
            if(!fileGiven) {
                fileName = argv[iter];
                fileGiven = true;
                iter++;
            } else {
                fileReturn = argv[iter];
                fileReturnGiven = true;
                iter++;
            }
        }
    }
    //

    // Opening file through either arg or stdin
    if (fileGiven) {
        file = fopen(fileName, "rb");
    } else {
        file = stdin;
    }

    if(fileReturnGiven) {
        fileWrite = fopen(fileReturn, "rb");
    } else {
        fileWrite = stdout;
    }

    if(file == NULL || fileWrite == NULL) {
        perror("File not opened");
        return 1;
    }
    // End

    if(!reverse) {
        toHex(lineCount, offset, limit, file, fileWrite);
    }
    

    return 0;
}




