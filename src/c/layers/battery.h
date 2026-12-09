#pragma once

#include <pebble.h>

// Size of the upright battery icon battery_draw() paints (nub on top).
#define BATTERY_W 10
#define BATTERY_H 19

// Subscribe to battery changes; `owner` is marked dirty whenever the charge state changes.
void battery_init(Layer *owner);

// Draw the battery icon with its top-left corner at `origin`; while charging, a bolt
// hangs below it.
void battery_draw(GContext *ctx, GPoint origin);

void battery_deinit(void);
