BITS 16
ORG 0x7C00

start:
    mov si, hello
    mov ah, 0x0E
print:
    lodsb
    cmp al, 0
    je done
    int 0x10
    jmp print
done:
    hlt
    jmp done

hello db 'Hello from bootloader!', 13, 10, 0

times 510-($-$$) db 0
dw 0xAA55
