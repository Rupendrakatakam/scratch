# Scratch

![Scratch, one note on a dark window](screenshot.png)

One plain-text note. Opens straight into the text, saves as you type, quits
without asking anything.

Built for [Omarchy](https://omarchy.org): follows the theme accent and Hyprland's
window rounding live, follows the language picked under Setup > Language, and
installs as a normal package so it shows up in the app launcher.

## The note

`~/.local/share/scratch/note.txt`, one file, plain UTF-8. Saves are atomic:
written beside the file and renamed, so a failed save leaves the old note whole.
A save that fails is shown in a red bar at the bottom of the window instead of
being swallowed.

## Shortcuts

| Key | Action |
| --- | --- |
| `Ctrl+S` | Save now (the 300 ms autosave normally covers this) |
| `Ctrl+Q` | Quit |
| `F1` | Shortcuts |

Plain letters and Space are not bound to commands here: in a text editor they
are the text. Hence `Ctrl+Q` instead of `Q`, and `F1` instead of `?`.

## Build, test, install

```sh
bin/build     # qmake6 + make into build/scratch
bin/test      # Qt Test, offscreen, temp directories
bin/install   # makepkg -fsi: binary, .desktop entry, icon
```

`bin/install` needs sudo for `pacman -U`; the package is
`pkgbuild/scratch-<version>-<rel>-<arch>.pkg.tar.zst` if you would rather
install it by hand.

## License

MIT. `src/theme.{h,cpp}`, `src/translator.{h,cpp}`, and the build scripts come
from Omacut and Monologue (MIT, David Heinemeier Hansson).
