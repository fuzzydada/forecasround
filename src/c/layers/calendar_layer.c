#include "calendar_layer.h"
#include "c/appendix/config.h"
#include "c/appendix/memory_log.h"
#include "c/services/watch_services.h"
#include <time.h>

#define NUM_WEEKS 2
#define DAYS_PER_WEEK 7
#define WEEK_ROW_H 22
#define CALENDAR_TEXT_SHIFT_Y 5
#define CALENDAR_TEXT_SHIFT_X 1
// Month label sits under the week rows; raise its text box to trim the font's top padding.
#define MONTH_TEXT_RAISE 3

#define CALENDAR_FONT_KEY FONT_KEY_GOTHIC_24
#define CALENDAR_FONT_KEY_BOLD FONT_KEY_GOTHIC_24_BOLD
#define MONTH_FONT_KEY FONT_KEY_GOTHIC_24

static Layer *s_calendar_layer;

static GRect calendar_cell_rect(GRect bounds, int i) {
    const int box_w = bounds.size.w / DAYS_PER_WEEK;
    return GRect((i % DAYS_PER_WEEK) * bounds.size.w / DAYS_PER_WEEK,
                 (i / DAYS_PER_WEEK) * WEEK_ROW_H,
                 box_w, WEEK_ROW_H);
}

// Apply a tiny horizontal tweak for two-digit dates that start with "1"
// to ensure they stay visually centered within calendar boxes.
static int calendar_text_shift_x(const char *text) {
    if (text[1] != '\0' && text[0] == '1') {
        return CALENDAR_TEXT_SHIFT_X;
    }

    return 0;
}

static GRect calendar_text_rect(GRect cell_rect, const char *text, GFont font) {
    // Measure real glyph bounds and vertically center text in each date cell.
    const GRect measure_box = GRect(0, 0, cell_rect.size.w, cell_rect.size.h);
    const GSize text_size = graphics_text_layout_get_content_size(
        text, font, measure_box, GTextOverflowModeFill, GTextAlignmentCenter);
    const int text_top = cell_rect.origin.y + (cell_rect.size.h - text_size.h) / 2 - CALENDAR_TEXT_SHIFT_Y;
    return GRect(cell_rect.origin.x - calendar_text_shift_x(text), text_top, cell_rect.size.w, text_size.h);
}

/* Copy struct tm out of localtime's static buffer — see localtime(3). */
static struct tm relative_tm(int days_from_today)
{
    /* Get a time structure for n days from today (only accurate to the day)
    Use this function to avoid edge cases from daylight savings time
    */
    struct tm base_time = watch_services_localtime();
    // Set arbitrary hour so there's no daylight savings rounding error:
    base_time.tm_hour = 5;
    time_t timestamp = mktime(&base_time) + days_from_today * SECONDS_PER_DAY;
    struct tm *result = localtime(&timestamp);
    struct tm out = *result;
    return out;
}

static bool is_us_federal_holiday(struct tm *t)
{
    // No holidays on weekends (ensures we don't register a false positive for special cases)
    if (t->tm_wday == 0 || t->tm_wday == 6)
        return false;

    // These holidays are on a specific weekday, so no special cases
    if ((t->tm_mon == 0  && t->tm_mday >= 15 && t->tm_mday <= 21 && t->tm_wday == 1) || // MLK Day
        (t->tm_mon == 1  && t->tm_mday >= 15 && t->tm_mday <= 21 && t->tm_wday == 1) || // Washington's Birthday
        (t->tm_mon == 4  && t->tm_mday >= 25 && t->tm_mday <= 31 && t->tm_wday == 1) || // Memorial Day
        (t->tm_mon == 8  && t->tm_mday >= 1  && t->tm_mday <= 7  && t->tm_wday == 1) || // Labor Day
        (t->tm_mon == 9  && t->tm_mday >= 8  && t->tm_mday <= 14 && t->tm_wday == 1) || // Columbus Day
        (t->tm_mon == 10 && t->tm_mday >= 22 && t->tm_mday <= 28 && t->tm_wday == 4))   // Thanksgiving
        return true;

    // These remaining holidays are on a specific day of the month, which get
    // moved if they fall on a weekend
    
    // Friday special cases
    if (t->tm_wday == 5 && (
        (t->tm_mon == 11 && t->tm_mday == 31) || // New Years
        (t->tm_mon == 6  && t->tm_mday == 3)  || // Independence Day
        (t->tm_mon == 10 && t->tm_mday == 10) || // Veterans Day
        (t->tm_mon == 11 && t->tm_mday == 24)))  // Christmas
        return true;
    // Monday special cases
    if (t->tm_wday == 1 && (
        (t->tm_mon == 0  && t->tm_mday == 2)  || // New Years
        (t->tm_mon == 6  && t->tm_mday == 5)  || // Independence Day
        (t->tm_mon == 10 && t->tm_mday == 12) || // Veterans Day
        (t->tm_mon == 11 && t->tm_mday == 26)))  // Christmas
        return true;
    // Non special cases
    if ((t->tm_mon == 0  && t->tm_mday == 1)  || // New Years
        (t->tm_mon == 6  && t->tm_mday == 4)  || // Independence Day
        (t->tm_mon == 10 && t->tm_mday == 11) || // Veterans Day
        (t->tm_mon == 11 && t->tm_mday == 25))   // Christmas
        return true;
    
    // Default to no holiday
    return false;
}

