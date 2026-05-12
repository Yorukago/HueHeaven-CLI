#include "huehaven.h"
#include <stdio.h>
#include <termios.h>
#include <unistd.h>

void	enable_raw_mode(struct termios *orig_termios)
{
	struct termios	raw;

	tcgetattr(STDIN_FILENO, orig_termios);
	raw = *orig_termios;
	raw.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void	disable_raw_mode(struct termios *orig_termios)
{
	tcsetattr(STDIN_FILENO, TCSAFLUSH, orig_termios);
}

int	main(void)
{
	int				current_collection = 0;
	int				current_palette_idx = 0;
	struct termios	orig_termios;
	int				ch;
	int				seq1;
	int				seq2;

	if (isatty(STDIN_FILENO))
		enable_raw_mode(&orig_termios);
	while (1)
	{
		const Collection	*c = &collections[current_collection];
		const Palette		*p = &c->palettes[current_palette_idx];

		printf("\033[2J\033[H");
		printf("=== HueHaven Lookbook ===\n\n");
		printf("Collection: %s (%d/%d)\n", c->name, current_palette_idx + 1, c->num_palettes);
		printf("Palette: %s\n", p->name);
		printf("Colors: ");
		print_color_swatch(p);
		printf("\n\033[3m\"Currently viewing: %s ~ %s\"\033[0m\n", p->name, p->mood_description);
		printf("\n");
		print_color_codes_preview(p);
		printf("\nControls: [\xE2\x86\x90\xE2\x86\x92] Collections | [\xE2\x86\x91\xE2\x86\x93] Palettes | [q] Quit\n");
		ch = getchar();
		if (ch == '\033')
		{
			seq1 = getchar();
			if (seq1 == '[')
			{
				seq2 = getchar();
				if (seq2 == 'A')
				{
					current_palette_idx--;
					if (current_palette_idx < 0)
						current_palette_idx = c->num_palettes - 1;
				}
				else if (seq2 == 'B')
				{
					current_palette_idx++;
					if (current_palette_idx >= c->num_palettes)
						current_palette_idx = 0;
				}
				else if (seq2 == 'C')
				{
					current_collection++;
					if (current_collection >= num_collections)
						current_collection = 0;
					current_palette_idx = 0;
				}
				else if (seq2 == 'D')
				{
					current_collection--;
					if (current_collection < 0)
						current_collection = num_collections - 1;
					current_palette_idx = 0;
				}
			}
		}
		else if (ch == 'q' || ch == 'Q')
			break ;
	}
	if (isatty(STDIN_FILENO))
		disable_raw_mode(&orig_termios);
	printf("Goodbye!\n");
	return (0);
}
