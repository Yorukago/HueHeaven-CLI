#define _POSIX_C_SOURCE 200809L

#include "export.h"
#include "config.h"
#include <stdio.h>
#include <string.h>

static void	slugify(const char *name, char *out, size_t size)
{
	size_t	i;
	size_t	j;
	char	c;

	i = 0;
	j = 0;
	while (name[i] && j + 1 < size)
	{
		c = name[i];
		if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))
			out[j++] = c;
		else if (c >= 'A' && c <= 'Z')
			out[j++] = c + 32;
		else if (j > 0 && out[j - 1] != '_')
			out[j++] = '_';
		i++;
	}
	while (j > 0 && out[j - 1] == '_')
		j--;
	out[j] = '\0';
	if (j == 0)
	{
		out[0] = 'p';
		out[1] = '\0';
	}
}

/* Renders a raw ESC byte back to the literal text "\033" so exported
** files contain readable, shell/CSS-safe source instead of control bytes. */
static void	write_literal_code(FILE *fp, const char *code)
{
	int	i;

	i = 0;
	while (code[i])
	{
		if (code[i] == '\033')
			fputs("\\033", fp);
		else
			fputc(code[i], fp);
		i++;
	}
}

static void	write_shell(FILE *fp, const Palette *p)
{
	int		i;
	char	ansi[32];
	RGB		c;

	fputs("#!/usr/bin/env sh\n", fp);
	fprintf(fp, "# HueHaven export -- %s\n", p->name);
	fprintf(fp, "# %s\n\n", p->mood_description);
	i = 0;
	while (i < 5)
	{
		if (p->type == PAL_RGB)
		{
			c = p->rgb_colors[i];
			fprintf(fp, "export SWATCH_%d_HEX=\"#%02x%02x%02x\"\n",
				i + 1, c.r, c.g, c.b);
			snprintf(ansi, sizeof(ansi), "\033[38;2;%d;%d;%dm", c.r, c.g, c.b);
			fprintf(fp, "export SWATCH_%d_ANSI=\"", i + 1);
			write_literal_code(fp, ansi);
			fputs("\"\n", fp);
		}
		else
		{
			fprintf(fp, "export SWATCH_%d_NAME=\"%s\"\n", i + 1,
				p->ansi_names[i]);
			fprintf(fp, "export SWATCH_%d_ANSI=\"", i + 1);
			write_literal_code(fp, p->ansi_codes[i]);
			fputs("\"\n", fp);
		}
		i++;
	}
}

static int	write_css(FILE *fp, const Palette *p)
{
	int	i;
	RGB	c;

	if (p->type != PAL_RGB)
		return (0);
	fprintf(fp, "/* HueHaven export -- %s */\n", p->name);
	fprintf(fp, "/* %s */\n", p->mood_description);
	fputs(":root {\n", fp);
	i = 0;
	while (i < 5)
	{
		c = p->rgb_colors[i];
		fprintf(fp, "  --swatch-%d: #%02x%02x%02x;\n", i + 1, c.r, c.g, c.b);
		i++;
	}
	fputs("}\n", fp);
	return (1);
}

static int	write_gpl(FILE *fp, const Palette *p)
{
	int	i;
	RGB	c;

	if (p->type != PAL_RGB)
		return (0);
	fputs("GIMP Palette\n", fp);
	fprintf(fp, "Name: %s\n", p->name);
	fputs("Columns: 5\n#\n", fp);
	i = 0;
	while (i < 5)
	{
		c = p->rgb_colors[i];
		fprintf(fp, "%3d %3d %3d\tSwatch %d\n", c.r, c.g, c.b, i + 1);
		i++;
	}
	return (1);
}

static int	write_hexlist(FILE *fp, const Palette *p)
{
	int	i;
	RGB	c;

	if (p->type != PAL_RGB)
		return (0);
	i = 0;
	while (i < 5)
	{
		c = p->rgb_colors[i];
		fprintf(fp, "#%02x%02x%02x\n", c.r, c.g, c.b);
		i++;
	}
	return (1);
}

static const char	*extension_for(ExportFormat fmt)
{
	if (fmt == EXPORT_SHELL)
		return ("sh");
	if (fmt == EXPORT_CSS)
		return ("css");
	if (fmt == EXPORT_GPL)
		return ("gpl");
	return ("hex");
}

int	export_palette(const Palette *p, ExportFormat fmt, char *out_path,
		size_t out_size)
{
	char	slug[128];
	char	rel[256];
	FILE	*fp;
	int		ok;

	slugify(p->name, slug, sizeof(slug));
	huehaven_ensure_dir("exports");
	snprintf(rel, sizeof(rel), "exports/%s.%s", slug, extension_for(fmt));
	if (!huehaven_config_path(rel, out_path, out_size))
		return (0);
	fp = fopen(out_path, "w");
	if (!fp)
		return (0);
	ok = 1;
	if (fmt == EXPORT_SHELL)
		write_shell(fp, p);
	else if (fmt == EXPORT_CSS)
		ok = write_css(fp, p);
	else if (fmt == EXPORT_GPL)
		ok = write_gpl(fp, p);
	else
		ok = write_hexlist(fp, p);
	fclose(fp);
	if (!ok)
		remove(out_path);
	return (ok);
}
