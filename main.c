#include "huehaven.h"
#include "config.h"
#include "favorites.h"
#include "export.h"
#include "clipboard.h"
#include "image.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

#define MAX_SEARCH_MATCHES 256

typedef struct
{
	int	col;
	int	idx;
}	SearchMatch;

static int	find_collection_index(const Collection *cols, int n, const char *name)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (strcmp(cols[i].name, name) == 0)
			return (i);
		i++;
	}
	return (-1);
}

static int	find_palette_index(const Collection *c, const char *name)
{
	int	i;

	i = 0;
	while (i < c->num_palettes)
	{
		if (strcmp(c->palettes[i].name, name) == 0)
			return (i);
		i++;
	}
	return (-1);
}

static Collection	*build_favorites_collection(const Collection *base, int num_base)
{
	Palette		*palettes;
	int			total;
	int			count;
	int			i;
	int			j;
	Collection	*col;

	total = 0;
	i = 0;
	while (i < num_base)
		total += base[i++].num_palettes;
	palettes = malloc(sizeof(Palette) * total);
	count = 0;
	i = 0;
	while (i < num_base)
	{
		j = 0;
		while (j < base[i].num_palettes)
		{
			if (favorites_contains(base[i].palettes[j].name))
				palettes[count++] = base[i].palettes[j];
			j++;
		}
		i++;
	}
	if (count == 0)
	{
		free(palettes);
		return (NULL);
	}
	col = malloc(sizeof(Collection));
	col->name = "Favorites";
	col->palettes = palettes;
	col->num_palettes = count;
	return (col);
}

static void	refresh_collections(const Collection *base, int num_base,
		Collection **all_collections, int *total_collections,
		Collection **fav_collection)
{
	Collection	*fav;
	Collection	*merged;
	int			total;

	if (*fav_collection)
	{
		free((void *)(*fav_collection)->palettes);
		free(*fav_collection);
	}
	free(*all_collections);
	fav = build_favorites_collection(base, num_base);
	total = num_base + (fav ? 1 : 0);
	merged = malloc(sizeof(Collection) * total);
	if (fav)
	{
		merged[0] = *fav;
		memcpy(merged + 1, base, sizeof(Collection) * num_base);
	}
	else
		memcpy(merged, base, sizeof(Collection) * num_base);
	*fav_collection = fav;
	*all_collections = merged;
	*total_collections = total;
}

/* Merges the static built-in collections with the user's "Custom"
** collection (if palettes.conf has any). base_out may come back pointing
** at the static collections[] array itself when there is no custom one. */
static void	load_base_collections(Collection **base_out, int *num_base_out)
{
	Collection	*custom;
	Collection	*base;
	int			num_base;

	custom = load_custom_collection();
	if (custom)
	{
		num_base = num_collections + 1;
		base = malloc(sizeof(Collection) * num_base);
		memcpy(base, collections, sizeof(Collection) * num_collections);
		base[num_collections] = *custom;
		free(custom);
	}
	else
	{
		num_base = num_collections;
		base = (Collection *)collections;
	}
	*base_out = base;
	*num_base_out = num_base;
}

/* Frees a base array built by load_base_collections, including the
** strdup'd strings inside its "Custom" collection, if any. Safe to call
** on the bare collections[] array (does nothing). */
static void	free_base_collections(Collection *base, int num_base)
{
	int	i;

	if (base == collections)
		return ;
	if (num_base > num_collections)
	{
		i = 0;
		while (i < base[num_collections].num_palettes)
		{
			free((void *)base[num_collections].palettes[i].name);
			free((void *)base[num_collections].palettes[i].mood_description);
			i++;
		}
		free((void *)base[num_collections].palettes);
	}
	free(base);
}

/* After saving a new custom palette and reloading, jumps the cursor to
** the last palette in the "Custom" collection (where it was appended). */
static void	jump_to_custom_tail(const Collection *cols, int n, int *cur_col,
		int *cur_idx)
{
	int	idx;

	idx = find_collection_index(cols, n, "Custom");
	if (idx < 0)
		return ;
	*cur_col = idx;
	*cur_idx = cols[idx].num_palettes - 1;
}

