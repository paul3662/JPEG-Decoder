#ifndef FILE_METHODS_H
#define FILE_METHODS_H

#include <stdio.h>
#include <stdlib.h>

void file_read(FILE* filePtr, unsigned char* data, long int bytes);
FILE* file_get(char* fileName, long int* fileSize);
void file_print(unsigned char* data, long int bytes);

#endif