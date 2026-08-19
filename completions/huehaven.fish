# Fish completion for huehaven.
#
# Install by copying (or symlinking) this file into
# ~/.config/fish/completions/huehaven.fish -- fish auto-loads anything it
# finds there.

function __huehaven_collections
    command -q huehaven; or return
    huehaven --list 2>/dev/null | cut -f1 | sort -u
end

function __huehaven_palettes
    command -q huehaven; or return
    huehaven --list 2>/dev/null | cut -f2 | sort -u
end

complete -c huehaven -f
complete -c huehaven -s h -l help -d "Show help and exit"
complete -c huehaven -s V -l version -d "Show the version and exit"
complete -c huehaven -s r -l random -d "Start on a random palette"
complete -c huehaven -s g -l grid -d "Start in grid view"
complete -c huehaven -s f -l favorites -d "Start in the Favorites collection"
complete -c huehaven -s l -l list -d "List every collection and palette, then exit"
complete -c huehaven -s c -l collection -d "Start in the given collection" -xa "(__huehaven_collections)"
complete -c huehaven -s p -l palette -d "Start on the given palette" -xa "(__huehaven_palettes)"
