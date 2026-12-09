#pragma once

#include <pebble.h>

// Today's step count, centered in its frame. Draws nothing when health tracking is off.
void steps_layer_create(Layer* parent_layer, GRect frame);

void steps_layer_refresh();

void steps_layer_destroy();
