#include "battery.h"
#include "c/appendix/memory_log.h"
#include "c/services/watch_services.h"

#define BATTERY_NUB_W 6
#define BATTERY_NUB_H 2
#define BATTERY_BODY_H (BATTERY_H - BATTERY_NUB_H)
#define BATTERY_STROKE 1
#define FILL_PADDING 1
// The charging bolt hangs under the battery so the battery itself never moves.
#define POWER_ICON_GAP 2

static Layer *s_owner;
static GBitmap *s_battery_power_bitmap;
static GColor s_battery_palette[2];
static bool s_battery_subscribed;

static void battery_state_handler(BatteryChargeState charge) {
    (void)charge;
    if (s_owner) {
        layer_mark_dirty(s_owner);
    }
}

static GColor get_battery_color(int level) {
    if (level >= 50)
        return GColorGreen;
    else if (level >= 30)
        return GColorYellow;
    else
        return GColorRed;
}

static bool shows_power_icon(BatteryChargeState state) {
    return state.is_charging || state.is_plugged;
}

static void ensure_battery_power_bitmap_loaded(void) {
    if (!s_battery_power_bitmap) {
        s_battery_power_bitmap = gbitmap_create_with_resource(RESOURCE_ID_IMAGE_BATTERY_CHARGING);
        s_battery_palette[0] = GColorWhite;
        s_battery_palette[1] = GColorClear;
        gbitmap_set_palette(s_battery_power_bitmap, s_battery_palette, false);
    }
}

static void maybe_unload_battery_power_bitmap(bool show_power_icon) {
    if (!show_power_icon && s_battery_power_bitmap) {
        gbitmap_destroy(s_battery_power_bitmap);
        s_battery_power_bitmap = NULL;
    }
}

static void draw_power_icon(GContext *ctx, GPoint origin, GBitmap *icon_bitmap) {
    GRect icon_bounds = gbitmap_get_bounds(icon_bitmap);
    int icon_x = origin.x + (BATTERY_W - icon_bounds.size.w) / 2;
    int icon_y = origin.y + BATTERY_H + POWER_ICON_GAP;

    graphics_context_set_compositing_mode(ctx, GCompOpSet);
    graphics_draw_bitmap_in_rect(
        ctx,
        icon_bitmap,
        GRect(icon_x, icon_y, icon_bounds.size.w, icon_bounds.size.h));
    graphics_context_set_compositing_mode(ctx, GCompOpAssign);
}

void battery_draw(GContext *ctx, GPoint origin) {
    BatteryChargeState battery_state = watch_services_battery_state();
    int battery_level = battery_state.charge_percent;
    bool show_power_icon = shows_power_icon(battery_state);

    maybe_unload_battery_power_bitmap(show_power_icon);

    if (show_power_icon) {
        ensure_battery_power_bitmap_loaded();
        draw_power_icon(ctx, origin, s_battery_power_bitmap);
    }

    const GRect body = GRect(origin.x, origin.y + BATTERY_NUB_H, BATTERY_W, BATTERY_BODY_H);

    // Fill the battery level from the bottom up
    const int inset = BATTERY_STROKE + FILL_PADDING;
    const int fill_max_h = body.size.h - inset * 2;
    const int fill_h = fill_max_h * (battery_level + 10) / 110;
    graphics_context_set_fill_color(ctx, get_battery_color(battery_level));
    graphics_fill_rect(ctx,
                       GRect(body.origin.x + inset, body.origin.y + body.size.h - inset - fill_h,
                             body.size.w - inset * 2, fill_h),
                       0, GCornerNone);

    // Draw the white battery outline
    graphics_context_set_stroke_color(ctx, GColorWhite);
    graphics_context_set_stroke_width(ctx, BATTERY_STROKE);
    graphics_draw_rect(ctx, body);

    // Draw the battery nub on top
    graphics_draw_rect(
        ctx,
        GRect(origin.x + (BATTERY_W - BATTERY_NUB_W) / 2, origin.y, BATTERY_NUB_W, BATTERY_NUB_H + 1));
}

void battery_init(Layer *owner) {
    s_owner = owner;
    if (!watch_services_battery_is_fixture()) {
        battery_state_service_subscribe(battery_state_handler);
        s_battery_subscribed = true;
    } else {
        s_battery_subscribed = false;
    }
    MEMORY_LOG_HEAP("after_battery_init");
}

void battery_deinit(void) {
    MEMORY_LOG_HEAP("battery_deinit:before");
    if (s_battery_subscribed) {
        battery_state_service_unsubscribe();
        s_battery_subscribed = false;
    }
    if (s_battery_power_bitmap) {
        gbitmap_destroy(s_battery_power_bitmap);
        s_battery_power_bitmap = NULL;
    }
    s_owner = NULL;
    MEMORY_LOG_HEAP("battery_deinit:after");
}
