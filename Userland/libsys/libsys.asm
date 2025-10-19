GLOBAL sys_read
GLOBAL sys_write
GLOBAL sys_putchar
GLOBAL sys_draw_rect
GLOBAL sys_put_pixel
GLOBAL sys_get_screen_width
GLOBAL sys_get_screen_height
GLOBAL sys_set_font_size
GLOBAL sys_set_text_color
GLOBAL sys_get_ticks
GLOBAL sys_sleep
GLOBAL sys_clear_screen
GLOBAL sys_get_char
GLOBAL sys_get_char_nonblocking
GLOBAL sys_get_regs

section .text

sys_read:
    push rbp
    mov rbp, rsp
    mov rax, 0x01
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_write:
    push rbp
    mov rbp, rsp
    mov rax, 0x02
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_putchar:
    push rbp
    mov rbp, rsp
    mov rax, 0x03
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_draw_rect:
    push rbp
    mov rbp, rsp
    mov rax, 0x10
    mov r8, r9
    mov r9, rcx
    mov rcx, rdx
    mov rdx, rsi
    mov rsi, rdi
    mov rdi, [rbp + 16]
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_put_pixel:
    push rbp
    mov rbp, rsp
    mov rax, 0x11
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_get_screen_width:
    push rbp
    mov rbp, rsp
    mov rax, 0x12
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_get_screen_height:
    push rbp
    mov rbp, rsp
    mov rax, 0x13
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_set_font_size:
    push rbp
    mov rbp, rsp
    mov rax, 0x20
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_set_text_color:
    push rbp
    mov rbp, rsp
    mov rax, 0x21
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_get_ticks:
    push rbp
    mov rbp, rsp
    mov rax, 0x30
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_sleep:
    push rbp
    mov rbp, rsp
    mov rax, 0x31
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_clear_screen:
    push rbp
    mov rbp, rsp
    mov rax, 0x40
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_get_char:
    push rbp
    mov rbp, rsp
    mov rax, 0x41
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_get_char_nonblocking:
    push rbp
    mov rbp, rsp
    mov rax, 0x42
    int 0x80
    mov rsp, rbp
    pop rbp
    ret

sys_get_regs:
    push rbp
    mov rbp, rsp
    mov rax, 0x43
    int 0x80
    mov rsp, rbp
    pop rbp
    ret
