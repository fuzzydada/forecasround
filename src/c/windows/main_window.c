#include "main_window.h"
#include "c/layers/time_layer.h"
#include "c/layers/forecast_layer.h"
#include "c/layers/weather_status_layer.h"
#include "c/layers/calendar_layer.h"
#include "c/layers/status_layer.h"
#include "c/layers/steps_layer.h"
#include "c/layers/loading_layer.h"
#include "c/appendix/app_message.h"
#include "c/appendix/persist.h"
#include "c/appendix/memory_log.h"

// Round 260x260 layout, top to bottom. The circle is widest through the middle,
// so the forecast graph gets the middle band; narrower bands are inset to stay
// inside the circle at their height.
// Today's steps on the narrow arc above the time.
#define STEPS_Y 14
#define STEPS_H 16
// The status indicators share the time's band, beside the time.
#define TIME_Y 24
#define TIME_H 58
#define WEATHER_Y 82
#define WEATHER_H 20
#define WEATHER_INSET_X 16
#define FORECAST_Y 104
#define FORECAST_H 78
// The hi/lo labels at the left sit level with the circle's widest part, so the graph can
// start further left than it ends on the right, where the hour labels drop toward the edge.
#define FORECAST_LEFT 5
#define FORECAST_RIGHT_INSET 12
// Two week rows plus the month label; 7 columns of 24px fit the ~165px chord near the bottom.
#define CALENDAR_Y 190
#define CALENDAR_H 68
#define CALENDAR_W 168

static Window *s_main_window;

#ifdef FROUND_SHOW_SCREEN_EDGE
// Emulator builds only: the emulator paints outside the round screen black, so outline
// the screen edge to show where content gets clipped.
static Layer *s_screen_edge_layer;

static void screen_edge_update_proc(Layer *layer, GContext *ctx) {
    graphics_context_set_stroke_color(ctx, GColorDarkGray);
    graphics_context_set_stroke_width(ctx, 1);
    // Inset one pixel: the outermost ring of pixels is partly outside the visible circle.
    graphics_draw_arc(ctx, grect_inset(layer_get_bounds(layer), GEdgeInsets(1)), GOvalScaleModeFitCircle,
                      0, TRIG_MAX_ANGLE);
}
#endif

static void main_window_load(Window *window) {
    Layer *window_layer = window_get_root_layer(window);
    GRect bounds = layer_get_bounds(window_layer);
    int w = bounds.size.w;
    window_set_background_color(window, GColorBlack);

    forecast_layer_create(window_layer,
                          GRect(FORECAST_LEFT, FORECAST_Y, w - FORECAST_LEFT - FORECAST_RIGHT_INSET, FORECAST_H));
    weather_status_layer_create(window_layer,
                                GRect(WEATHER_INSET_X, WEATHER_Y, w - WEATHER_INSET_X * 2, WEATHER_H));
    steps_layer_create(window_layer, GRect(0, STEPS_Y, w, STEPS_H));
    time_layer_create(window_layer, GRect(0, TIME_Y, w, TIME_H));
    status_layer_create(window_layer, GRect(0, TIME_Y, w, TIME_H));
    calendar_layer_create(window_layer, GRect((w - CALENDAR_W) / 2, CALENDAR_Y, CALENDAR_W, CALENDAR_H));
    // Covers the weather row and graph while there is no forecast data.
    loading_layer_create(window_layer, GRect(0, WEATHER_Y, w, FORECAST_Y + FORECAST_H - WEATHER_Y));
    loading_layer_refresh();
#ifdef FROUND_SHOW_SCREEN_EDGE
    s_screen_edge_layer = layer_create(bounds);
    layer_set_update_proc(s_screen_edge_layer, screen_edge_update_proc);
    layer_add_child(window_layer, s_screen_edge_layer);
#endif
    app_message_send_startup_state(loading_layer_has_valid_data());
    MEMORY_LOG_HEAP("after_window_load");
}

static void main_window_unload(Window *window) {
    MEMORY_LOG_HEAP("before_window_unload");
    time_layer_destroy();
    weather_status_layer_destroy();
    forecast_layer_destroy();
    calendar_layer_destroy();
    status_layer_destroy();
    loading_layer_destroy();
    steps_layer_destroy();
#ifdef FROUND_SHOW_SCREEN_EDGE
    layer_destroy(s_screen_edge_layer);
#endif
    MEMORY_LOG_HEAP("after_window_unload");
}

static void minute_handler(struct tm *tick_time, TimeUnits units_changed) {
    time_layer_tick();
    /* tm_hour==0 missed day changes from emulator time jumps (same clock, new date). */
    if (units_changed & DAY_UNIT) {
        calendar_layer_refresh();
        steps_layer_refresh();
    }
    status_layer_refresh();
    loading_layer_refresh();
}

/*----------------------------
-------- EXTERNAL ------------
----------------------------*/

void main_window_create() {
    // Create main Window element and assign to pointer
    s_main_window = window_create();

    // Set handlers to manage the elements inside the Window
    window_set_window_handlers(s_main_window, (WindowHandlers) {
        .load = main_window_load,
        .unload = main_window_unload
    });

    // Register with TickTimerService
    tick_timer_service_subscribe(MINUTE_UNIT | DAY_UNIT, minute_handler);

    // Show the window on the watch with animated=true
    window_stack_push(s_main_window, true);
    time_layer_refresh();
}

void main_window_refresh() {
    time_layer_refresh();
    weather_status_layer_refresh();
    forecast_layer_refresh();
    calendar_layer_refresh();
    status_layer_refresh();
}

void main_window_destroy() {
    // Interface for destroying the main window (implicitly unloads contents)
    window_destroy(s_main_window);
}