static GColor date_color(struct tm *t) {
    // Get color for a date, considering weekends and holidays
    if (is_us_federal_holiday(t))
        return g_config->color_us_federal;
    if (t->tm_wday == 0)
        return g_config->color_sunday;
    if (t->tm_wday == 6)
        return g_config->color_saturday;
    return GColorWhite;
}

static GColor today_color() {
    // Either follow the date color or override to configured value
    struct tm t = relative_tm(0);
    return gcolor_equal(g_config->color_today, GColorBlack) ? date_color(&t) : g_config->color_today;
}

static void draw_month(GContext *ctx, GRect bounds) {
    // Month and year on the narrow bottom arc, under the week rows.
    char month_text[10];
    struct tm now = watch_services_localtime();
    strftime(month_text, sizeof(month_text), "%b %Y", &now);

    const int text_y = NUM_WEEKS * WEEK_ROW_H - MONTH_TEXT_RAISE;
    graphics_context_set_text_color(ctx, GColorWhite);
    graphics_draw_text(ctx, month_text, fonts_get_system_font(MONTH_FONT_KEY),
                       GRect(0, text_y, bounds.size.w, bounds.size.h - text_y),
                       GTextOverflowModeFill, GTextAlignmentCenter, NULL);
}

static void calendar_update_proc(Layer *layer, GContext *ctx) {
    GRect bounds = layer_get_bounds(layer);

    // Calculate which box holds today's date
    const int i_today = config_n_today();

    graphics_context_set_fill_color(ctx, today_color());
    graphics_fill_rect(ctx, calendar_cell_rect(bounds, i_today), 1, GCornersAll);

    for (int i = 0; i < NUM_WEEKS * DAYS_PER_WEEK; ++i) {
        struct tm t = relative_tm(i - i_today);
        bool highlight_holiday = (config_highlight_holidays() && is_us_federal_holiday(&t));
        bool highlight_sunday = (config_highlight_sundays() && t.tm_wday == 0);
        bool highlight_saturday = (config_highlight_saturdays() && t.tm_wday == 6);
        bool bold = (i == i_today) || highlight_holiday || highlight_sunday || highlight_saturday;
        GColor text_color = (i == i_today) ? gcolor_legible_over(today_color())
                                           : date_color(&t);
        char buffer[4];
        GFont font = fonts_get_system_font(bold ? CALENDAR_FONT_KEY_BOLD : CALENDAR_FONT_KEY);
        GRect cell_rect = calendar_cell_rect(bounds, i);

        graphics_context_set_text_color(ctx, text_color);
        graphics_draw_text(ctx,
            (snprintf(buffer, sizeof(buffer), "%d", t.tm_mday), buffer),
            font,
            calendar_text_rect(cell_rect, buffer, font), GTextOverflowModeFill, GTextAlignmentCenter, NULL);
    }

    draw_month(ctx, bounds);
}

void calendar_layer_create(Layer* parent_layer, GRect frame) {
    s_calendar_layer = layer_create(frame);
    layer_set_update_proc(s_calendar_layer, calendar_update_proc);
    calendar_layer_refresh();
    layer_add_child(parent_layer, s_calendar_layer);
    MEMORY_LOG_HEAP("after_calendar_layer_create");
}


void calendar_layer_refresh() {
    // Request redraw (of today's highlight)
    layer_mark_dirty(s_calendar_layer);
}

void calendar_layer_destroy() {
    MEMORY_LOG_HEAP("calendar_layer_destroy:before");
    layer_destroy(s_calendar_layer);
    MEMORY_LOG_HEAP("calendar_layer_destroy:after");
}
