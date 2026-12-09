#include "status_layer.h"
#include "battery.h"
#include "time_layer.h"
#include "c/appendix/config.h"
#include "c/appendix/memory_log.h"

// Vertical gap between the Bluetooth icon and the quiet time icon hanging under it.
#define ICON_GAP 4
// Horizontal gap between the time and the indicators beside it.
#define TIME_GAP 8

static Layer *s_status_layer;
static GBitmap *s_mute_bitmap;
static GBitmap *s_bt_bitmap;
static GBitmap *s_bt_disconnect_bitmap;
static GColor s_bt_palette[2];
static GColor s_bt_disconnect_palette[2];
static GColor s_mute_palette[2];

static bool show_qt_icon(void) {
    return g_config->show_qt && quiet_time_is_active();
}

static void bluetooth_callback(bool connected) {
    layer_mark_dirty(s_status_layer);
    if (!connected && g_config->vibe)
        vibes_double_pulse();
}

static void draw_bitmap(GContext *ctx, GBitmap *bitmap, GRect frame) {
    graphics_context_set_compositing_mode(ctx, GCompOpSet);
    graphics_draw_bitmap_in_rect(ctx, bitmap, frame);
    graphics_context_set_compositing_mode(ctx, GCompOpAssign);
}

static void ensure_mute_bitmap_loaded(void) {
    if (!s_mute_bitmap) {
        s_mute_bitmap = gbitmap_create_with_resource(RESOURCE_ID_IMAGE_MUTE);
        s_mute_palette[0] = GColorWhite;
        s_mute_palette[1] = GColorClear;
        gbitmap_set_palette(s_mute_bitmap, s_mute_palette, false);
    }
}

static void ensure_bt_bitmap_loaded(void) {
    if (!s_bt_bitmap) {
        s_bt_bitmap = gbitmap_create_with_resource(RESOURCE_ID_IMAGE_BT_CONNECT);
        s_bt_palette[0] = GColorPictonBlue;
        s_bt_palette[1] = GColorClear;
        gbitmap_set_palette(s_bt_bitmap, s_bt_palette, false);
    }
}

static void ensure_bt_disconnect_bitmap_loaded(void) {
    if (!s_bt_disconnect_bitmap) {
        s_bt_disconnect_bitmap = gbitmap_create_with_resource(RESOURCE_ID_IMAGE_BT_DISCONNECT);
        s_bt_disconnect_palette[0] = GColorRed;
        s_bt_disconnect_palette[1] = GColorClear;
        gbitmap_set_palette(s_bt_disconnect_bitmap, s_bt_disconnect_palette, false);
    }
}

static void maybe_unload_status_bitmaps(bool show_qt, bool connected) {
    bool show_bt = connected && g_config->show_bt;
    bool show_bt_disconnect = !connected && g_config->show_bt_disconnect;

    if (!show_qt && s_mute_bitmap) {
        gbitmap_destroy(s_mute_bitmap);
        s_mute_bitmap = NULL;
    }

    if (!show_bt && s_bt_bitmap) {
        gbitmap_destroy(s_bt_bitmap);
        s_bt_bitmap = NULL;
    }

    if (!show_bt_disconnect && s_bt_disconnect_bitmap) {
        gbitmap_destroy(s_bt_disconnect_bitmap);
        s_bt_disconnect_bitmap = NULL;
    }
}

static void status_update_proc(Layer *layer, GContext *ctx) {
    GRect bounds = layer_get_bounds(layer);
    bool show_qt = show_qt_icon();
    bool connected = connection_service_peek_pebble_app_connection();
    bool show_bt = connected && g_config->show_bt;
    bool show_bt_disconnect = !connected && g_config->show_bt_disconnect;

    maybe_unload_status_bitmaps(show_qt, connected);

    GBitmap *bt_bitmap = NULL;
    if (show_bt) {
        ensure_bt_bitmap_loaded();
        bt_bitmap = s_bt_bitmap;
    } else if (show_bt_disconnect) {
        ensure_bt_disconnect_bitmap_loaded();
        bt_bitmap = s_bt_disconnect_bitmap;
    }

    // Indicators flank the drawn time: Bluetooth on the left with quiet time hanging
    // under it, battery on the right. Bluetooth and the battery stay level with the
    // time's middle so nothing shifts as states change.
    GRect frame = layer_get_frame(layer);
    GRect time_frame = time_layer_get_content_frame();
    const int time_left = time_frame.origin.x - frame.origin.x;
    const int time_right = time_left + time_frame.size.w;
    const int center_y = bounds.size.h / 2;

    if (show_qt)
        ensure_mute_bitmap_loaded();
    if (bt_bitmap) {
        GSize bt_size = gbitmap_get_bounds(bt_bitmap).size;
        GRect bt_rect = GRect(time_left - TIME_GAP - bt_size.w, center_y - bt_size.h / 2, bt_size.w, bt_size.h);
        draw_bitmap(ctx, bt_bitmap, bt_rect);
        if (show_qt) {
            GSize qt_size = gbitmap_get_bounds(s_mute_bitmap).size;
            draw_bitmap(ctx, s_mute_bitmap,
                        GRect(bt_rect.origin.x + (bt_size.w - qt_size.w) / 2,
                              bt_rect.origin.y + bt_size.h + ICON_GAP, qt_size.w, qt_size.h));
        }
    } else if (show_qt) {
        GSize qt_size = gbitmap_get_bounds(s_mute_bitmap).size;
        draw_bitmap(ctx, s_mute_bitmap,
                    GRect(time_left - TIME_GAP - qt_size.w, center_y - qt_size.h / 2, qt_size.w, qt_size.h));
    }

    battery_draw(ctx, GPoint(time_right + TIME_GAP, center_y - BATTERY_H / 2));
}

void status_layer_create(Layer* parent_layer, GRect frame) {
    MemoryHeapProbe probe = MEMORY_HEAP_PROBE_START("status_layer_create");

    s_status_layer = layer_create(frame);
    MEMORY_HEAP_PROBE_SAMPLE("after_layer_create", &probe);

    connection_service_subscribe((ConnectionHandlers) {
        .pebble_app_connection_handler = bluetooth_callback
    });
    battery_init(s_status_layer);
    MEMORY_HEAP_PROBE_SAMPLE("after_service_subscribe", &probe);

    layer_set_update_proc(s_status_layer, status_update_proc);
    layer_add_child(parent_layer, s_status_layer);

    MEMORY_LOG_HEAP("after_status_layer_create");
    MEMORY_HEAP_PROBE_LOG_MIN(&probe);
}

void status_layer_refresh() {
    layer_mark_dirty(s_status_layer);
}

void status_layer_destroy() {
    MEMORY_LOG_HEAP("status_layer_destroy:before");
    connection_service_unsubscribe();
    battery_deinit();
    if (s_mute_bitmap) {
        gbitmap_destroy(s_mute_bitmap);
        s_mute_bitmap = NULL;
    }
    if (s_bt_bitmap) {
        gbitmap_destroy(s_bt_bitmap);
        s_bt_bitmap = NULL;
    }
    if (s_bt_disconnect_bitmap) {
        gbitmap_destroy(s_bt_disconnect_bitmap);
        s_bt_disconnect_bitmap = NULL;
    }
    layer_destroy(s_status_layer);
    MEMORY_LOG_HEAP("status_layer_destroy:after");
}
