# Mihrab colour reference

Dark Mihrab uses gold on deep emerald. Light Mihrab uses warm ivory with emerald controls and a deeper gold for readable prayer times. The same eight-point star repeats behind both layouts. Its opacity is slightly higher on ivory to keep the lines visible.

| CSS variable | Dark | Light | Where it appears |
| --- | --- | --- | --- |
| `--background` | `#071e1b` | `#f6efdc` | Page background |
| `--surface` | `#10312c` | `#fffcf3` | Cards, panels and picker |
| `--input` | `#0b2824` | `#fffef9` | Input fields |
| `--highlight` | `#1a483d` | `#f7e7be` | Active prayer and highlighted controls |
| `--text` | `#fbf4df` | `#10312c` | Prayer names and primary text |
| `--secondary` | `#b8d3c7` | `#405e54` | Captions and countdown |
| `--divider` | `#33594d` | `#d9cba9` | Card borders and separators |
| `--control-border` | `#668e7d` | `#748579` | Form control borders |
| `--accent` | `#eac77c` | `#115746` | Actions, active bells and focus rings |
| `--accent-text` | `#13251c` | `#fffcf3` | Text on filled actions |
| `--gold` | `#eac77c` | `#805510` | Next time, active card border and star pattern |
| `--pattern-opacity` | `.05` | `.08` | Star pattern opacity |
| `--scrim` | `rgba(7, 30, 27, .82)` | `rgba(7, 30, 27, .58)` | Overlay behind city picker |

## Using the palette

The [settings page](../tools/prayer-preview.html) defines the dark defaults in `:root` and light overrides in `:root[data-theme="light"]`. Use the variables in component styles. Keep this table in sync when editing either palette.

The next reminder panel fades from `--highlight` to `--surface` at 75%. Keep both stops opaque to avoid a dark ring on displays where the browser blends toward transparent black. In light mode the glow runs from warm gold (`#F7E7BE`) to ivory (`#FFFCF3`).

The star pattern inherits `--gold`. Keep it behind the panels so it does not intersect prayer times. The city window also uses a shared translucent black shadow (`#0005`).

Check the Arabic and English dashboards, focus outlines, muted bells and city picker in both modes. Aim for at least 4.5 to 1 contrast for text on each solid background. Confirm readability at normal TV viewing distance.
