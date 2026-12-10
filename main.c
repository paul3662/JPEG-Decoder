#include <stdio.h>
#include <stdlib.h>

void readFile(FILE* filePtr, unsigned char* data, long int bytes);
FILE* getFile(char* fileName, long int* fileSize);
void printFile(unsigned char* data, long int bytes);
int main() {

	long int fileSize;
	FILE* filePtr = getFile("image.jpg", &fileSize);

	unsigned char* data = malloc(fileSize);
	readFile(filePtr, data, fileSize);

	printFile(data, fileSize);
	return 0;
}


void readFile(FILE* filePtr, unsigned char* data, long int bytes) {
	
	if (filePtr == NULL) {
		return;
	}

	fseek(filePtr, 0L, SEEK_SET);
	for (long int i = 0; i < bytes; i++) {
		unsigned char c = fgetc(filePtr);
		*(data + i) = c;
	}

	fclose(filePtr);
}

FILE* getFile(char* fileName, long int* fileSize) {
	FILE* filePtr;
	fopen_s(&filePtr, fileName, "rb");

	if (filePtr == NULL) {
		printf("File could not be opened\n");
		return NULL;
	}

	fseek(filePtr, 0L, SEEK_END);
	long int bytes = ftell(filePtr);
	*fileSize = bytes;

	return filePtr;

}

void printFile(unsigned char* data, long int bytes) {
	for (long int i = 0; i < bytes; i++) {
		unsigned char c = *(data + i);

		printf("%u ", c);

		if ((i + 1) % 16 == 0) {
			printf("\n");
		}
	}
}