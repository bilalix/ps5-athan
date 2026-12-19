# Installing and using Adhan

Adhan 0.9.0-beta is a pre-release build. Check [compatibility](compatibility.md) before using it. The standard title was tested as an upgrade. A [fresh installation](compatibility/fresh-install.md) was tested on PS5 using a separate title ID, port and data folder.

1. Follow the [build guide](development.md) or use a trusted build with its matching SHA256SUMS. Check the hash before transferring the file.
2. Complete your normal homebrew setup. The tested workflow uses ShadowMount Plus and a running ELF loader. Use a trusted network.
3. For a fresh install run Adhan.elf once with your payload manager. After the title scan, open **Adhan** in Media. The title ID is PPSA97943.
4. Choose a city and check the preview against your preferred timetable before selecting **Start reminders**. Use **Change settings** for manual times or custom coordinates. You can also open the console's address on port 18080 in a local browser.
5. Try **Test notification** from the home screen or during gameplay. The button sends a test immediately. Each bell changes one reminder.

After a full reboot, repeat your normal homebrew setup and open Adhan again. Use **Change settings → Advanced settings → Stop Adhan** to stop reminders. Closing the browser alone leaves the service running.

## Existing installations

The installer accepts matching files and refuses a different title or build in the same folder. It does not update an existing installation. Keep the working copy until an upgrade has been verified. Never overwrite another title or delete the settings directory to resolve a conflict.

Use **Reset setup** to clear your configuration. Reminder history remains to prevent repeats. Removal was verified for the isolated test title. A supported in-place upgrade procedure still needs testing. Stopping Adhan and resetting setup leave its files installed.
