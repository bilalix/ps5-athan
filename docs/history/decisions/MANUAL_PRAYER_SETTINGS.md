# Manual prayer settings

Approved for a local prototype on 2026-12-05. The first page lets the user set one daily time per prayer. The intended PS5 service keeps the schedule after the browser closes and uses the system popup and blip. [Console evidence](../compatibility/SCHEDULED_TOAST_HOME_01.md)

## What the page shows

```text
Prayer reminders
Timezone  [ Europe/London          v ]
Next      Dhuhr · Today at 12:30

Fajr      [ 06:15 ]  [ On  ]
Dhuhr     [ 12:30 ]  [ On  ]
Asr       [ 15:15 ]  [ On  ]
Maghrib   [ 17:00 ]  [ On  ]
Isha      [ 18:30 ]  [ On  ]

             [ Save ] [ Test notification ]
```

These are example values. First setup starts with blank times and reminders off. The user selects a timezone, sets the times, and enables the prayers they want. The page shows the next alert from the saved schedule. Each enabled prayer needs a valid time. The user can turn everything off from the same page.

**Test notification** works before settings are saved. It sends a separate request to `POST /api/v1/test/notification` and leaves the prayer schedule and reminder history alone. The local preview shows a simulated popup message on the page. The future paired PS5 page will use the validated toast adapter for one popup and blip.

## How the first version works

1. **A tiny HTTP server** serves one phone-friendly page and its assets from the app. Use port 8080 as the proposed default, subject to a console port check. The first working version runs on the development machine and listens only on loopback. Console LAN access needs a validated pairing method before the page can accept edits over the network.
2. **One settings update** sends all five rows, the timezone and the revision the page started from. Use the proposed `GET /api/v1/config` and `PUT /api/v1/config` endpoints. Validate the full update, save it, then switch the live schedule. If another browser already saved a newer version, prompt the user to reload before saving again. If saving fails, keep the old schedule and show the error.
3. **One scheduler** converts the chosen local times to UTC and computes today and tomorrow. Use the existing popup and blip for delivery. Each prayer has one ID per local date, so editing its time keeps its identity. Rebuild upcoming times after a save or clock change. A time moved into the past by an edit does not trigger an immediate alert.
4. **A small record on disk** saves each alert claim before sending. After a restart, send an unclaimed reminder only if it is still within the proposed two-minute window. Skip earlier reminders on first setup. If several reminders are overdue within the window, send only the most recent and mark the others missed. A crash between saving the claim and sending can lose that alert. This order prevents it from being repeated on restart.

For daylight-saving transitions, propose skipping a local time that does not exist and using the first occurrence of a repeated time. Show the chosen time or skip in the schedule. Confirm these rules with host tests before console work.

## First build and checks

The prototype runs with `python3 tools/prayer-preview.py` on a machine with IANA timezone data. Open `http://127.0.0.1:8080`. Use one preview process at a time. Settings and reminder records are saved under ignored `.local/prayer-preview/`. Host checks cover a due alert, stale edits, a failed save, restart inside the late window, expiry, duplicate prevention, the test request and daylight-saving conversion. Before console deployment, verify app-owned storage, single-instance behavior, port availability and pairing. The one-shot console probe verified timed delivery and cancellation. Console HTTP and restart recovery remain open.

Manual prayer times are the only rule source in this milestone. Automatic prayer calculation can feed the same scheduler later. Keep the event format usable by future adhkar rules while leaving their settings out of this page.
