#pragma once

#include <pebble.h>

// Status indicators (Bluetooth, quiet time, battery) drawn beside the time.
// Give it the time's band as its frame.
void status_layer_create(Layer* parent_layer, GRect frame);

void status_layer_refresh();

void status_layer_destroy();