typedef struct
{
	int			show_help;
	int			show_version;
	int			random_start;
	int			grid_start;
	int			favorites_start;
	int			list_and_exit;
	const char	*collection_name;
	const char	*palette_name;
}	CliOptions;

static void	print_usage(const char *prog)
{
	printf("Usage: %s [options]\n\n", prog);
	printf("A tiny terminal palette lookbook. Run with no options to open"
		" the interactive browser.\n\n");
	printf("Options:\n");
	printf("  -c, --collection <name>   Start in the given collection\n");
	printf("  -p, --palette <name>      Start on the given palette"
		" (any collection)\n");
	printf("  -f, --favorites           Start in the Favorites collection\n");
	printf("  -g, --grid                Start in grid view\n");
	printf("  -r, --random              Start on a random palette"
		" (overrides -c/-p/-f)\n");
	printf("  -l, --list                List every collection and palette,"
		" then exit\n");
	printf("  -h, --help                Show this help and exit\n");
	printf("  -V, --version             Show the version and exit\n");
}

static int	parse_args(int argc, char **argv, CliOptions *opts, char *err,
		size_t err_size)
{
	int			i;
	const char	*a;

	memset(opts, 0, sizeof(*opts));
	i = 1;
	while (i < argc)
	{
		a = argv[i];
		if (!strcmp(a, "-h") || !strcmp(a, "--help"))
			opts->show_help = 1;
		else if (!strcmp(a, "-V") || !strcmp(a, "--version"))
			opts->show_version = 1;
		else if (!strcmp(a, "-r") || !strcmp(a, "--random"))
			opts->random_start = 1;
		else if (!strcmp(a, "-g") || !strcmp(a, "--grid"))
			opts->grid_start = 1;
		else if (!strcmp(a, "-f") || !strcmp(a, "--favorites"))
			opts->favorites_start = 1;
		else if (!strcmp(a, "-l") || !strcmp(a, "--list"))
			opts->list_and_exit = 1;
		else if (!strcmp(a, "-c") || !strcmp(a, "--collection"))
		{
			if (i + 1 >= argc)
			{
				snprintf(err, err_size, "%s requires a collection name", a);
				return (0);
			}
			opts->collection_name = argv[++i];
		}
		else if (!strcmp(a, "-p") || !strcmp(a, "--palette"))
		{
			if (i + 1 >= argc)
			{
				snprintf(err, err_size, "%s requires a palette name", a);
				return (0);
			}
			opts->palette_name = argv[++i];
		}
		else
		{
			snprintf(err, err_size, "unknown option '%s'", a);
			return (0);
		}
		i++;
	}
	return (1);
}

static void	print_list(const Collection *cols, int n)
{
	int	i;
	int	j;

	i = 0;
	while (i < n)
	{
		j = 0;
		while (j < cols[i].num_palettes)
		{
			printf("%s\t%s\n", cols[i].name, cols[i].palettes[j].name);
			j++;
		}
		i++;
	}
}

static int	streq_ci(const char *a, const char *b)
{
	while (*a && *b)
	{
		if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
			return (0);
		a++;
		b++;
	}
	return (*a == '\0' && *b == '\0');
}

static int	find_collection_ci(const Collection *cols, int n, const char *name)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (streq_ci(cols[i].name, name))
			return (i);
		i++;
	}
	return (-1);
}

