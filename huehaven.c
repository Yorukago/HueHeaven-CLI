#include <stdio.h>
#include "huehaven.h"

static void reset_color() 
{
    printf("\033[0m");
}

void print_color_swatch(const Palette *p) 
{
    for (int i = 0; i < 5; i++)
	{
        if (p->type == PAL_RGB)
            printf("\033[48;2;%d;%d;%dm      ", p->rgb_colors[i].r, p->rgb_colors[i].g, p->rgb_colors[i].b);
        else
            printf("%s\033[7m      \033[27m", p->ansi_codes[i]);
    }
    reset_color();
    printf("\n");
}

void print_color_swatch_compact(const Palette *p)
{
    for (int i = 0; i < 5; i++)
	{
        if (p->type == PAL_RGB)
            printf("\033[48;2;%d;%d;%dm  ", p->rgb_colors[i].r, p->rgb_colors[i].g, p->rgb_colors[i].b);
        else
            printf("%s\033[7m  \033[27m", p->ansi_codes[i]);
    }
    reset_color();
}

void print_color_codes_preview(const Palette *p)
{
    for (int i = 0; i < 5; i++) 
	{
        if (p->type == PAL_RGB) 
		{
            RGB c = p->rgb_colors[i];
            printf("\033[38;2;%d;%d;%dm", c.r, c.g, c.b);
            printf("Preview \xE2\x96\x88  RGB(%3d, %3d, %3d)  ->  \\033[38;2;%d;%d;%dm", c.r, c.g, c.b, c.r, c.g, c.b);
        } 
		else 
		{
            printf("%s", p->ansi_codes[i]);
            printf("Preview \xE2\x96\x88  %-6s  ->  ", p->ansi_names[i]);
            const char *code = p->ansi_codes[i];
            for (int j = 0; code[j] != '\0'; j++) {
                if (code[j] == '\033') printf("\\e");
                else putchar(code[j]);
            }
        }
        reset_color();
        printf("\n");
    }
    printf("\n");
}

void print_spectrum_map() 
{
    printf("--- 256-Color Spectrum Map ---\n\n");
    for (int g = 0; g < 6; g++) {
        for (int r = 0; r < 6; r++) {
            for (int b = 0; b < 6; b++) {
                int code = 16 + 36 * r + 6 * g + b;
                printf("\033[48;5;%dm  \033[0m", code);
            }
            if (r < 5) printf(" ");
        }
        printf("\n");
    }
    printf("\n");
    
    for (int i = 232; i <= 255; i++) {
        printf("\033[48;5;%dm  \033[0m", i);
    }
    printf("\n\n");
}
