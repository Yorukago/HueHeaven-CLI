#ifndef EXPORT_H
# define EXPORT_H

# include "huehaven.h"
# include <stddef.h>

typedef enum
{
	EXPORT_SHELL,
	EXPORT_CSS,
	EXPORT_GPL,
	EXPORT_HEXLIST
}	ExportFormat;

/*
** Writes the palette to ~/.config/huehaven/exports/<slug>.<ext> in the
** given format and writes the full path into out_path (must be at
** least 1024 bytes). Returns 1 on success, 0 on failure — including
** an unsupported format/palette-type combo, e.g. CSS export of a
** PAL_ANSI palette (CSS/GPL/hex-list only make sense for PAL_RGB).
*/
int	export_palette(const Palette *p, ExportFormat fmt, char *out_path,
		size_t out_size);

#endif
