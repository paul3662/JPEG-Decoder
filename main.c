#include <stdio.h>
#include "fileMethods.h"
enum Marker {
	SOI = 0xFFD8, // Start of Image
	APP = 0xFFE0, // Application0 (Default Header)
	DQT = 0xFFDB, // Define Quantization Table
	SOF = 0xFFC0, // Start of Frame
	DHT = 0xFFC4, // Define Huffman Table
	SOS = 0xFFDA, // Start of Scan
	EOI = 0xFFD9  // End of Image
};

struct marker {
	long int offset;
	long int length;
};

int main() {

	long int fileSize;
	FILE* filePtr = file_get("image.jpg", &fileSize);

	unsigned char* data = malloc(fileSize);
	file_read(filePtr, data, fileSize);

	//file_print(data, fileSize);

	long int pointer = 0;

	while (pointer < fileSize) {
		int value = data[pointer] * 256 + data[pointer + 1];

		int skip = 1;
		switch (value) {
		case SOI:
			printf("SOI gefunden bei %d\n", pointer);
			skip = 2;
			break;
		case APP:
			printf("APP gefunden bei %d\n", pointer);
			skip = 2 + data[pointer + 2] * 256 + data[pointer + 3];
			break;
		case DQT:
			printf("DQT gefunden bei %d\n", pointer);
			skip = 2 + data[pointer + 2] * 256 + data[pointer + 3];
			break;
		case SOF:
			printf("SOF gefunden bei %d\n", pointer);
			skip = 2 + data[pointer + 2] * 256 + data[pointer + 3];
			break;
		case DHT:
			printf("DHT gefunden bei %d\n", pointer);
			skip = 2 + data[pointer + 2] * 256 + data[pointer + 3];
			break;
		case SOS:
			printf("SOS gefunden bei %d\n", pointer);
			skip = 2 + data[pointer + 2] * 256 + data[pointer + 3];
			break;
		case EOI:
			printf("EOI gefunden bei %d\n", pointer);
			skip = 2;
			break;
		}
		pointer += skip;
	}

	printf("Filesize: %d Bytes", fileSize);

	return 0;
}

unsigned int concatenate(unsigned int x, unsigned int y) {
	unsigned int pow = 10;
	while (y >= pow) {
		pow *= 10;
	}
	return pow * x + y;
}
