#ifndef KERNEL_H
#define KERNEL_H

// Basic type definitions
typedef unsigned char  uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int   uint32_t;
typedef signed char    int8_t;
typedef signed short   int16_t;
typedef signed int     int32_t;

#define NULL ((void*)0)

// Function declarations
void kernel_main(void);
void clear_screen(void);
void putchar(char c);
void print(const char* str);
int strlen(const char* str);
void itoa(int value, char* str);

#endif
