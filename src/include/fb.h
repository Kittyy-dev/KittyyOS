#ifndef FB_H
#define FB_H

#include <stdarg.h>
#include <stdint.h>

#define CURSOR_WIDTH 2
#define CURSOR_HEIGHT 16

typedef struct {
    uint16_t pitch;
    uint16_t width;
    uint16_t height;
    uint8_t  bpp;
    uint32_t physbase;

    volatile uint8_t *base;

    uint8_t *backbuffer;
    uint32_t backbuffer_size;
} FBInfo;

extern FBInfo fb;

extern uint32_t FB_DEFAULT_FG;
extern uint32_t FB_DEFAULT_BG;

extern uint32_t fb_fg;
extern uint32_t fb_bg;

void map_framebuffer();
void fb_init();

void fb_set_fg(uint32_t fg);
void fb_set_bg(uint32_t bg);

void fb_putpixel(int x, int y, uint32_t color);
void fb_draw_circle(int cx, int cy, int r, uint32_t color);

void fb_put_bg_at(int x, int y, uint32_t bg);
void fb_putchar_at(int x, int y, char c, uint32_t color);

void fb_putc(char c);
void fb_print(const char* s);
void fb_printf(const char* fmt, va_list args);

void fb_clear_screen();
void fb_debug_glyph(char c);
void fb_test_rect(void);
void fb_move_cursor(int x, int y);
void gradientTest(void);
void atom_putpixel(uint8_t *buffer, int x, int y, uint32_t color);
void fb_scroll_screen(void);

void fb_cursor_draw(void);
void fb_cursor_erase(void);
void fb_cursor_tick(void);

void fb_print_at(int x, int y, const char *s, uint32_t color);

#endif
