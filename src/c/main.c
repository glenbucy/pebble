#include <pebble.h>

// Settings keys for persist storage
#define SETTINGS_KEY_TIME_FORMAT 0
#define SETTINGS_KEY_STEP_GOAL 1

// AppMessage keys
#define MESSAGE_KEY_TIME_FORMAT 0
#define MESSAGE_KEY_STEP_GOAL 1

static Window *s_main_window;
static TextLayer *s_time_layer;
static TextLayer *s_seconds_layer;
static TextLayer *s_date_layer;
static TextLayer *s_steps_layer;
static TextLayer *s_battery_layer;
static Layer *s_progress_layer;
static Layer *s_battery_icon_layer;
static Layer *s_divider_layer;
static int32_t s_steps = 0;
static uint8_t s_battery_level = 100;
static int32_t s_step_goal = 10000; // Daily step goal (user configurable)
static int8_t s_time_format_pref = -1; // -1 = use system, 0 = 12h, 1 = 24h

static void update_time() {
  // Get a tm structure
  time_t temp = time(NULL);
  struct tm *tick_time = localtime(&temp);

  // Write the current hours and minutes into a buffer
  // Use user preference if set, otherwise use system default
  static char s_buffer[8];
  bool use_24h = (s_time_format_pref == -1) ? clock_is_24h_style() : (s_time_format_pref == 1);
  strftime(s_buffer, sizeof(s_buffer), use_24h ? "%H:%M" : "%I:%M", tick_time);

  // Display this time on the TextLayer
  text_layer_set_text(s_time_layer, s_buffer);
  
  // Write seconds into a buffer
  static char s_seconds_buffer[4];
  strftime(s_seconds_buffer, sizeof(s_seconds_buffer), " %S", tick_time);
  text_layer_set_text(s_seconds_layer, s_seconds_buffer);
  
  // Update date
  static char s_date_buffer[16];
  strftime(s_date_buffer, sizeof(s_date_buffer), "%a %b %d", tick_time);
  text_layer_set_text(s_date_layer, s_date_buffer);
}

static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  update_time();
}

static void progress_layer_update_proc(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);
  
  // Draw background (empty progress bar)
  graphics_context_set_fill_color(ctx, GColorLightGray);
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);
  
  // Calculate progress width based on steps
  int16_t progress_width = (bounds.size.w * s_steps) / s_step_goal;
  if (progress_width > bounds.size.w) {
    progress_width = bounds.size.w;
  }
  
  // Draw filled progress bar
  if (progress_width > 0) {
    GRect progress_rect = GRect(0, 0, progress_width, bounds.size.h);
    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, progress_rect, 0, GCornerNone);
  }
}

static void battery_icon_layer_update_proc(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);
  
  // Draw battery outline (rectangle with a small protrusion on the right)
  graphics_context_set_stroke_color(ctx, GColorBlack);
  graphics_context_set_stroke_width(ctx, 2);
  
  // Main battery body
  GRect battery_body = GRect(0, 2, bounds.size.w - 4, bounds.size.h - 4);
  graphics_draw_rect(ctx, battery_body);
  
  // Battery terminal (right side)
  GRect terminal = GRect(bounds.size.w - 4, 4, 2, bounds.size.h - 8);
  graphics_fill_rect(ctx, terminal, 0, GCornerNone);
  
  // Fill battery based on level
  if (s_battery_level > 0) {
    int16_t fill_width = ((bounds.size.w - 6) * s_battery_level) / 100;
    if (fill_width > 0) {
      GRect fill_rect = GRect(2, 4, fill_width, bounds.size.h - 8);
      graphics_context_set_fill_color(ctx, GColorBlack);
      graphics_fill_rect(ctx, fill_rect, 0, GCornerNone);
    }
  }
}

static void divider_layer_update_proc(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);
  
  // Draw horizontal line across the screen
  graphics_context_set_stroke_color(ctx, GColorBlack);
  graphics_context_set_stroke_width(ctx, 1);
  
  // Draw line from left to right edge
  graphics_draw_line(ctx, GPoint(0, bounds.size.h / 2), GPoint(bounds.size.w, bounds.size.h / 2));
}

static void update_battery_display() {
  static char s_battery_buffer[8];
  snprintf(s_battery_buffer, sizeof(s_battery_buffer), "%d%%", s_battery_level);
  text_layer_set_text(s_battery_layer, s_battery_buffer);
  layer_mark_dirty(s_battery_icon_layer);
}

static void battery_state_handler(BatteryChargeState charge_state) {
  s_battery_level = charge_state.charge_percent;
  update_battery_display();
}

