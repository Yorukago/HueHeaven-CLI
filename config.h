#ifndef CONFIG_H
# define CONFIG_H

# include "huehaven.h"
# include <stddef.h>

/*
** Loads user palettes from $XDG_CONFIG_HOME/huehaven/palettes.conf
** (or ~/.config/huehaven/palettes.conf). Returns a malloc'd Collection
** named "Custom" on success, or NULL if the file is missing or contains
** no valid palette lines.
*/
Collection	*load_custom_collection(void);

/*
** Resolves $XDG_CONFIG_HOME/huehaven/<filename> (falling back to
** ~/.config/huehaven/<filename>) into out. Returns 0 if neither
** XDG_CONFIG_HOME nor HOME is set.
*/
int			huehaven_config_path(const char *filename, char *out, size_t size);

/*
** Creates ~/.config/huehaven/ (and, if subdir is non-empty,
** ~/.config/huehaven/<subdir>/ too). Safe to call every time before a
** write; pre-existing directories are left alone.
*/
int			huehaven_ensure_dir(const char *subdir);

/*
** Parses a "RRGGBB" or "#RRGGBB" token (surrounding whitespace allowed)
** into out. token is trimmed in place. Returns 1 on success, 0 if it
** isn't a valid 6-digit hex color.
*/
int			huehaven_parse_hex(char *token, RGB *out);

/*
** Appends one palette to $XDG_CONFIG_HOME/huehaven/palettes.conf (creating
** the directory/file as needed) so it shows up in the "Custom" collection
** on next load. name/mood may not contain '|' or a newline. Returns 1 on
** success; on failure returns 0 and writes a message into err.
*/
int			save_custom_palette(const char *name, const char *mood,
				const RGB colors[5], char *err, size_t err_size);

#endif
