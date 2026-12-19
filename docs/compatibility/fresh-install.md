# 2026-12-19 — Isolated fresh installation

Built from d9cb869 on the [previously documented console setup](../history/compatibility/CONSOLE_SETUP.md). Stack versions were not rechecked. For isolation the test build used a separate identity (Adhan Fresh Test, PPSA97946), port 18086, catalog location and settings directory. The production installer was not run against the existing title.

Checked for title, folder and port conflicts and privately saved the original records. Sent the isolated installer once. It returned result 0. Verified all six installed files against the build manifest. ShadowMount reported the new title installed. The initial connection before launch was refused. After launch, the served page matched the package, the configuration was saved and the next reminder was present. The original six files, settings and reminder history still matched.

## Test build SHA-256

- Adhan.elf a04385c6e90d1f6ee89a20f7aef0faa329202f1958cf3d277c08eb468793ab31
- athan-service.elf 32850879416d781c0bc5d88a2994ee0fd2cddaac24d823559b3a3c3720bc0837
- cities.tsv feb42318829402a432f20a63c0e2041b21079e170c1107d33f1135a8fcc2831d
- eboot.bin a3698bfcb9ec99ff4cabbad5844e99a833af798bbb664e1f8fddc281b0edf75c
- sce_module/libc.prx e6ff45d16adf687855cc3b33b0c8a4132b6504360b221e0a34c7e99fb3ba0036
- sce_sys/icon0.png eb786c9574e4a98fec8297d386bf05bb187d104199c1dc8c6d4ab4339fb37589
- sce_sys/param.json 3adc8c091a3cdc179603c0cf3851b2b9473922d84b304ddac196c19aed659853

## Console observations

The player confirmed that first launch opened the city picker, setup reached the dashboard and Test notification produced a popup and blip.

During active gameplay the console was 163 seconds ahead of the host. A synthetic location in the test copy scheduled Dhuhr 64 seconds after saving. The scheduler recorded the claim and successful send. The player confirmed one popup and one blip. Stopped the test service, restored its records and rechecked both sets of six files. Original settings and history remained byte-identical.

## Removal

ShadowMount initially reported the device busy and processed zero files. After the player closed the game and returned home, the title-specific delete completed for all six files. The registration remained until the separate uninstall. Removed the two test records after comparing them with the test snapshot. Verified that PPSA97946, its source folder and its settings folder were absent. PPSA97943 remained registered. Its six files, saved settings and reminder history matched their pre-test values.