static void update_steps_display() {
  static char s_steps_buffer[16];
  snprintf(s_steps_buffer, sizeof(s_steps_buffer), "%ld steps", s_steps);
  text_layer_set_text(s_steps_layer, s_steps_buffer);
}

static void health_handler(HealthEventType event, void *context) {
  if (event == HealthEventMovementUpdate) {
    // Get current step count
    HealthValue steps = health_service_sum_today(HealthMetricStepCount);
    s_steps = (int32_t)steps;
    
    // Update steps display
    update_steps_display();
    
    // Mark progress layer for redraw
    layer_mark_dirty(s_progress_layer);
  }
}

static void main_window_load(Window *window) {
  // Get information about the Window
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  // Create battery icon layer at the top left (centered vertically with text)
  s_battery_icon_layer = layer_create(
      GRect(2, PBL_IF_ROUND_ELSE(20, 15), 20, 12));
  layer_set_update_proc(s_battery_icon_layer, battery_icon_layer_update_proc);
  
  // Create battery percentage TextLayer at the top left (next to icon)
  s_battery_layer = text_layer_create(
      GRect(24, PBL_IF_ROUND_ELSE(18, 13), 40, 15));
  text_layer_set_background_color(s_battery_layer, GColorClear);
  text_layer_set_text_color(s_battery_layer, GColorBlack);
  text_layer_set_text(s_battery_layer, "100%");
  text_layer_set_font(s_battery_layer, fonts_get_system_font(FONT_KEY_GOTHIC_14));
  text_layer_set_text_alignment(s_battery_layer, GTextAlignmentLeft);

  // Create date TextLayer at the top right (same line as battery)
  s_date_layer = text_layer_create(
      GRect(0, PBL_IF_ROUND_ELSE(18, 13), bounds.size.w, 15));
  text_layer_set_background_color(s_date_layer, GColorClear);
  text_layer_set_text_color(s_date_layer, GColorBlack);
  text_layer_set_text(s_date_layer, "Mon Jan 01");
  text_layer_set_font(s_date_layer, fonts_get_system_font(FONT_KEY_GOTHIC_14));
  text_layer_set_text_alignment(s_date_layer, GTextAlignmentRight);

  // Create horizontal divider line under battery and date (with 1px padding above)
  s_divider_layer = layer_create(
      GRect(0, PBL_IF_ROUND_ELSE(34, 29), bounds.size.w, 1));
  layer_set_update_proc(s_divider_layer, divider_layer_update_proc);

  // Create the TextLayer with specific bounds (time centered, seconds below)
  // Doubled the size - using largest font and increased layer height
  s_time_layer = text_layer_create(
      GRect(0, PBL_IF_ROUND_ELSE(60, 55), bounds.size.w, 70));

  // Improve the layout to be more like a watchface
  text_layer_set_background_color(s_time_layer, GColorClear);
  text_layer_set_text_color(s_time_layer, GColorBlack);
  text_layer_set_text(s_time_layer, "00:00");
  text_layer_set_font(s_time_layer, fonts_get_system_font(FONT_KEY_BITHAM_42_BOLD));
  text_layer_set_text_alignment(s_time_layer, GTextAlignmentCenter);

  // Create seconds TextLayer (half the size, positioned directly below time)
  s_seconds_layer = text_layer_create(
      GRect(0, PBL_IF_ROUND_ELSE(100, 100), bounds.size.w, 30));
  text_layer_set_background_color(s_seconds_layer, GColorClear);
  text_layer_set_text_color(s_seconds_layer, GColorBlack);
  text_layer_set_text(s_seconds_layer, " 00");
  text_layer_set_font(s_seconds_layer, fonts_get_system_font(FONT_KEY_GOTHIC_18));
  text_layer_set_text_alignment(s_seconds_layer, GTextAlignmentCenter);

  // Create steps TextLayer above progress bar
  // Position it with enough space above the progress bar
  s_steps_layer = text_layer_create(
      GRect(0, PBL_IF_ROUND_ELSE(bounds.size.h - 30, bounds.size.h - 30), bounds.size.w, 15));
  text_layer_set_background_color(s_steps_layer, GColorClear);
  text_layer_set_text_color(s_steps_layer, GColorBlack);
  text_layer_set_text(s_steps_layer, "0 steps");
  text_layer_set_font(s_steps_layer, fonts_get_system_font(FONT_KEY_GOTHIC_14));
  text_layer_set_text_alignment(s_steps_layer, GTextAlignmentCenter);

  // Create progress bar layer at the bottom for step counter (with 5px space below)
  // Progress bar: 8px height, positioned 13px from bottom (8px + 5px space)
  s_progress_layer = layer_create(
      GRect(0, PBL_IF_ROUND_ELSE(bounds.size.h - 13, bounds.size.h - 13), bounds.size.w, 8));
  layer_set_update_proc(s_progress_layer, progress_layer_update_proc);

  // Add it as a child layer to the Window's root layer
  layer_add_child(window_layer, s_battery_icon_layer);
  layer_add_child(window_layer, text_layer_get_layer(s_battery_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_date_layer));
  layer_add_child(window_layer, s_divider_layer);
  layer_add_child(window_layer, text_layer_get_layer(s_time_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_seconds_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_steps_layer));
  layer_add_child(window_layer, s_progress_layer);
}

