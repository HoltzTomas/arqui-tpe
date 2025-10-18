#include <stdint.h>

struct vbe_mode_info_structure {
    uint16_t attributes;
    uint8_t window_a;
    uint8_t window_b;
    uint16_t granularity;
    uint16_t window_size;
    uint16_t segment_a;
    uint16_t segment_b;
    uint32_t win_func_ptr;
    uint16_t pitch;           // bytes per horizontal line
    uint16_t width;           // width in pixels
    uint16_t height;          // height in pixels
    uint8_t w_char;
    uint8_t y_char;
    uint8_t planes;
    uint8_t bpp;              // bits per pixel
    uint8_t banks;
    uint8_t memory_model;
    uint8_t bank_size;
    uint8_t image_pages;
    uint8_t reserved0;

    uint8_t red_mask;
    uint8_t red_position;
    uint8_t green_mask;
    uint8_t green_position;
    uint8_t blue_mask;
    uint8_t blue_position;
    uint8_t reserved_mask;
    uint8_t reserved_position;
    uint8_t direct_color_attributes;

    uint32_t framebuffer;     // physical address of linear framebuffer
    uint32_t off_screen_mem_off;
    uint16_t off_screen_mem_size;
    uint8_t reserved1[206];
} __attribute__ ((packed));

typedef struct vbe_mode_info_structure * VBEInfoPtr;

VBEInfoPtr VBE_mode_info = (VBEInfoPtr) 0x0000000000005C00;

void putPixel(uint32_t hexColor, uint64_t x, uint64_t y) {
    uint8_t * framebuffer = (uint8_t *)(unsigned long long)(VBE_mode_info->framebuffer);
    uint64_t offset = (x * ((VBE_mode_info->bpp) >> 3)) + (y * VBE_mode_info->pitch);
    uint8_t b = (hexColor) & 0xFF;
    uint8_t g = (hexColor >> 8) & 0xFF;
    uint8_t r = (hexColor >> 16) & 0xFF;

    framebuffer[offset]     = b;
    framebuffer[offset + 1] = g;
    framebuffer[offset + 2] = r;
}

void drawRectangle(uint32_t hexColor, uint64_t width, uint64_t height,
                   uint64_t initial_pos_x, uint64_t initial_pos_y) {
    for (uint64_t y = initial_pos_y; y - initial_pos_y < height; y++) {
        for (uint64_t x = initial_pos_x; x - initial_pos_x < width; x++) {
            putPixel(hexColor, x, y);
        }
    }
}

void fillVideoMemory(uint32_t hexColor) {
    uint8_t * framebuffer = (uint8_t *)(unsigned long long)(VBE_mode_info->framebuffer);
    uint16_t width = VBE_mode_info->width;
    uint16_t height = VBE_mode_info->height;

    uint8_t b = (hexColor) & 0xFF;
    uint8_t g = (hexColor >> 8) & 0xFF;
    uint8_t r = (hexColor >> 16) & 0xFF;

    uint64_t yoffset;
    for (uint16_t y = 0; y < height; y++) {
        yoffset = (y * VBE_mode_info->pitch);
        for (uint16_t x = 0; x < width; x++) {
            uint64_t offset = (x * ((VBE_mode_info->bpp) >> 3)) + yoffset;
            framebuffer[offset] = b;
            framebuffer[offset + 1] = g;
            framebuffer[offset + 2] = r;
        }
    }
}

void scrollVideoMemoryUp(uint16_t scroll, uint32_t fillColor) {
    uint8_t * framebuffer = (uint8_t *)(unsigned long long)(VBE_mode_info->framebuffer);
    uint16_t width = VBE_mode_info->width;
    uint16_t height = VBE_mode_info->height;

    uint8_t b = (fillColor) & 0xFF;
    uint8_t g = (fillColor >> 8) & 0xFF;
    uint8_t r = (fillColor >> 16) & 0xFF;

    uint64_t yoffset, ynoffset, offset, new_offset, xo;
    for (uint16_t y = 0; y < height - scroll; y++) {
        yoffset = (y * VBE_mode_info->pitch);
        ynoffset = ((y + scroll) * VBE_mode_info->pitch);
        for (uint16_t x = 0; x < width; x++) {
            xo = (x * ((VBE_mode_info->bpp) >> 3));
            offset = xo + yoffset;
            new_offset = xo + ynoffset;
            framebuffer[offset] = framebuffer[new_offset];
            framebuffer[offset + 1] = framebuffer[new_offset + 1];
            framebuffer[offset + 2] = framebuffer[new_offset + 2];
        }
    }

    for (uint16_t y = height - scroll; y < height; y++) {
        yoffset = (y * VBE_mode_info->pitch);
        for (uint16_t x = 0; x < width; x++) {
            offset = (x * ((VBE_mode_info->bpp) >> 3)) + yoffset;
            framebuffer[offset] = b;
            framebuffer[offset + 1] = g;
            framebuffer[offset + 2] = r;
        }
    }
}

uint16_t getWindowHeight(void) {
    return VBE_mode_info->height;
}

uint16_t getWindowWidth(void) {
    return VBE_mode_info->width;
}
