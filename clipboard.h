#ifndef CLIPBOARD_H
# define CLIPBOARD_H

/*
** Copies text to the system clipboard by shelling out to whichever of
** wl-copy / xclip / xsel / pbcopy is available. Returns 1 on success,
** 0 if no supported clipboard tool was found.
*/
int	clipboard_copy(const char *text);

#endif
