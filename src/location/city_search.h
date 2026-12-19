/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once

#include "../service/settings.h"

bool load_catalog(void);
bool catalog_ready(void);
const char *catalog_find(const char *id);
bool catalog_location(const char *id, struct settings *out);
bool catalog_search(char *hex, char *result);
