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
| ↑ / ↓ | Previous / next palette in the collection |
| `q` | Leave (terminal settings are restored) |

Use a **truecolor-capable** terminal for the RGB palettes to look as intended!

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
