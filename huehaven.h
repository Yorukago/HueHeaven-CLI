#ifndef HUEHAVEN_H
# define HUEHAVEN_H

# define HUEHAVEN_VERSION "0.1.0"

# include <stdint.h>

typedef struct
{
	uint8_t				r;
	uint8_t				g;
	uint8_t				b;
}						RGB;

typedef enum
{
	PAL_RGB,
	PAL_ANSI
}						PaletteType;

typedef struct
{
	PaletteType			type;
	const char			*name;
	const char			*mood_description;
	RGB					rgb_colors[5];
	const char			*ansi_codes[5];
	const char			*ansi_names[5];
}						Palette;

typedef struct
{
	const char			*name;
	const Palette		*palettes;
	int					num_palettes;
}						Collection;

extern const Collection	collections[];
extern const int		num_collections;

void					print_color_swatch(const Palette *p);
void					print_color_swatch_compact(const Palette *p);
void					print_color_codes_preview(const Palette *p);
void					print_spectrum_map(void);

#endif
