#include "steps_layer.h"
#include "c/appendix/memory_log.h"

#define STEPS_FONT_KEY FONT_KEY_GOTHIC_18
// Gothic 18 text boxes carry top padding; raise them so the glyphs sit in the frame.
#define TEXT_RAISE 7

static Layer *s_steps_layer;
static bool s_health_subscribed;

static bool steps_available(void) {
    const time_t end = time(NULL);
    const time_t start = time_start_of_today();
    return (health_service_metric_accessible(HealthMetricStepCount, start, end)
            & HealthServiceAccessibilityMaskAvailable) != 0;
}

static void health_handler(HealthEventType event, void *context) {
    (void)context;
    if (event == HealthEventSignificantUpdate || event == HealthEventMovementUpdate) {
        layer_mark_dirty(s_steps_layer);
    }
}

static void format_steps(char *buffer, size_t size, int steps) {
    if (steps >= 1000) {
        snprintf(buffer, size, "%d,%03d steps", steps / 1000, steps % 1000);
    } else {
        snprintf(buffer, size, "%d steps", steps);
    }
}

static void steps_update_proc(Layer *layer, GContext *ctx) {
    if (!steps_available()) {
        return;
    }

    GRect bounds = layer_get_bounds(layer);
    char text[20];
    format_steps(text, sizeof(text), (int)health_service_sum_today(HealthMetricStepCount));
    graphics_context_set_text_color(ctx, GColorWhite);
    graphics_draw_text(ctx, text, fonts_get_system_font(STEPS_FONT_KEY),
                       GRect(0, -TEXT_RAISE, bounds.size.w, bounds.size.h + TEXT_RAISE),
                       GTextOverflowModeFill, GTextAlignmentCenter, NULL);
}

void steps_layer_create(Layer* parent_layer, GRect frame) {
    s_steps_layer = layer_create(frame);
    layer_set_update_proc(s_steps_layer, steps_update_proc);
    s_health_subscribed = health_service_events_subscribe(health_handler, NULL);
    layer_add_child(parent_layer, s_steps_layer);
    MEMORY_LOG_HEAP("after_steps_layer_create");
}

void steps_layer_refresh() {
    layer_mark_dirty(s_steps_layer);
}

void steps_layer_destroy() {
    MEMORY_LOG_HEAP("steps_layer_destroy:before");
    if (s_health_subscribed) {
        health_service_events_unsubscribe();
        s_health_subscribed = false;
    }
    layer_destroy(s_steps_layer);
    MEMORY_LOG_HEAP("steps_layer_destroy:after");
}
