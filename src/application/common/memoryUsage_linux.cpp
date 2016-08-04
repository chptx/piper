#include "memoryUsage.h"

#include "stdlib.h"
#include "stdio.h"
#include "string.h"

namespace piper {

unsigned int parseLine(char* line){
    // This assumes that a digit will be found and the line ends in " Kb".
    unsigned int i = strlen(line);
    const char* p = line;
    while (*p <'0' || *p > '9') p++;
    line[i-3] = '\0';
    i = (unsigned int)atoi(p);
    return i;
}

unsigned int getMemoryUsage() {
    FILE* file = fopen("/proc/self/status", "r");
    unsigned int result = 0;
    char line[128];

    while (fgets(line, 128, file) != NULL){
        if (strncmp(line, "VmRSS:", 6) == 0){
            result = parseLine(line);
            break;
        }
    }
    fclose(file);
    return 1000*result;
}

}
