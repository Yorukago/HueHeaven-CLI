#define _POSIX_C_SOURCE 200809L

#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define CONFIG_MAX_LINE 512
#define CONFIG_INITIAL_CAP 8

int	huehaven_config_path(const char *filename, char *out, size_t size)
{
	const char	*xdg;
	const char	*home;

	xdg = getenv("XDG_CONFIG_HOME");
	if (xdg && *xdg)
	{
		snprintf(out, size, "%s/huehaven/%s", xdg, filename);
		return (1);
	}
	home = getenv("HOME");
	if (!home)
		return (0);
	snprintf(out, size, "%s/.config/huehaven/%s", home, filename);
	return (1);
}

int	huehaven_ensure_dir(const char *subdir)
{
	char	base[1024];
	char	full[1024];

	if (!huehaven_config_path("", base, sizeof(base)))
		return (0);
	mkdir(base, 0755);
	if (subdir && *subdir)
	{
		snprintf(full, sizeof(full), "%s%s", base, subdir);
		mkdir(full, 0755);
	}
	return (1);
}

static char	*dup_trimmed(char *s)
{
	char	*end;

	while (*s == ' ' || *s == '\t')
		s++;
	end = s + strlen(s) - 1;
	while (end >= s && (*end == ' ' || *end == '\t'))
		*end-- = '\0';
	return (strdup(s));
}

int	huehaven_parse_hex(char *token, RGB *out)
{
	char	*end;
	long	value;

	while (*token == ' ' || *token == '\t')
		token++;
	end = token + strlen(token) - 1;
	while (end >= token && (*end == ' ' || *end == '\t'))
		*end-- = '\0';
	if (token[0] == '#')
		token++;
	if (strlen(token) != 6)
		return (0);
	value = strtol(token, &end, 16);
	if (*end != '\0')
		return (0);
	out->r = (value >> 16) & 0xFF;
	out->g = (value >> 8) & 0xFF;
	out->b = value & 0xFF;
	return (1);
}

static int	parse_colors(char *field, RGB colors[5])
{
	char	*saveptr;
	char	*tok;
	int		count;

	count = 0;
	tok = strtok_r(field, ",", &saveptr);
	while (tok && count < 5)
	{
		if (!huehaven_parse_hex(tok, &colors[count]))
			return (-1);
		count++;
		tok = strtok_r(NULL, ",", &saveptr);
	}
	if (tok != NULL)
		return (-1);
	return (count);
}

static int	parse_line(char *line, Palette *out)
{
	char	*saveptr;
	char	*name_f;
	char	*mood_f;
	char	*colors_f;

	name_f = strtok_r(line, "|", &saveptr);
	mood_f = strtok_r(NULL, "|", &saveptr);
	colors_f = strtok_r(NULL, "|", &saveptr);
	if (!name_f || !mood_f || !colors_f)
		return (0);
	if (parse_colors(colors_f, out->rgb_colors) != 5)
		return (0);
	out->type = PAL_RGB;
	out->name = dup_trimmed(name_f);
	out->mood_description = dup_trimmed(mood_f);
	memset(out->ansi_codes, 0, sizeof(out->ansi_codes));
	memset(out->ansi_names, 0, sizeof(out->ansi_names));
	return (1);
}

static char	*skip_blank_or_comment(char *line)
{
	while (*line == ' ' || *line == '\t')
		line++;
	if (*line == '\0' || *line == '#')
		return (NULL);
	return (line);
}

Collection	*load_custom_collection(void)
{
	char		path[1024];
	FILE		*fp;
	char		line[CONFIG_MAX_LINE];
	Palette		*palettes;
	int			capacity;
	int			count;
	int			lineno;
	char		*trimmed;
	Collection	*col;

	if (!huehaven_config_path("palettes.conf", path, sizeof(path)))
		return (NULL);
	fp = fopen(path, "r");
	if (!fp)
		return (NULL);
	capacity = CONFIG_INITIAL_CAP;
	palettes = malloc(sizeof(Palette) * capacity);
	count = 0;
	lineno = 0;
	while (fgets(line, sizeof(line), fp))
	{
		lineno++;
		line[strcspn(line, "\r\n")] = '\0';
		trimmed = skip_blank_or_comment(line);
		if (!trimmed)
			continue;
		if (count >= capacity)
		{
			capacity *= 2;
			palettes = realloc(palettes, sizeof(Palette) * capacity);
		}
		if (!parse_line(trimmed, &palettes[count]))
			fprintf(stderr, "huehaven: skipping malformed line %d in %s\n",
				lineno, path);
		else
			count++;
	}
	fclose(fp);
	if (count == 0)
	{
		free(palettes);
		return (NULL);
	}
	col = malloc(sizeof(Collection));
	col->name = "Custom";
	col->palettes = palettes;
	col->num_palettes = count;
	return (col);
}

int	save_custom_palette(const char *name, const char *mood,
		const RGB colors[5], char *err, size_t err_size)
{
	char	path[1024];
	FILE	*fp;
	int		i;

	if (strchr(name, '|') || strchr(mood, '|')
		|| strchr(name, '\n') || strchr(mood, '\n'))
	{
		snprintf(err, err_size, "Name/mood can't contain '|' or a newline.");
		return (0);
	}
	if (!huehaven_config_path("palettes.conf", path, sizeof(path)))
	{
		snprintf(err, err_size, "Could not resolve config path"
			" (set HOME or XDG_CONFIG_HOME).");
		return (0);
	}
	huehaven_ensure_dir("");
	fp = fopen(path, "a");
	if (!fp)
	{
		snprintf(err, err_size, "Could not open %s for writing.", path);
		return (0);
	}
	fprintf(fp, "%s|%s|", name, mood);
	i = 0;
	while (i < 5)
	{
		fprintf(fp, "%02x%02x%02x%s", colors[i].r, colors[i].g, colors[i].b,
			i < 4 ? "," : "");
		i++;
	}
	fprintf(fp, "\n");
	fclose(fp);
	return (1);
}
