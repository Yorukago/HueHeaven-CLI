# HueHaven

A tiny terminal **palette lookbook** for people who like their colors cozy, neon, or somewhere in between. Browse curated five-color sets, see live swatches, and copy the exact **RGB truecolor** or **ANSI** escape snippets without flipping modes or hunting through docs

```
     ✧  make && ./huehaven  ✧
```

## What you get

- **Collections**: café pastels, retro vapor, mossy nature, candy pop, ethereal creams, big gradient sets, ricing favorites, and an ANSI macro toolkit
- **Per-palette mood line**: a one-line vibe check under the name.
- **Always-on code preview**: each stripe shows a colored sample plus the literal sequence (`\033[38;2;…m` for RGB, or `\e…` style for ANSI palettes).

## Controls

| Key | Action |
|-----|--------|
| ← / → | Switch collection |
| ↑ / ↓ | Previous / next palette in the collection (or move the cursor, in grid view) |
| `f` | Toggle favorite on the current palette |
| `e` | Export the current palette to a file |
| `1`–`5` | Copy that swatch's color to the clipboard |
| `g` | Toggle grid view — see every palette in the collection at once |
| `r` | Jump to a random palette |
| `/` | Search palettes by name or mood text |
| `n` | Jump to the next search match |
| `c` | Create a new custom palette interactively |
| `i` | Import a palette from an image file |
| `?` | Show the full controls reference |
| `q` | Leave (terminal settings are restored) |

Favorited palettes (marked with a ★) show up in their own **Favorites**
collection, pulled together from across every other collection. Favorites
are stored in `~/.config/huehaven/favorites`, one palette name per line.

Use a **truecolor-capable** terminal for the RGB palettes to look as intended!

## Exporting

Press `e` on any palette and pick a format:

| Key | Format | Notes |
|-----|--------|-------|
| `s` | Shell script (`.sh`) | Hex + literal ANSI escape as `export` vars. Works for RGB and ANSI palettes. |
| `c` | CSS custom properties (`.css`) | `--swatch-1` … `--swatch-5`. RGB palettes only. |
| `g` | GIMP palette (`.gpl`) | Importable straight into GIMP/Inkscape. RGB palettes only. |
| `l` | Plain hex list (`.hex`) | One `#rrggbb` per line. RGB palettes only. |

Files are written to `~/.config/huehaven/exports/<palette-slug>.<ext>`, and
the full path is shown after exporting. Picking a format that doesn't fit
the current palette's type (e.g. CSS for an ANSI palette) just tells you so
n1othing is written.

## Copying a swatch

Press `1`–`5` to copy that swatch to your system clipboard — hex for RGB
palettes, the literal escape text (e.g. `\033[31m`) for ANSI ones. Needs
one of `wl-copy`, `xclip`, `xsel`, or `pbcopy` on your `$PATH`; if none are
found you still get the value printed on screen to copy by hand.

## Grid view

Press `g` to see every palette in the current collection at once as compact
swatch rows, with an arrow marking your cursor. ↑/↓ move the cursor, ←/→
still switch collections, and `f` favorites whatever's under the cursor.
Press `g` again to drop back into the detailed view on that palette.

## Custom palettes

Drop your own palettes into `~/.config/huehaven/palettes.conf` (or
`$XDG_CONFIG_HOME/huehaven/palettes.conf`) and they'll show up in a
"Custom" collection at startup. One palette per line:

```
name|mood description|RRGGBB,RRGGBB,RRGGBB,RRGGBB,RRGGBB
```

- Exactly 5 colors, comma-separated, hex with or without a leading `#`.
- Blank lines and lines starting with `#` are ignored.
- Malformed lines are skipped with a warning printed to stderr; they won't stop the rest of the file from loading.

Example:

```
# my ricing palette
Terminal Dusk|Muted purples for late-night hacking|1a1b26,414868,7aa2f7,bb9af7,c0caf5
```

If the file doesn't exist, HueHaven runs exactly as before — no setup required.

You don't have to edit `palettes.conf` by hand, either — see the next two
sections for building or importing a palette straight from the TUI.

## Creating a palette in-app

Press `c` to build a custom palette without leaving the TUI: type a name,
a mood line, then 5 hex colors one at a time (each is previewed as you go;
an invalid hex just asks you to retry). It's appended to `palettes.conf`
and you land right on it in the "Custom" collection. A blank entry at any
prompt cancels.

## Importing a palette from an image

Press `i` and give it a path to a PNG, JPEG, BMP, GIF, or TGA file (`~`
expands to your home directory) — a wallpaper, a screenshot, anything.
HueHaven runs k-means clustering over the pixels and pulls out 5
representative colors, ordered darkest to lightest, the same way tools
like `wallust` build a theme from an image. You'll get a preview and a
chance to confirm/edit the name and mood line before it's saved to
`palettes.conf` as a new Custom palette.

## Command-line options

Running `huehaven` with no arguments opens the interactive browser as usual.
A few flags jump straight to a starting point instead of always landing on
the first palette in the first collection:

| Flag | Effect |
|------|--------|
| `-c, --collection <name>` | Start in the given collection |
| `-p, --palette <name>` | Start on the given palette, wherever it is |
| `-f, --favorites` | Start in the Favorites collection |
| `-g, --grid` | Start in grid view |
| `-r, --random` | Start on a random palette (overrides `-c`/`-p`/`-f`) |
| `-l, --list` | Print every collection/palette (tab-separated) and exit |
| `-h, --help` | Show usage and exit |
| `-V, --version` | Show the version and exit |

```bash
huehaven --collection "Ricing & Themes"
huehaven --palette "Gruvbox Grove"
huehaven --random --grid
```

`--list` is mainly there for scripting and shell completions, but it's a
quick way to grep your full palette catalog too.

## Shell completions

Tab-completion for the flags above (plus live `--collection`/`--palette`
name completion, sourced from `huehaven --list`) is in `completions/`:

```bash
# bash -- source it directly, or drop it into your completions directory
source completions/huehaven.bash
# e.g. ~/.local/share/bash-completion/completions/huehaven

# fish -- copy or symlink it into fish's completions directory
cp completions/huehaven.fish ~/.config/fish/completions/huehaven.fish
```

`huehaven` needs to be on your `$PATH` for the name completion to work,
since the scripts shell out to `huehaven --list`.

## Build

Requires a C11 compiler (`cc` by default)

```bash
make
./huehaven
```

```bash
make clean   # remove ./huehaven and the obj/ folder
```

The sparkly build output is optional joy :D 
the binary works the same either way...

---

Made with too many hex values.......... and just enough caffeine (never enough, give me more)
