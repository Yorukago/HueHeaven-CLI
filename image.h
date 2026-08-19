#ifndef IMAGE_H
# define IMAGE_H

# include "huehaven.h"
# include <stddef.h>

/*
** Loads the image at path (PNG/JPEG/BMP/GIF/TGA via stb_image) and
** extracts 5 representative colors by k-means clustering in RGB space,
** ordered darkest to lightest. Returns 1 on success and fills out;
** on failure returns 0 and writes a message into err.
*/
int	image_extract_palette(const char *path, RGB out[5], char *err, size_t err_size);

#endif
