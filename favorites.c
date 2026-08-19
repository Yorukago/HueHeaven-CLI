#define _POSIX_C_SOURCE 200809L

#include "favorites.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FAVORITES_INITIAL_CAP 8

static char	**names = NULL;
static int	count = 0;
static int	capacity = 0;
static int	loaded = 0;

static void	ensure_capacity(void)
{
	if (count < capacity)
		return ;
	capacity = capacity ? capacity * 2 : FAVORITES_INITIAL_CAP;
	names = realloc(names, sizeof(char *) * capacity);
}

static void	save(void)
{
	char	path[1024];
	FILE	*fp;
	int		i;

	if (!huehaven_config_path("favorites", path, sizeof(path)))
		return ;
	huehaven_ensure_dir("");
	fp = fopen(path, "w");
	if (!fp)
		return ;
	i = 0;
	while (i < count)
	{
		fprintf(fp, "%s\n", names[i]);
		i++;
	}
	fclose(fp);
}

void	favorites_load(void)
{
	char	path[1024];
	FILE	*fp;
	char	line[256];

	if (loaded)
		return ;
	loaded = 1;
	if (!huehaven_config_path("favorites", path, sizeof(path)))
		return ;
	fp = fopen(path, "r");
	if (!fp)
		return ;
	while (fgets(line, sizeof(line), fp))
	{
		line[strcspn(line, "\r\n")] = '\0';
		if (line[0] == '\0')
			continue ;
		ensure_capacity();
		names[count++] = strdup(line);
	}
	fclose(fp);
}

int	favorites_contains(const char *name)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (strcmp(names[i], name) == 0)
			return (1);
		i++;
	}
	return (0);
}

void	favorites_toggle(const char *name)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (strcmp(names[i], name) == 0)
		{
			free(names[i]);
			while (i < count - 1)
			{
				names[i] = names[i + 1];
				i++;
			}
			count--;
			save();
			return ;
		}
		i++;
	}
	ensure_capacity();
	names[count++] = strdup(name);
	save();
}
