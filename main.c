#include <stdio.h>
#include "fileMethods.h"
enum Marker {
	SOI = 0xFFD8, // Start of Image
	DQT = 0xFFDB, // Define Quantization Table
	SOF = 0xFFC0, // Start of Frame
	DHT = 0xFFC4, // Define Huffman Table
	SOS = 0xFFDA, // Start of Scan
	EOI = 0xFFD9  // End of Image
};
int main() {

	long int fileSize;
	FILE* filePtr = file_get("image.jpg", &fileSize);

	unsigned char* data = malloc(fileSize);
	file_read(filePtr, data, fileSize);

	//printFile(data, fileSize);
	enum Marker soi = SOI;
	printf("%02x", soi);
	return 0;
}

