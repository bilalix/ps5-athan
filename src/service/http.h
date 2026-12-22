/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once

#include "settings.h"
#include "../prayer/scheduler.h"

/* The listener loop and HTTP handlers share one service instance. */
extern int settings_dir;
extern struct settings active_settings;
extern struct reminder_ledger ledger;
extern const char *scheduler_status;

long long milliseconds(void);
bool socket_ready(int fd, short events, long long deadline);
bool handle_client(int fd);

/* Runs until Stop Adhan, or returns immediately when Adhan already owns the port. */
int run_reminders(void);
