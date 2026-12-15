#include "fileMethods.h"

void file_read(FILE* filePtr, unsigned char* data, long int bytes) {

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

FILE* file_get(char* fileName, long int* fileSize) {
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

void file_print(unsigned char* data, long int bytes) {
	for (long int i = 0; i < bytes; i++) {
		unsigned char c = *(data + i);

		printf("%02x ", c);

		if ((i + 1) % 16 == 0) {
			printf("\n");
		}
	}
}