static int	find_any_palette_ci(const Collection *cols, int n,
		const char *name, int *out_col, int *out_idx)
{
	int	i;
	int	j;

	i = 0;
	while (i < n)
	{
		j = 0;
		while (j < cols[i].num_palettes)
		{
			if (streq_ci(cols[i].palettes[j].name, name))
			{
				*out_col = i;
				*out_idx = j;
				return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

/* Applies -c/-p/-f/-r to pick the starting collection/palette. Order
** matters: -f and -c set a collection, -p then overrides with a specific
** palette (its own collection wins over -c if they disagree), and -r
** overrides everything last. Returns 0 with err set if a requested name
** doesn't exist. */
static int	apply_start_options(const CliOptions *opts,
		const Collection *cols, int n, int *cur_col, int *cur_idx,
		char *err, size_t err_size)
{
	int	idx;

	if (opts->favorites_start)
	{
		idx = find_collection_index(cols, n, "Favorites");
		if (idx < 0)
		{
			snprintf(err, err_size, "no favorites yet -- press 'f' in the"
				" browser to add some");
			return (0);
		}
		*cur_col = idx;
		*cur_idx = 0;
	}
	if (opts->collection_name)
	{
		idx = find_collection_ci(cols, n, opts->collection_name);
		if (idx < 0)
		{
			snprintf(err, err_size, "no collection named \"%s\"",
				opts->collection_name);
			return (0);
		}
		*cur_col = idx;
		*cur_idx = 0;
	}
	if (opts->palette_name)
	{
		if (!find_any_palette_ci(cols, n, opts->palette_name, cur_col,
				cur_idx))
		{
			snprintf(err, err_size, "no palette named \"%s\"",
				opts->palette_name);
			return (0);
		}
	}
	if (opts->random_start)
	{
		*cur_col = rand() % n;
		*cur_idx = rand() % cols[*cur_col].num_palettes;
	}
	return (1);
}

/* Builds the copy/paste text for one swatch: "#rrggbb" for RGB palettes,
** or the literal escape text (e.g. "\033[31m") for ANSI ones. */
static void	swatch_copy_text(const Palette *p, int idx, char *out, size_t size)
{
	RGB			c;
	const char	*code;
	size_t		i;
	size_t		j;

	if (p->type == PAL_RGB)
	{
		c = p->rgb_colors[idx];
		snprintf(out, size, "#%02x%02x%02x", c.r, c.g, c.b);
		return ;
	}
	code = p->ansi_codes[idx];
	i = 0;
	j = 0;
	while (code[i] && j + 4 < size)
	{
		if (code[i] == '\033')
		{
			out[j++] = '\\';
			out[j++] = '0';
			out[j++] = '3';
			out[j++] = '3';
		}
		else
			out[j++] = code[i];
		i++;
	}
	out[j] = '\0';
}

static int	istrstr(const char *hay, const char *needle)
{
	size_t	i;
	size_t	j;

	if (!*needle)
		return (1);
	i = 0;
	while (hay[i])
	{
		j = 0;
		while (hay[i + j] && needle[j] && tolower((unsigned char)hay[i + j])
			== tolower((unsigned char)needle[j]))
			j++;
		if (!needle[j])
			return (1);
		i++;
	}
	return (0);
}

static int	search_palettes(const Collection *cols, int n, const char *query,
		SearchMatch *out, int max)
{
	int	count;
	int	i;
	int	j;

	count = 0;
	i = 0;
	while (i < n && count < max)
	{
		j = 0;
		while (j < cols[i].num_palettes && count < max)
		{
			const Palette	*p = &cols[i].palettes[j];

			if (istrstr(p->name, query) || istrstr(p->mood_description, query))
			{
				out[count].col = i;
				out[count].idx = j;
				count++;
			}
			j++;
		}
		i++;
	}
	return (count);
}

/* Reads a line from stdin while raw mode (no ICANON/ECHO) is active,
** hand-echoing input and handling backspace. Plain Escape cancels
** (leaves out empty), as does a blank Enter. */
static void	read_line_raw(char *out, size_t size)
{
	int		ch;
	size_t	len;

	len = 0;
	out[0] = '\0';
	while (1)
	{
		ch = getchar();
		if (ch == EOF || ch == '\n' || ch == '\r')
			break ;
		if (ch == '\033')
		{
			len = 0;
			out[0] = '\0';
			break ;
		}
		if (ch == 127 || ch == 8)
		{
			if (len > 0)
			{
				len--;
				out[len] = '\0';
				printf("\b \b");
				fflush(stdout);
			}
			continue ;
		}
		if (len + 1 < size)
		{
			out[len++] = (char)ch;
			out[len] = '\0';
			putchar(ch);
			fflush(stdout);
		}
	}
}

/* Expands a leading "~" (or "~/...") into $HOME, in place. Leaves path
** untouched if it doesn't start with a bare "~" or HOME isn't set. */
static void	expand_tilde(char *path, size_t size)
{
	const char	*home;
	char		rest[512];

	if (path[0] != '~' || (path[1] != '/' && path[1] != '\0'))
		return ;
	home = getenv("HOME");
	if (!home)
		return ;
	snprintf(rest, sizeof(rest), "%s", path + 1);
	snprintf(path, size, "%s%s", home, rest);
}

/* Derives a default palette name from an image path: the filename without
** its directory or extension, e.g. "/home/x/Pictures/sunset.jpg" -> "sunset". */
static void	default_name_from_path(const char *path, char *out, size_t size)
{
	const char	*base;
	const char	*dot;
	size_t		len;

	base = strrchr(path, '/');
	base = base ? base + 1 : path;
	dot = strrchr(base, '.');
	if (dot && dot != base)
		len = (size_t)(dot - base);
	else
		len = strlen(base);
	if (len >= size)
		len = size - 1;
	memcpy(out, base, len);
	out[len] = '\0';
	if (out[0] == '\0')
		snprintf(out, size, "Imported Palette");
}

/* Prints 5 raw RGB colors using the same swatch/preview renderers used for
** built-in palettes, by wrapping them in a throwaway Palette. */
static void	preview_rgb_colors(const RGB colors[5])
{
	Palette	tmp;

	tmp.type = PAL_RGB;
	tmp.name = "";
	tmp.mood_description = "";
	memcpy(tmp.rgb_colors, colors, sizeof(tmp.rgb_colors));
	memset(tmp.ansi_codes, 0, sizeof(tmp.ansi_codes));
	memset(tmp.ansi_names, 0, sizeof(tmp.ansi_names));
	print_color_swatch(&tmp);
}

/* Interactively prompts for 5 hex colors, retrying on invalid input.
** A blank entry cancels. Returns 1 with colors filled in, or 0 on cancel. */
static int	prompt_five_colors(RGB colors[5])
{
	char	buf[16];
	int	i;

	i = 0;
	while (i < 5)
	{
		printf("Color %d/5 (hex, e.g. ff8800, blank cancels): ", i + 1);
		fflush(stdout);
		read_line_raw(buf, sizeof(buf));
		if (buf[0] == '\0')
			return (0);
		if (!huehaven_parse_hex(buf, &colors[i]))
		{
			printf("Invalid hex -- try again.\n");
			continue ;
		}
		printf("\033[48;2;%d;%d;%dm      \033[0m %s\n", colors[i].r,
			colors[i].g, colors[i].b, buf);
		i++;
	}
	return (1);
}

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

static void	draw_detail(const Collection *c, const Palette *p, int idx)
{
	printf("=== HueHaven Lookbook ===\n\n");
	printf("Collection: %s (%d/%d)\n", c->name, idx + 1, c->num_palettes);
	printf("Palette: %s%s\n", p->name, favorites_contains(p->name) ? " \xE2\x98\x85" : "");
	printf("Colors: ");
	print_color_swatch(p);
	printf("\n\033[3m\"Currently viewing: %s ~ %s\"\033[0m\n", p->name, p->mood_description);
	printf("\n");
	print_color_codes_preview(p);
	printf("\nControls: [\xE2\x86\x90\xE2\x86\x92\xE2\x86\x91\xE2\x86\x93] Navigate | "
		"[f] Favorite | [e] Export | [1-5] Copy | [?] Help | [q] Quit\n");
}

static void	draw_grid(const Collection *c, int current_palette_idx)
{
	int	i;

	printf("=== HueHaven Lookbook \xE2\x80\x94 Grid View ===\n\n");
	printf("Collection: %s (%d palettes)\n\n", c->name, c->num_palettes);
	i = 0;
	while (i < c->num_palettes)
	{
		const Palette	*gp = &c->palettes[i];

		printf("%s ", i == current_palette_idx ? "\xE2\x86\x92" : " ");
		print_color_swatch_compact(gp);
		printf("  %s%s\n", gp->name, favorites_contains(gp->name) ? " \xE2\x98\x85" : "");
		i++;
	}
	printf("\nControls: [\xE2\x86\x90\xE2\x86\x92\xE2\x86\x91\xE2\x86\x93] Navigate | "
		"[g] Detail view | [f] Favorite | [?] Help | [q] Quit\n");
}

static void	draw_help(void)
{
	printf("=== HueHaven Controls ===\n\n");
	printf("Navigation\n");
	printf("  \xE2\x86\x90 / \xE2\x86\x92          Switch collection\n");
	printf("  \xE2\x86\x91 / \xE2\x86\x93          Previous/next palette"
		" (or move the cursor, in grid view)\n");
	printf("  g                Toggle grid view\n");
	printf("  r                Jump to a random palette\n");
	printf("  /                Search palettes by name or mood text\n");
	printf("  n                Jump to the next search match\n");
	printf("\nPalette actions\n");
	printf("  f                Toggle favorite\n");
	printf("  1-5              Copy that swatch's color to the clipboard\n");
	printf("  e                Export the current palette to a file\n");
	printf("\nCustom palettes\n");
	printf("  c                Create a new custom palette\n");
	printf("  i                Import a palette from an image\n");
	printf("\nOther\n");
	printf("  ?                Show this help screen\n");
	printf("  q                Quit (terminal settings are restored)\n");
	printf("\nCommand-line flags: run `huehaven --help` outside the browser.\n");
	printf("\nPress any key to go back...\n");
}

int	main(int argc, char **argv)
{
	int				current_collection = 0;
	int				current_palette_idx = 0;
	struct termios	orig_termios;
	int				ch;
	int				seq1;
	int				seq2;
	Collection		*base;
	int				num_base;
	Collection		*fav_collection = NULL;
	Collection		*all_collections = NULL;
	int				total_collections = 0;
	char			saved_collection[128];
	char			saved_palette[128];
	int				grid_mode = 0;
	char			status_msg[1088] = "";
	SearchMatch		search_matches[MAX_SEARCH_MATCHES];
	int				num_search_matches = 0;
	int				search_match_pos = 0;
	CliOptions		opts;
	char			cli_err[256];

	if (!parse_args(argc, argv, &opts, cli_err, sizeof(cli_err)))
	{
		fprintf(stderr, "huehaven: %s\n", cli_err);
		fprintf(stderr, "Try '%s --help' for usage.\n", argv[0]);
		return (1);
	}
	if (opts.show_help)
	{
		print_usage(argv[0]);
		return (0);
	}
	if (opts.show_version)
	{
		printf("huehaven %s\n", HUEHAVEN_VERSION);
		return (0);
	}
	srand(time(NULL));
	load_base_collections(&base, &num_base);
	favorites_load();
	refresh_collections(base, num_base, &all_collections, &total_collections,
		&fav_collection);
	if (opts.list_and_exit)
	{
		print_list(all_collections, total_collections);
		return (0);
	}
	if (!apply_start_options(&opts, all_collections, total_collections,
			&current_collection, &current_palette_idx, cli_err,
			sizeof(cli_err)))
	{
		fprintf(stderr, "huehaven: %s\n", cli_err);
		return (1);
	}
	grid_mode = opts.grid_start;
	if (isatty(STDIN_FILENO))
		enable_raw_mode(&orig_termios);
	while (1)
	{
		const Collection	*c = &all_collections[current_collection];
		const Palette		*p = &c->palettes[current_palette_idx];

		printf("\033[2J\033[H");
		if (grid_mode)
			draw_grid(c, current_palette_idx);
		else
			draw_detail(c, p, current_palette_idx);
		if (status_msg[0])
		{
			printf("\n%s\n", status_msg);
			status_msg[0] = '\0';
		}
		ch = getchar();
		if (ch == EOF)
			break ;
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
					if (current_collection >= total_collections)
						current_collection = 0;
					current_palette_idx = 0;
				}
				else if (seq2 == 'D')
				{
					current_collection--;
					if (current_collection < 0)
						current_collection = total_collections - 1;
					current_palette_idx = 0;
				}
			}
		}
		else if (ch == 'f' || ch == 'F')
		{
			strncpy(saved_collection, c->name, sizeof(saved_collection) - 1);
			saved_collection[sizeof(saved_collection) - 1] = '\0';
			strncpy(saved_palette, p->name, sizeof(saved_palette) - 1);
			saved_palette[sizeof(saved_palette) - 1] = '\0';
			favorites_toggle(p->name);
			refresh_collections(base, num_base, &all_collections,
				&total_collections, &fav_collection);
			current_collection = find_collection_index(all_collections,
					total_collections, saved_collection);
			if (current_collection < 0)
				current_collection = 0;
			current_palette_idx = find_palette_index(
					&all_collections[current_collection], saved_palette);
			if (current_palette_idx < 0)
				current_palette_idx = 0;
		}
		else if (ch == 'e' || ch == 'E')
		{
			int				fmt_ch;
			char			out_path[1024];
			int				ok;
			int				has_fmt;
			ExportFormat	fmt;

			printf("\nExport as: [s] Shell  [c] CSS  [g] GIMP .gpl  [l] Hex list"
				"  [any other key to cancel]\n");
			fflush(stdout);
			fmt_ch = getchar();
			has_fmt = 1;
			if (fmt_ch == 's' || fmt_ch == 'S')
				fmt = EXPORT_SHELL;
			else if (fmt_ch == 'c' || fmt_ch == 'C')
				fmt = EXPORT_CSS;
			else if (fmt_ch == 'g' || fmt_ch == 'G')
				fmt = EXPORT_GPL;
			else if (fmt_ch == 'l' || fmt_ch == 'L')
				fmt = EXPORT_HEXLIST;
			else
				has_fmt = 0;
			if (has_fmt)
			{
				ok = export_palette(p, fmt, out_path, sizeof(out_path));
				if (ok)
					snprintf(status_msg, sizeof(status_msg), "Exported to %s", out_path);
				else
					snprintf(status_msg, sizeof(status_msg),
						"That format needs an RGB palette.");
			}
			else
				snprintf(status_msg, sizeof(status_msg), "Export cancelled.");
		}
		else if (ch >= '1' && ch <= '5')
		{
			char	text[64];
			int		idx;

			idx = ch - '1';
			swatch_copy_text(p, idx, text, sizeof(text));
			if (clipboard_copy(text))
				snprintf(status_msg, sizeof(status_msg),
					"Copied %s to clipboard!", text);
			else
				snprintf(status_msg, sizeof(status_msg),
					"Copied %s (no clipboard tool found -- install xclip/wl-copy/xsel)",
					text);
		}
		else if (ch == 'g' || ch == 'G')
			grid_mode = !grid_mode;
		else if (ch == 'c' || ch == 'C')
		{
			char	name[128];
			char	mood[256];
			RGB		colors[5];
			char	err[256];

			printf("\n=== New Custom Palette (blank cancels) ===\n");
			printf("Name: ");
			fflush(stdout);
			read_line_raw(name, sizeof(name));
			if (name[0] == '\0')
				snprintf(status_msg, sizeof(status_msg), "Cancelled.");
			else
			{
				printf("Mood: ");
				fflush(stdout);
				read_line_raw(mood, sizeof(mood));
				if (mood[0] == '\0')
					snprintf(mood, sizeof(mood), "A custom palette.");
				if (!prompt_five_colors(colors))
					snprintf(status_msg, sizeof(status_msg), "Cancelled.");
				else if (!save_custom_palette(name, mood, colors, err,
						sizeof(err)))
					snprintf(status_msg, sizeof(status_msg),
						"Save failed: %s", err);
				else
				{
					free_base_collections(base, num_base);
					load_base_collections(&base, &num_base);
					refresh_collections(base, num_base, &all_collections,
						&total_collections, &fav_collection);
					jump_to_custom_tail(all_collections, total_collections,
						&current_collection, &current_palette_idx);
					snprintf(status_msg, sizeof(status_msg),
						"Saved \"%s\" to palettes.conf", name);
				}
			}
		}
		else if (ch == 'i' || ch == 'I')
		{
			char	path[512];
			char	name[128];
			char	mood[256];
			char	input[256];
			RGB		colors[5];
			char	err[256];

			printf("\n=== Import Palette From Image (blank cancels) ===\n");
			printf("Image path: ");
			fflush(stdout);
			read_line_raw(path, sizeof(path));
			expand_tilde(path, sizeof(path));
			if (path[0] == '\0')
				snprintf(status_msg, sizeof(status_msg), "Cancelled.");
			else if (!image_extract_palette(path, colors, err, sizeof(err)))
				snprintf(status_msg, sizeof(status_msg),
					"Import failed: %s", err);
			else
			{
				printf("\nExtracted colors:\nColors: ");
				preview_rgb_colors(colors);
				default_name_from_path(path, name, sizeof(name));
				printf("\nName [%s]: ", name);
				fflush(stdout);
				read_line_raw(input, sizeof(input));
				if (input[0] != '\0')
				{
					strncpy(name, input, sizeof(name) - 1);
					name[sizeof(name) - 1] = '\0';
				}
				snprintf(mood, sizeof(mood), "Extracted from %.200s.", path);
				printf("Mood [%s]: ", mood);
				fflush(stdout);
				read_line_raw(input, sizeof(input));
				if (input[0] != '\0')
				{
					strncpy(mood, input, sizeof(mood) - 1);
					mood[sizeof(mood) - 1] = '\0';
				}
				if (!save_custom_palette(name, mood, colors, err,
						sizeof(err)))
					snprintf(status_msg, sizeof(status_msg),
						"Save failed: %s", err);
				else
				{
					free_base_collections(base, num_base);
					load_base_collections(&base, &num_base);
					refresh_collections(base, num_base, &all_collections,
						&total_collections, &fav_collection);
					jump_to_custom_tail(all_collections, total_collections,
						&current_collection, &current_palette_idx);
					snprintf(status_msg, sizeof(status_msg),
						"Imported \"%s\" from %s", name, path);
				}
			}
		}
		else if (ch == '/')
		{
			char	query[128];

			printf("\nSearch: ");
			fflush(stdout);
			read_line_raw(query, sizeof(query));
			if (query[0] == '\0')
			{
				num_search_matches = 0;
				snprintf(status_msg, sizeof(status_msg), "Search cancelled.");
			}
			else
			{
				num_search_matches = search_palettes(all_collections,
						total_collections, query, search_matches,
						MAX_SEARCH_MATCHES);
				if (num_search_matches == 0)
					snprintf(status_msg, sizeof(status_msg),
						"No matches for \"%s\".", query);
				else
				{
					search_match_pos = 0;
					current_collection = search_matches[0].col;
					current_palette_idx = search_matches[0].idx;
					if (num_search_matches == 1)
						snprintf(status_msg, sizeof(status_msg),
							"Found 1 match for \"%s\".", query);
					else
						snprintf(status_msg, sizeof(status_msg),
							"Match 1/%d for \"%s\" -- press n for next.",
							num_search_matches, query);
				}
			}
		}
		else if (ch == 'n' || ch == 'N')
		{
			if (num_search_matches > 1)
			{
				search_match_pos = (search_match_pos + 1) % num_search_matches;
				current_collection = search_matches[search_match_pos].col;
				current_palette_idx = search_matches[search_match_pos].idx;
				snprintf(status_msg, sizeof(status_msg), "Match %d/%d",
					search_match_pos + 1, num_search_matches);
			}
			else if (num_search_matches == 1)
				snprintf(status_msg, sizeof(status_msg), "Only one match.");
			else
				snprintf(status_msg, sizeof(status_msg),
					"No active search. Press / to search.");
		}
		else if (ch == 'r' || ch == 'R')
		{
			current_collection = rand() % total_collections;
			current_palette_idx = rand()
				% all_collections[current_collection].num_palettes;
		}
		else if (ch == '?')
		{
			int	help_ch;

			printf("\033[2J\033[H");
			draw_help();
			fflush(stdout);
			help_ch = getchar();
			if (help_ch == EOF)
				break ;
		}
		else if (ch == 'q' || ch == 'Q')
			break ;
	}
	if (isatty(STDIN_FILENO))
		disable_raw_mode(&orig_termios);
	printf("Goodbye!\n");
	return (0);
}
