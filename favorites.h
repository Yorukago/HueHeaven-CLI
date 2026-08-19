#ifndef FAVORITES_H
# define FAVORITES_H

/*
** Favorites are tracked by palette name and persisted to
** $XDG_CONFIG_HOME/huehaven/favorites (or ~/.config/huehaven/favorites),
** one name per line.
*/
void	favorites_load(void);
int		favorites_contains(const char *name);
void	favorites_toggle(const char *name);

#endif
