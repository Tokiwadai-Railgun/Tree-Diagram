#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct file_s {
	size_t size;
	char* buffer;
};

typedef struct file_s FileContent;

struct meminfo_s {
	int total;
	int available;
	int active;
};

typedef struct meminfo_s MemInfo;


/// Read a file file and return a struct containing the buffer and it's size.
/// !!!! do not forget to free the buffer after using it
FileContent readFile(char* path, int numberOfLines) {
	const int lineSize = 64; // fixed length of 64 of each line

	// first open the file
	FILE* file = fopen(path, "r");
	int size = lineSize * numberOfLines;

	char* buffer = malloc(sizeof(char) * size); 

	if (buffer == NULL) {
		fclose(file);
		fprintf(stderr, "Error allocating the buffer to read file");
		exit(1);
	}

	// then read the requested number of files
	for (int i = 0; i < numberOfLines; i++) {
		char* currentLineIndex = buffer + (i * lineSize);
		printf("Char Index : %p\n", currentLineIndex);
		char* s = fgets(currentLineIndex, lineSize, file);
		printf("String result is %s\n", s);
		if (s == NULL) {
			break;
		}

		currentLineIndex[strcspn(buffer, "\n")] = 0;
	}

	FileContent returnValue;
	returnValue.size = size;
	returnValue.buffer = buffer;

	fclose(file);

	return returnValue;
}
MemInfo memInfo() {
	MemInfo returnValue;
	FileContent meminfo = readFile("/proc/meminfo", 3);
	printf("Memory info :\n%s\n", meminfo.buffer);

	
	free(meminfo.buffer); // MANDATORY

	return returnValue;
}

int main() {
	MemInfo ram = memInfo();
	while (0) {
	}

	return 0;
}
