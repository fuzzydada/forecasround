#pragma once

#include <pebble.h>

void time_layer_create(Layer* parent_layer, GRect frame);

void time_layer_tick();

void time_layer_refresh();

// Horizontal span of the drawn time, AM/PM included, in window coordinates.
GRect time_layer_get_content_frame();

void time_layer_destroy();
