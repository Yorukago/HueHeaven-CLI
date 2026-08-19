#define _POSIX_C_SOURCE 200809L

#include "clipboard.h"
#include <stdio.h>
#include <stdlib.h>

static int	tool_available(const char *cmd)
{
	char	check[256];

	snprintf(check, sizeof(check), "command -v %s >/dev/null 2>&1", cmd);
	return (system(check) == 0);
}

int	clipboard_copy(const char *text)
{
	const char	*cmd;
	FILE		*pipe;

	if (tool_available("wl-copy"))
		cmd = "wl-copy";
	else if (tool_available("xclip"))
		cmd = "xclip -selection clipboard";
	else if (tool_available("xsel"))
		cmd = "xsel --clipboard --input";
	else if (tool_available("pbcopy"))
		cmd = "pbcopy";
	else
		return (0);
	pipe = popen(cmd, "w");
	if (!pipe)
		return (0);
	fputs(text, pipe);
	pclose(pipe);
	return (1);
}
