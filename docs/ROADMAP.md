# Adhan roadmap

The [current release status](STATUS.md) describes what works today. The ideas below are proposals with no promised dates or implementation order. Move an idea into the [project specification](../PROJECT_SPEC.md) when its behaviour is agreed.

## Appearance and themes

**Available today.** [Mihrab](design/MIHRAB_PALETTE.md) is the default palette. The dashboard supports Arabic and English, light and dark modes, and a subtle eight-point star pattern.

**Proposed.** Let users choose a colour palette under **Settings → Appearance**. Keep the sun and crescent button on the dashboard. Switching between light and dark should preserve the selected palette. For example, someone using Layl at night could switch to light mode in the morning and still have Layl selected.

| Palette | Colours and inspiration | Availability |
| --- | --- | --- |
| Mihrab · المحراب | Deep emerald, antique gold and warm ivory, inspired by mosque interiors and calligraphy | Current default |
| Layl · الليل | Midnight blue, indigo and silver, inspired by a crescent moon in the night sky | Proposed |
| Andalus · الأندلس | Terracotta, warm gold and teal, drawing on Moroccan zellige and the Alhambra | Proposed |
| Madinah · المدينة | Sage green, ivory and champagne gold, inspired by the Green Dome in Madinah | Proposed |
| Kaaba · الكعبة | Obsidian black, rich gold and pearl white, with restrained geometric detail inspired by the Kiswah | Proposed |

Other proposed appearance controls include a solid, geometric or gradient background, pattern intensity (off, subtle, medium or strong) and text size (normal, large or extra large). Show intensity only for geometric backgrounds. Check prayer times, bell states and controller focus from TV viewing distance in both languages and both modes.

## Settings with a sidebar — Option 2

Keep the five prayers and next reminder on the main screen. If more controls make settings hard to navigate, open a two-column view from **Change settings**. A possible English layout is shown below.

```text
Settings
  General        │ Appearance
  Prayer         │   Palette            Mihrab
  Dhikr          │   Mode               Dark
› Appearance     │   Background         Geometric
  Notifications  │   Pattern intensity  Subtle
  About          │   Text size          Large
```

Mirror the layout for Arabic, with the sidebar on the right. Use the directional buttons to move between sections and controls. Circle should close an open picker first, then return from settings to the dashboard. Restore focus to the control that opened the view.

## Dhikr reminders — الأذكار

Offer optional reminders in Arabic and English. Start each type **off** and let users enable and configure each one independently.

| Reminder | Proposed controls |
| --- | --- |
| Morning Adhkar | Choose a morning time |
| Evening Adhkar | Choose an evening time |
| After prayer | Choose which prayers to follow and how long to wait |
| Periodic Dhikr | Choose the interval and the hours when reminders may appear |

Keep prayer bells independent of Dhikr preferences. Decide how to handle overlapping alerts and missed reminders before implementing the scheduling rules.

## Other proposals

- **Start with homebrew.** On supported setups, offer a preselected “Start Adhan with homebrew” checkbox. Start only after homebrew is ready. Respect disabled autoload sequences, preserve existing entries and keep manual launch available.
- **Notification preferences.** Let users choose alert behaviour separately for prayers and Dhikr, including sound where supported. Keep the current popup and blip as the prayer default.
- **Full Adhan audio.** Explore optional playback using recordings with appropriate permissions. Verify background audio during gameplay and retain the system notification as a fallback.
- **Prayer calculation.** Offer more calculation methods and explain their differences. Check each against reference timetables and preserve manual times.
