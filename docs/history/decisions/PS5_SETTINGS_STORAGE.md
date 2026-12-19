# Saved prayer times on PS5

Agreed first-version scope on 2026-12-05. The Media tile starts or finds one Adhan service. The service owns saved prayer times and keeps the schedule running after the browser closes. The existing [five-prayer page](MANUAL_PRAYER_SETTINGS.md) becomes its settings page.

## What using it looks like

1. Open Adhan from Media and visit the settings address shown on the TV.
2. Save the timezone, five times and toggles. Show the next reminder and report any save error.
3. Use **Test notification** to send one popup and blip independently of the schedule.

## What the PS5 stores

Use an app-owned directory separate from the installed title. The exact production path and permissions need a controlled console storage check. Keep settings and reminder claims in versioned records with one service responsible for writes.

- Validate the complete settings update and its revision. Write a temporary file in the same directory, flush it and replace the previous file. Apply the new settings only after saving succeeds.
- Keep a durable reminder claim before calling the toast API. On restart, resume the current schedule. Allow only a recent unclaimed reminder inside the agreed late window. Use the same prayer ID for each local date even if its time is edited.
The first version uses HTTP on a trusted home network without browser pairing. Anyone who can reach the page can use its controls. Validate the browser origin on writes, keep requests bounded and rate-limit the Test notification button. Browser pairing can be revisited later.

## First implementation checks

Verify the storage path, permissions, atomic replacement and readback after closing and restarting the service. Then connect the PS5 page to those operations. Test saving and reloading the five times, sending a manual test and avoiding a duplicate prayer alert. Reuse the tested tile and notification path. Automatic calculation and adhkar stay later.

The [console storage probe](../compatibility/ADHAN_STORAGE_01.md) verified a flushed rename and exact readback from a fresh ELF process in a probe-owned directory. The production path and service integration still need validation.

## Development preview

Run `python3 tools/prayer-preview.py` for the simple settings page. The optional `--pairing --open-pairing` mode remains an earlier host experiment. Native credential hashing is outside the first version's scope.
