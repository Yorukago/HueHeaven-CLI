#if defined(__GNUC__) || defined(__clang__)
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
# pragma GCC diagnostic ignored "-Wsign-compare"
# pragma GCC diagnostic ignored "-Wunused-parameter"
#endif
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_ONLY_BMP
#define STBI_ONLY_GIF
#define STBI_ONLY_TGA
#define STBI_NO_STDIO
#include "stb_image.h"
#if defined(__GNUC__) || defined(__clang__)
# pragma GCC diagnostic pop
#endif

#include "image.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KMEANS_K 5
#define KMEANS_ITERS 12
#define MAX_SAMPLE_PIXELS 60000

typedef struct
{
	long	r;
	long	g;
	long	b;
	long	count;
}	Accum;

static long	color_dist2(RGB a, RGB b)
{
	long	dr;
	long	dg;
	long	db;

	dr = (long)a.r - b.r;
	dg = (long)a.g - b.g;
	db = (long)a.b - b.b;
	return (dr * dr + dg * dg + db * db);
}

static RGB	pixel_at(const unsigned char *data, int i)
{
	RGB	px;

	px.r = data[i * 3 + 0];
	px.g = data[i * 3 + 1];
	px.b = data[i * 3 + 2];
	return (px);
}

static long	nearest_centroid_dist2(RGB px, const RGB *centroids, int num)
{
	long	best;
	long	d;
	int		k;

	best = color_dist2(px, centroids[0]);
	k = 1;
	while (k < num)
	{
		d = color_dist2(px, centroids[k]);
		if (d < best)
			best = d;
		k++;
	}
	return (best);
}

/* k-means++ seeding: each new centroid is picked with probability
** proportional to its squared distance from the nearest existing one.
** Plain evenly-spaced seeding degenerates into duplicate clusters on
** images with large flat color blocks -- common for wallpapers. */
static void	kmeans_pp_seed(const unsigned char *data, int npixels,
		int stride, RGB centroids[KMEANS_K])
{
	int		i;
	int		k;
	int		chosen;
	double	total;
	double	target;
	double	acc;

	centroids[0] = pixel_at(data, rand() % npixels);
	k = 1;
	while (k < KMEANS_K)
	{
		total = 0.0;
		i = 0;
		while (i < npixels)
		{
			total += (double)nearest_centroid_dist2(pixel_at(data, i),
					centroids, k);
			i += stride;
		}
		chosen = 0;
		if (total > 0.0)
		{
			target = ((double)rand() / ((double)RAND_MAX + 1.0)) * total;
			acc = 0.0;
			i = 0;
			while (i < npixels)
			{
				acc += (double)nearest_centroid_dist2(pixel_at(data, i),
						centroids, k);
				chosen = i;
				if (acc >= target)
					break ;
				i += stride;
			}
		}
		else
			chosen = rand() % npixels;
		centroids[k] = pixel_at(data, chosen);
		k++;
	}
}

static void	kmeans5(const unsigned char *data, int npixels, int stride,
		RGB centroids[KMEANS_K])
{
	int		i;
	int		iter;
	int		k;
	int		best;
	long	dist;
	long	bestd;
	Accum	acc[KMEANS_K];
	RGB		px;

	kmeans_pp_seed(data, npixels, stride, centroids);
	iter = 0;
	while (iter < KMEANS_ITERS)
	{
		memset(acc, 0, sizeof(acc));
		i = 0;
		while (i < npixels)
		{
			px.r = data[i * 3 + 0];
			px.g = data[i * 3 + 1];
			px.b = data[i * 3 + 2];
			best = 0;
			bestd = color_dist2(px, centroids[0]);
			k = 1;
			while (k < KMEANS_K)
			{
				dist = color_dist2(px, centroids[k]);
				if (dist < bestd)
				{
					bestd = dist;
					best = k;
				}
				k++;
			}
			acc[best].r += px.r;
			acc[best].g += px.g;
			acc[best].b += px.b;
			acc[best].count++;
			i += stride;
		}
		k = 0;
		while (k < KMEANS_K)
		{
			if (acc[k].count > 0)
			{
				centroids[k].r = (uint8_t)(acc[k].r / acc[k].count);
				centroids[k].g = (uint8_t)(acc[k].g / acc[k].count);
				centroids[k].b = (uint8_t)(acc[k].b / acc[k].count);
			}
			k++;
		}
		iter++;
	}
}

static long	luminance(RGB c)
{
	return (2126L * c.r + 7152L * c.g + 722L * c.b);
}

static void	sort_by_luminance(RGB colors[KMEANS_K])
{
	int	i;
	int	j;
	RGB	tmp;

	i = 1;
	while (i < KMEANS_K)
	{
		tmp = colors[i];
		j = i - 1;
		while (j >= 0 && luminance(colors[j]) > luminance(tmp))
		{
			colors[j + 1] = colors[j];
			j--;
		}
		colors[j + 1] = tmp;
		i++;
	}
}

static unsigned char	*read_file(const char *path, size_t *out_size)
{
	FILE			*fp;
	unsigned char	*buf;
	long			size;

	fp = fopen(path, "rb");
	if (!fp)
		return (NULL);
	fseek(fp, 0, SEEK_END);
	size = ftell(fp);
	if (size <= 0)
	{
		fclose(fp);
		return (NULL);
	}
	fseek(fp, 0, SEEK_SET);
	buf = malloc((size_t)size);
	if (!buf || fread(buf, 1, (size_t)size, fp) != (size_t)size)
	{
		free(buf);
		fclose(fp);
		return (NULL);
	}
	fclose(fp);
	*out_size = (size_t)size;
	return (buf);
}

int	image_extract_palette(const char *path, RGB out[5], char *err,
		size_t err_size)
{
	unsigned char	*file_data;
	unsigned char	*pixels;
	size_t			file_size;
	int				w;
	int				h;
	int				channels;
	int				npixels;
	int				stride;

	file_data = read_file(path, &file_size);
	if (!file_data)
	{
		snprintf(err, err_size, "Could not read file: %s", path);
		return (0);
	}
	pixels = stbi_load_from_memory(file_data, (int)file_size, &w, &h,
			&channels, 3);
	free(file_data);
	if (!pixels)
	{
		snprintf(err, err_size, "Could not decode image: %s",
			stbi_failure_reason());
		return (0);
	}
	npixels = w * h;
	stride = npixels / MAX_SAMPLE_PIXELS;
	if (stride < 1)
		stride = 1;
	kmeans5(pixels, npixels, stride, out);
	stbi_image_free(pixels);
	sort_by_luminance(out);
	return (1);
}