static void main_window_unload(Window *window) {
  // Destroy TextLayer
  text_layer_destroy(s_time_layer);
  text_layer_destroy(s_seconds_layer);
  text_layer_destroy(s_date_layer);
  text_layer_destroy(s_steps_layer);
  text_layer_destroy(s_battery_layer);
  
  // Destroy layers
  layer_destroy(s_progress_layer);
  layer_destroy(s_battery_icon_layer);
  layer_destroy(s_divider_layer);
}

// AppMessage handlers
static void inbox_received_callback(DictionaryIterator *iterator, void *context) {
  // Read settings from JavaScript config page
  Tuple *time_format_tuple = dict_find(iterator, MESSAGE_KEY_TIME_FORMAT);
  if (time_format_tuple) {
    s_time_format_pref = (int8_t)time_format_tuple->value->int32;
    persist_write_int(SETTINGS_KEY_TIME_FORMAT, s_time_format_pref);
    update_time();
  }
  
  Tuple *step_goal_tuple = dict_find(iterator, MESSAGE_KEY_STEP_GOAL);
  if (step_goal_tuple) {
    s_step_goal = step_goal_tuple->value->int32;
    persist_write_int(SETTINGS_KEY_STEP_GOAL, s_step_goal);
    layer_mark_dirty(s_progress_layer);
  }
}

static void inbox_dropped_callback(AppMessageResult reason, void *context) {
  APP_LOG(APP_LOG_LEVEL_ERROR, "Message dropped!");
}

static void outbox_failed_callback(DictionaryIterator *iterator, AppMessageResult reason, void *context) {
  APP_LOG(APP_LOG_LEVEL_ERROR, "Outbox send failed!");
}

static void outbox_sent_callback(DictionaryIterator *iterator, void *context) {
  APP_LOG(APP_LOG_LEVEL_INFO, "Outbox send success!");
}

static void init() {
  // Load saved settings
  if (persist_exists(SETTINGS_KEY_TIME_FORMAT)) {
    s_time_format_pref = (int8_t)persist_read_int(SETTINGS_KEY_TIME_FORMAT);
  }
  if (persist_exists(SETTINGS_KEY_STEP_GOAL)) {
    s_step_goal = persist_read_int(SETTINGS_KEY_STEP_GOAL);
  }

  // Create main Window element and assign to pointer
  s_main_window = window_create();

  // Set handlers to manage the elements inside the Window
  window_set_window_handlers(s_main_window, (WindowHandlers) {
    .load = main_window_load,
    .unload = main_window_unload
  });

  // Show the Window on the watch, with animated=true
  window_stack_push(s_main_window, true);

  // Make sure the time is displayed from the start
  update_time();

  // Register with TickTimerService (update every second for seconds display)
  tick_timer_service_subscribe(SECOND_UNIT, tick_handler);
  
  // Initialize health service for step counter
  health_service_events_subscribe(health_handler, NULL);
  
  // Get initial step count
  HealthValue steps = health_service_sum_today(HealthMetricStepCount);
  s_steps = (int32_t)steps;
  update_steps_display();
  layer_mark_dirty(s_progress_layer);
  
  // Initialize battery service
  battery_state_service_subscribe(battery_state_handler);
  
  // Get initial battery level
  BatteryChargeState charge_state = battery_state_service_peek();
  s_battery_level = charge_state.charge_percent;
  update_battery_display();
  
  // Register AppMessage handlers for JavaScript config page
  app_message_register_inbox_received(inbox_received_callback);
  app_message_register_inbox_dropped(inbox_dropped_callback);
  app_message_register_outbox_failed(outbox_failed_callback);
  app_message_register_outbox_sent(outbox_sent_callback);
  
  // Open AppMessage
  const uint32_t inbox_size = 128;
  const uint32_t outbox_size = 128;
  app_message_open(inbox_size, outbox_size);
}

static void deinit() {
  // Destroy Window
  window_destroy(s_main_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}

