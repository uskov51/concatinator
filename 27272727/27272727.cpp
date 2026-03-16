
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>


bool isKey(const char* str, const char* key) {
    while (*str && *key && *str == *key) {
        str++;
        key++;
    }
    return *key == '\0';
}

void copyString(char* dest, const char* src) {
    while (*src) {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';
}


void concatFiles(const char** inputFiles, int fileCount, const char* outputFile) {
    FILE* output = fopen(outputFile, "w");
    if (!output) {
        std::cout << "Error opening output file: " << outputFile << "\n";
        return;
    }

    const int BUFFER_SIZE = 4096;
    char buffer[BUFFER_SIZE];

    for (int i = 0; i < fileCount; i++) {
        FILE* input = fopen(inputFiles[i], "r");
        if (!input) {
            std::cout << "Error opening input file: " << inputFiles[i] << "\n";
            continue;
        }

        std::cout << "Processing: " << inputFiles[i] << "\n";

        size_t bytesRead;
        while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, input)) > 0) {
            fwrite(buffer, 1, bytesRead, output);
        }

        fclose(input);
    }

    fclose(output);
    std::cout << "Files concatenated successfully to: " << outputFile << "\n";
}

void concatFromMaster(const char* masterFile, const char* outputFile) {
    FILE* master = fopen(masterFile, "r");
    if (!master) {
        std::cout << "Error opening master file: " << masterFile << "\n";
        return;
    }

    FILE* output = fopen(outputFile, "w");
    if (!output) {
        std::cout << "Error opening output file: " << outputFile << "\n";
        fclose(master);
        return;
    }

    const int BUFFER_SIZE = 4096;
    const int MAX_PATH_LENGTH = 256;
    char buffer[BUFFER_SIZE];
    char filePath[MAX_PATH_LENGTH];

    
    while (fgets(filePath, MAX_PATH_LENGTH, master)) {
        
        int len = 0;
        while (filePath[len] != '\0' && filePath[len] != '\n' && filePath[len] != '\r') {
            len++;
        }
        filePath[len] = '\0';

        if (len == 0) continue; 

        
        FILE* input = fopen(filePath, "r");
        if (!input) {
            std::cout << "Error opening file: " << filePath << "\n";
            continue;
        }

        std::cout << "Processing: " << filePath << "\n";

        size_t bytesRead;
        while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, input)) > 0) {
            fwrite(buffer, 1, bytesRead, output);
        }

        fclose(input);
    }

    fclose(master);
    fclose(output);
    std::cout << "Files from master list concatenated successfully to: " << outputFile << "\n";
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cout << "Usage:\n";
        std::cout << "  For individual files: " << argv[0] << " -i input1.txt input2.txt ... -o output.txt\n";
        std::cout << "  For master file: " << argv[0] << " -m master_input.txt -o output.txt\n";
        return 1;
    }

    if (isKey(argv[1], "-m") && argc >= 5 && isKey(argv[3], "-o")) {
        concatFromMaster(argv[2], argv[4]);
        return 0;
    }

    
    if (isKey(argv[1], "-i")) {
      
        int outputIndex = -1;
        for (int i = 2; i < argc; i++) {
            if (isKey(argv[i], "-o")) {
                outputIndex = i;
                break;
            }
        }

        if (outputIndex == -1 || outputIndex + 1 >= argc) {
            std::cout << "Error: Output file not specified or incorrect format\n";
            return 1;
        }

        int fileCount = outputIndex - 2;
        if (fileCount <= 0) {
            std::cout << "Error: No input files specified\n";
            return 1;
        }

        const char** inputFiles = new const char* [fileCount];
        for (int i = 0; i < fileCount; i++) {
            inputFiles[i] = argv[2 + i];
        }

        concatFiles(inputFiles, fileCount, argv[outputIndex + 1]);

        delete[] inputFiles;
        return 0;
    }

    std::cout << "Error: Invalid arguments\n";
    return 1;
}