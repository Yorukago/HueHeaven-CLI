# Bash completion for huehaven.
#
# Install by sourcing this file (e.g. from ~/.bashrc):
#   source /path/to/completions/huehaven.bash
# or by dropping it into your bash-completion directory, e.g.:
#   ~/.local/share/bash-completion/completions/huehaven

_huehaven_collections()
{
	command -v huehaven >/dev/null 2>&1 || return
	huehaven --list 2>/dev/null | cut -f1 | sort -u
}

_huehaven_palettes()
{
	command -v huehaven >/dev/null 2>&1 || return
	huehaven --list 2>/dev/null | cut -f2 | sort -u
}

# Manual prefix match instead of `compgen -W`: collection/palette names can
# contain spaces and apostrophes (e.g. "Dracula's Bride"), and compgen -W
# re-tokenizes its wordlist with shell quoting rules, so a single stray
# apostrophe anywhere in the list silently breaks matching for everything.
_huehaven_filter()
{
	local cur="$1" line

	while IFS= read -r line; do
		[[ -n "$line" && "$line" == "$cur"* ]] && COMPREPLY+=("$line")
	done <<< "$2"
}

_huehaven()
{
	local cur prev opts

	cur="${COMP_WORDS[COMP_CWORD]}"
	prev="${COMP_WORDS[COMP_CWORD - 1]}"
	COMPREPLY=()

	case "$prev" in
		-c|--collection)
			_huehaven_filter "$cur" "$(_huehaven_collections)"
			return 0
			;;
		-p|--palette)
			_huehaven_filter "$cur" "$(_huehaven_palettes)"
			return 0
			;;
	esac

	opts="-h --help -V --version -r --random -g --grid -f --favorites -l --list -c --collection -p --palette"
	COMPREPLY=($(compgen -W "$opts" -- "$cur"))
}

complete -F _huehaven huehaven
