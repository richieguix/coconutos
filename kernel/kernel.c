// Main kernel code
#include "../include/kernel.h"

// VGA text mode buffer
#define VGA_MEMORY 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

// Colors
#define COLOR_BLACK 0
#define COLOR_WHITE 15

// Current cursor position
static int cursor_x = 0;
static int cursor_y = 0;

// Clear the screen
void clear_screen() {
    unsigned short* video_memory = (unsigned short*)VGA_MEMORY;
    
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        video_memory[i] = (COLOR_BLACK << 4) | (COLOR_WHITE & 0x0F);
        video_memory[i] |= ' ';
    }
    
    cursor_x = 0;
    cursor_y = 0;
}

// Print a single character
void putchar(char c) {
    unsigned short* video_memory = (unsigned short*)VGA_MEMORY;
    unsigned short attribute = (COLOR_BLACK << 4) | (COLOR_WHITE & 0x0F);
    
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else {
        int index = cursor_y * VGA_WIDTH + cursor_x;
        video_memory[index] = (attribute << 8) | c;
        cursor_x++;
    }
    
    // Handle line wrapping
    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }
    
    // Simple scroll (just wrap to top for now)
    if (cursor_y >= VGA_HEIGHT) {
        cursor_y = 0;
    }
}

// Print a string
void print(const char* str) {
    while (*str) {
        putchar(*str);
        str++;
    }
}

// Simple string length function
int strlen(const char* str) {
    int len = 0;
    while (str[len]) {
        len++;
    }
    return len;
}

// Convert integer to string (simple version)
void itoa(int value, char* str) {
    if (value == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }
    
    int i = 0;
    int is_negative = 0;
    
    if (value < 0) {
        is_negative = 1;
        value = -value;
    }
    
    while (value > 0) {
        str[i++] = (value % 10) + '0';
        value /= 10;
    }
    
    if (is_negative) {
        str[i++] = '-';
    }
    
    str[i] = '\0';
    
    // Reverse string
    int start = 0;
    int end = i - 1;
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

// Main kernel function
void kernel_main() {
    clear_screen();
    
    print("Welcome to My Minimal Kernel!\n");
    print("============================\n\n");
    print("Kernel loaded successfully!\n");
    print("VGA text mode initialized.\n");
    print("Basic functions working.\n\n");
    
    // Test our itoa function
    print("Testing number conversion:\n");
    char buffer[32];
    itoa(42, buffer);
    print("Number 42 as string: ");
    print(buffer);
    print("\n");
    
    itoa(-123, buffer);
    print("Number -123 as string: ");
    print(buffer);
    print("\n\n");
    
    print("Kernel is now running...\n");
    print("System halted. You can reset to exit.\n");
    
    // Infinite loop - kernel keeps running
    while (1) {
        // Halt CPU until next interrupt (saves power)
        asm volatile ("hlt");
    }
}
