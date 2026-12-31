#include "currency.h"
#include "i18n.h"
#include "month_calendar.h"
#include "network.h"
#include "settings.h"
#include "settings_store.h"
#include "weather.h"
#include <inkview.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BG_IMAGE_PATH "/mnt/ext1/applications/inkm_bg.png"
#define BG_OFFSET_Y 280

/* Available on the device firmware, absent from SDK_481 headers. */
extern void SetPanelInvert(int enabled) __attribute__((weak));
enum {
  HEADER_X = 40,
  HEADER_Y = 30,
  HEADER_HEIGHT = 195,
  HEADER_RIGHT_MARGIN = 40,
  CLOCK_WIDTH = 620,
  DATE_GAP = 10,
  DATE_Y = 30,
  DAY_HEIGHT = 100,
  DATE_LINE_HEIGHT = 50,
  WEATHER_HEIGHT = 270,
  CURRENCY_HEIGHT = 44,
  UPDATE_TIME_HEIGHT = 36,

  // Кнопки в заголовке (справа налево: шестерёнка, затем кнопка обновления)
  GEAR_BTN_SIZE = 70,
  GEAR_BTN_X_FROM_RIGHT = 55, // центр шестерёнки от правого края
  REFRESH_BTN_SIZE = 50,
  REFRESH_BTN_GAP = 20, // зазор между кнопками

  // Для режима без сети
  NO_CONNECTION_ICON_SIZE = 38,
  REFRESH_ICON_SIZE = 70
};

static ifont *clock_font = NULL;
static ifont *day_font = NULL;
static ifont *date_font = NULL;
static ifont *dayOfWeekCalendar = NULL;
static ifont *weather_temp_font = NULL;
static ifont *weather_meta_font = NULL;
static ifont *weather_footer_font = NULL;
static ifont *settings_font = NULL;
static ifont *settings_bold_font = NULL;

static ibitmap *bg_bitmap = NULL;

static int foreground_color = BLACK;
static int background_color = WHITE;

static int foreground = 0;
static int panel_visible = 0;
static int settings_visible = 0;
static int full_redraw = 1;
static int is_refreshing = 0;

static time_t last_update_time = 0;
static int last_drawn_mday = -1;
static int last_drawn_mon = -1;
static int last_drawn_year = -1;
static int last_net_connected = -1;

static WeatherSettings weather_settings = {.refresh_minutes = 30,
                                           .location_selected = 0};

static void update_clock(void);
static void trigger_data_update(void);
static void schedule_periodic_update(void);

static void draw_background(void) {
  if (bg_bitmap != NULL) {
    DrawBitmap(0, BG_OFFSET_Y, bg_bitmap);
  }
}

/* InkView translation keys follow tm_wday (Sunday first) and tm_mon. */
static const char *const weekdays[] = {"@Sunday",    "@Monday",   "@Tuesday",
                                       "@Wednesday", "@Thursday", "@Friday",
                                       "@Saturday"};

static const char *const months[] = {
    "@of_January",   "@of_February", "@of_March",    "@of_April",
    "@of_May",       "@of_June",     "@of_July",     "@of_August",
    "@of_September", "@of_October",  "@of_November", "@of_December"};

static void configure_weather_view(void) {
  weather_set_view(HEADER_X, HEADER_Y + HEADER_HEIGHT + 20,
                   ScreenWidth() - HEADER_X - HEADER_RIGHT_MARGIN,
                   WEATHER_HEIGHT, weather_temp_font, weather_meta_font,
                   weather_footer_font, foreground_color, background_color);
}

static void draw_clock(const char *text) {
  SetFont(clock_font, foreground_color);
  DrawTextRect(HEADER_X, HEADER_Y, CLOCK_WIDTH, HEADER_HEIGHT, text,
               ALIGN_LEFT | VALIGN_TOP);
}

static void draw_no_connection_icon(int x, int y, int size, int color) {
  // Рисуем три дуги Wi-Fi (символ сигнала)
  const int center_x = x + size / 2;
  const int center_y = y + size * 2 / 3;

  // Три концентрические дуги (Wi-Fi символ)
  for (int i = 1; i <= 3; i++) {
    const int radius = size / 4 * i;
    // Рисуем дугу от 210° до 330° (верхняя часть)
    for (int angle = 210; angle <= 330; angle += 5) {
      const double rad = angle * M_PI / 180.0;
      const int px = center_x + (int)(radius * cos(rad));
      const int py = center_y + (int)(radius * sin(rad));
      FillArea(px, py, 3, 3, color);
    }
  }

  // Центральная точка
  FillArea(center_x - 3, center_y - 3, 6, 6, color);

  // Перечеркивающая линия — диагональ через всю иконку (от угла к углу)
  // Небольшой отступ (4px) от краёв для аккуратного вида
  const int margin = 4;
  DrawLine(x + margin, y + margin, x + size - margin, y + size - margin, color);
  DrawLine(x + margin + 1, y + margin, x + size - margin + 1, y + size - margin,
           color);
  DrawLine(x + margin, y + margin + 1, x + size - margin, y + size - margin + 1,
           color);
}

static void draw_date(const struct tm *local) {
  const int date_x = HEADER_X + CLOCK_WIDTH + DATE_GAP;
  const int date_width = ScreenWidth() - date_x - HEADER_RIGHT_MARGIN;
  char day[3];

  snprintf(day, sizeof(day), "%02d", local->tm_mday);

  SetFont(day_font, foreground_color);
  DrawTextRect(date_x, DATE_Y, date_width, DAY_HEIGHT, day,
               ALIGN_LEFT | VALIGN_TOP);

  SetFont(date_font, foreground_color);
  DrawTextRect(date_x, DATE_Y + DAY_HEIGHT, date_width, DATE_LINE_HEIGHT,
               GetLangText(months[local->tm_mon]), ALIGN_LEFT | VALIGN_TOP);

  DrawTextRect(date_x, DATE_Y + DAY_HEIGHT + DATE_LINE_HEIGHT, date_width,
               DATE_LINE_HEIGHT, GetLangText(weekdays[local->tm_wday]),
               ALIGN_LEFT | VALIGN_TOP);
}

static void draw_battery(void) {
  int battery = GetBatteryPower();
  char battery_text[16];

  if (battery >= 0 && battery <= 100) {
    snprintf(battery_text, sizeof(battery_text), "%d%%", battery);
  } else {
    fprintf(stderr, "Unexpected battery level: %d\n", battery);
    snprintf(battery_text, sizeof(battery_text), "N/A");
  }

  /* Anchor the percentage to the right edge and place the icon beside it. */
  SetFont(date_font, foreground_color);
  const int right = ScreenWidth() - 20;
  const int text_width = StringWidth(battery_text);
  const int text_x = right - text_width;
  const int battery_y = DATE_Y + (DAY_HEIGHT - DATE_LINE_HEIGHT) / 2;

  DrawTextRect(text_x, battery_y, text_width, DATE_LINE_HEIGHT, battery_text,
               ALIGN_RIGHT | VALIGN_MIDDLE);

  const int icon_width = 48;
  const int icon_height = 24;
  const int icon_x = text_x - 12 - icon_width - 4;
  const int icon_y = battery_y + (DATE_LINE_HEIGHT - icon_height) / 2;

  /* Two outlines form a two-pixel border; the small block is the terminal. */
  DrawRect(icon_x, icon_y, icon_width, icon_height, foreground_color);
  DrawRect(icon_x + 1, icon_y + 1, icon_width - 2, icon_height - 2,
           foreground_color);

  FillArea(icon_x + icon_width, icon_y + 7, 4, 10, foreground_color);

  if (battery > 0 && battery <= 100) {
    int fill_width = (icon_width - 8) * battery / 100;
    if (fill_width > 0) {
      FillArea(icon_x + 4, icon_y + 4, fill_width, icon_height - 8,
               foreground_color);
    }
  }
}

static void draw_settings_icon(void) {
  const int x = ScreenWidth() - 55;
  const int y = DATE_Y + DAY_HEIGHT + 25;

  /* Eight teeth around the gear, relative to its center. */
  static const int points[][2] = {
      {28, -6},  {28, 6},    {21, 6},    {19, 11},   {24, 16},   {16, 24},
      {11, 19},  {6, 21},    {6, 28},    {-6, 28},   {-6, 21},   {-11, 19},
      {-16, 24}, {-24, 16},  {-19, 11},  {-21, 6},   {-28, 6},   {-28, -6},
      {-21, -6}, {-19, -11}, {-24, -16}, {-16, -24}, {-11, -19}, {-6, -21},
      {-6, -28}, {6, -28},   {6, -21},   {11, -19},  {16, -24},  {24, -16},
      {19, -11}, {21, -6}};

  /* Use the same 3x3 brush as the weather icons. */
  for (int dx = -1; dx <= 1; ++dx) {
    for (int dy = -1; dy <= 1; ++dy) {
      for (int i = 0; i < 32; ++i) {
        const int next = (i + 1) % 32;
        DrawLine(x + points[i][0] + dx, y + points[i][1] + dy,
                 x + points[next][0] + dx, y + points[next][1] + dy,
                 foreground_color);
      }

      DrawCircle(x + dx, y + dy, 8, foreground_color);
    }
  }
}
static void draw_refresh_icon(int x, int y, int size, int color) {
  // Рисуем круговую стрелку (символ обновления)
  const int center_x = x + size / 2;
  const int center_y = y + size / 2;
  const int radius = size / 2 - 3;

  // Круговая стрелка (примерно 270° дуги, от 30° до 300°)
  for (int angle = 30; angle <= 300; angle += 3) {
    const double rad = angle * M_PI / 180.0;
    const int px = center_x + (int)(radius * cos(rad));
    const int py = center_y + (int)(radius * sin(rad));
    FillArea(px, py, 2, 2, color);
  }

  // === Стрелка в конце дуги (заполненный треугольник) ===
  const double tip_angle = 300 * M_PI / 180.0;
  const int tip_x = center_x + (int)(radius * cos(tip_angle));
  const int tip_y = center_y + (int)(radius * sin(tip_angle));

  // Направление "назад" по дуге (противоположно движению по часовой стрелке)
  const double back_angle = tip_angle - M_PI / 2;
  const int back_x = (int)(cos(back_angle) * 100);
  const int back_y = (int)(sin(back_angle) * 100);

  // Длина и ширина стрелки
  const int arrow_len = 10;
  const int arrow_width = 7;

  // Основание стрелки
  const int base_x = tip_x + back_x * arrow_len / 100;
  const int base_y = tip_y + back_y * arrow_len / 100;

  // Рисуем заполненный треугольник горизонтальными линиями
  for (int i = 0; i <= arrow_len; i++) {
    const double t = (double)i / arrow_len;
    const int cx = (int)(tip_x + (base_x - tip_x) * t);
    const int cy = (int)(tip_y + (base_y - tip_y) * t);
    const int half_width = (int)(arrow_width * t / 2);

    // Горизонтальная линия в этой точке
    FillArea(cx - half_width, cy, half_width * 2 + 1, 2, color);
  }
}

static void get_header_buttons_pos(int *gear_cx, int *gear_cy, int *refresh_cx,
                                   int *refresh_cy) {
  const int screen_w = ScreenWidth();
  *gear_cx = screen_w - GEAR_BTN_X_FROM_RIGHT;
  *gear_cy = DATE_Y + DAY_HEIGHT + 25;
  *refresh_cx =
      *gear_cx - GEAR_BTN_SIZE / 2 - REFRESH_BTN_GAP - REFRESH_BTN_SIZE / 2;
  *refresh_cy = *gear_cy;
}

static void draw_header_refresh_button(void) {
  int gear_cx, gear_cy, refresh_cx, refresh_cy;
  get_header_buttons_pos(&gear_cx, &gear_cy, &refresh_cx, &refresh_cy);

  // Рисуем круговую стрелку в центре кнопки
  draw_refresh_icon(refresh_cx - REFRESH_BTN_SIZE / 2,
                    refresh_cy - REFRESH_BTN_SIZE / 2, REFRESH_BTN_SIZE,
                    foreground_color);
}

static void draw_last_update_time(int x, int y, int w) {
  if (last_update_time <= 0 || weather_footer_font == NULL) {
    return;
  }

  struct tm tm_upd;
  if (localtime_r(&last_update_time, &tm_upd) == NULL) {
    return;
  }

  char buf[64];
  snprintf(buf, sizeof(buf), "Обновлено: %02d.%02d %02d:%02d", tm_upd.tm_mday,
           tm_upd.tm_mon + 1, tm_upd.tm_hour, tm_upd.tm_min);

  SetFont(weather_footer_font, foreground_color);
  DrawTextRect(x, y, w, UPDATE_TIME_HEIGHT, buf, ALIGN_RIGHT | VALIGN_TOP);
}

static void draw_header(const char *time_text, const struct tm *local) {
  const int header_width = ScreenWidth() - HEADER_X - HEADER_RIGHT_MARGIN;
  const int screen_h = ScreenHeight();

  if (full_redraw) {
    ClearScreen();
    draw_background();

    draw_clock(time_text);
    draw_date(local);
    draw_battery();
    draw_settings_icon();
    draw_header_refresh_button();

    const int y_btm_time = DATE_Y + DAY_HEIGHT + DATE_LINE_HEIGHT;
    const int net_connected = is_network_connected();

    // === ВСЕГДА рисуем кешированные данные, если они есть ===
    if (weather_settings.location_selected && weather_has_cached_data()) {
      configure_weather_view();
      weather_draw();
    }
    {
      CurrencyRates dummy;
      if (currency_get_rates(&dummy)) {
        currency_draw(HEADER_X, y_btm_time, header_width, weather_footer_font,
                      foreground_color);
      }
    }

    // === Иконка "Нет связи" в области данных (рядом с погодой/курсами) ===
    // Компактная иконка Wi-Fi слева от дня недели
    if (!net_connected) {
      const int date_x = HEADER_X + CLOCK_WIDTH + DATE_GAP;
      const int wifi_y = DATE_Y + DAY_HEIGHT + DATE_LINE_HEIGHT +
                         (DATE_LINE_HEIGHT - NO_CONNECTION_ICON_SIZE) / 2;
      const int wifi_x =
          date_x - NO_CONNECTION_ICON_SIZE - 10; // 10px отступ слева от текста
      draw_no_connection_icon(wifi_x, wifi_y, NO_CONNECTION_ICON_SIZE,
                              foreground_color);
    }

    draw_last_update_time(HEADER_X, y_btm_time + UPDATE_TIME_HEIGHT + 15, header_width);

    // Локальный календарь на текущий месяц, прижатый к нижнему краю
    const int cal_h = 520;
    const int bottom_margin = 30;
    const int min_cal_y = HEADER_Y + UPDATE_TIME_HEIGHT + 5;
    int cal_y = screen_h - bottom_margin - cal_h;
    if (cal_y < min_cal_y) {
      cal_y = min_cal_y;
    }

    month_calendar_draw(
        HEADER_X, cal_y, header_width, screen_h - bottom_margin - cal_y, local,
        settings_bold_font != NULL ? settings_bold_font : date_font, date_font,
        dayOfWeekCalendar != NULL ? dayOfWeekCalendar : date_font,
        foreground_color, background_color);

    if (panel_visible) {
      if (SetPanelInvert != NULL) {
        SetPanelInvert(background_color == BLACK);
      } else {
        fprintf(stderr, "Panel: SetPanelInvert is unavailable\n");
      }
      DrawPanel(NULL, "", "Clock", -1);
    }
    FullUpdate();
    full_redraw = 0;
  } else {
    // === ЧАСТИЧНОЕ ОБНОВЛЕНИЕ (только смена минуты) ===
    // Очищаем ТОЛЬКО область часов, не трогая валюту и дату
    const int clock_height = 150;
    FillArea(HEADER_X, HEADER_Y, CLOCK_WIDTH, clock_height, background_color);
    draw_clock(time_text);
    PartialUpdate(HEADER_X, HEADER_Y, CLOCK_WIDTH, clock_height);
  }
}

static void schedule_clock_timer(void) {
  ClearTimer(update_clock);
  if (!foreground || settings_visible) {
    return;
  }

  const time_t now = time(NULL);
  int delay_ms = (60 - (int)(now % 60)) * 1000;
  if (delay_ms < 1000) {
    delay_ms = 60000;
  }
  SetHardTimer("clock-tick", update_clock, delay_ms);
}

static void update_clock(void) {
  if (!foreground || settings_visible) {
    return;
  }

  const time_t now = time(NULL);
  struct tm local_time;
  if (localtime_r(&now, &local_time) == NULL) {
    return;
  }

  if (local_time.tm_mday != last_drawn_mday ||
      local_time.tm_mon != last_drawn_mon ||
      local_time.tm_year != last_drawn_year) {
    full_redraw = 1;
    last_drawn_mday = local_time.tm_mday;
    last_drawn_mon = local_time.tm_mon;
    last_drawn_year = local_time.tm_year;
  }

  const int net_now = is_network_connected();
  if (net_now != last_net_connected) {
    full_redraw = 1;
    last_net_connected = net_now;
  }

  char text[16];
  snprintf(text, sizeof(text), "%02d:%02d", local_time.tm_hour,
           local_time.tm_min);

  draw_header(text, &local_time);
  schedule_clock_timer();
}

static void on_currency_updated(void) {
  if (foreground && !settings_visible) {
    full_redraw = 1;
    update_clock();
  }
}

static void reset_refresh_flag(void) { is_refreshing = 0; }

static void trigger_data_update(void) {
  if (is_refreshing) {
    return;
  }
  // Тихая проверка: если сети нет, просто рисуем "Нет связи"
  // без попыток системного подключения (которые могут вызвать диалог)
  if (!is_network_connected()) {
    full_redraw = 1;
    update_clock();
    return;
  }

  is_refreshing = 1;
  last_update_time = time(NULL);

  if (weather_settings.location_selected) {
    weather_refresh();
  }
  currency_update();

  SetHardTimer("refresh-reset", reset_refresh_flag, 30000);
  full_redraw = 1;
  update_clock();
}

static void force_update_with_connection(void) {
  if (is_refreshing) {
    return;
  }

  // Пытаемся подключиться к сети (может вызвать системный диалог)
  if (!ensure_network_connected()) {
    // Если не удалось подключиться, просто перерисовываем
    full_redraw = 1;
    update_clock();
    return;
  }

  // Сеть подключена, обновляем данные
  is_refreshing = 1;
  last_update_time = time(NULL);

  if (weather_settings.location_selected) {
    weather_refresh();
  }
  currency_update();

  SetHardTimer("refresh-reset", reset_refresh_flag, 30000);
  full_redraw = 1;
  update_clock();
}

static void periodic_data_update(void) {
  if (foreground && !settings_visible) {
    trigger_data_update();
  }
  schedule_periodic_update();
}

static void schedule_periodic_update(void) {
  ClearTimer(periodic_data_update);
  if (weather_settings.refresh_minutes <= 0) {
    return;
  }
  SetHardTimer("data-periodic-update", periodic_data_update,
               weather_settings.refresh_minutes * 60 * 1000);
}

static void apply_weather_settings(void) {
  if (!weather_settings.location_selected) {
    return;
  }

  weather_configure(weather_settings.latitude, weather_settings.longitude,
                    weather_settings.timezone, weather_settings.city,
                    weather_settings.refresh_minutes);
  configure_weather_view();
  weather_set_active(foreground && !settings_visible);
}

static void apply_language_settings(void) {
  if (weather_settings.language[0] == '\0' ||
      strcmp(weather_settings.language, "auto") == 0) {
    i18n_set_language(i18n_detect_system_language());
  } else {
    i18n_set_language(weather_settings.language);
  }
}

static void toggle_fullscreen(void) {
  panel_visible = !panel_visible;
  SetPanelType(panel_visible ? PANEL_ENABLED : PANEL_DISABLED);
  full_redraw = 1;
  update_clock();
}

static void open_settings(void) {
  settings_visible = 1;
  ClearTimer(update_clock);
  weather_set_active(0);
  settings_begin(&weather_settings);
  settings_draw(settings_font, foreground_color, background_color);
}

static void close_settings(int saved) {
  settings_visible = 0;
  if (saved) {
    const WeatherSettings *draft = settings_get_draft();
    if (draft != NULL) {
      weather_settings = *draft;
      settings_store_save(&weather_settings);
      apply_weather_settings();
      apply_language_settings();
      schedule_periodic_update();
    }
  } else {
    weather_set_active(foreground);
  }

  full_redraw = 1;
  update_clock();
  if (saved) {
    trigger_data_update();
  }
}

static void handle_pointer_up(int x, int y) {
  if (settings_visible) {
    const SettingsAction action = settings_handle_tap(x, y);
    if (action == SETTINGS_SAVE) {
      close_settings(1);
    } else if (action == SETTINGS_CANCEL) {
      close_settings(0);
    }
    return;
  }

  int gear_cx, gear_cy, refresh_cx, refresh_cy;
  get_header_buttons_pos(&gear_cx, &gear_cy, &refresh_cx, &refresh_cy);

  /* Кнопка обновления (всегда в заголовке слева от шестерёнки) */
  // Зона нажатия чуть больше визуальной кнопки для удобства
  const int refresh_hit_padding = 10;
  if (x >= refresh_cx - REFRESH_BTN_SIZE / 2 - refresh_hit_padding &&
      x < refresh_cx + REFRESH_BTN_SIZE / 2 + refresh_hit_padding &&
      y >= refresh_cy - REFRESH_BTN_SIZE / 2 - refresh_hit_padding &&
      y < refresh_cy + REFRESH_BTN_SIZE / 2 + refresh_hit_padding) {
    if (is_network_connected()) {
      trigger_data_update();
    } else {
      force_update_with_connection();
    }
    return;
  }

  /* Кнопка настроек (шестерёнка) */
  if (x >= gear_cx - GEAR_BTN_SIZE / 2 && x < gear_cx + GEAR_BTN_SIZE / 2 &&
      y >= gear_cy - GEAR_BTN_SIZE / 2 && y < gear_cy + GEAR_BTN_SIZE / 2) {
    open_settings();
    return;
  }

  /* Тап по иконке обновления внутри виджета погоды */
  if (weather_settings.location_selected && weather_handle_tap(x, y)) {
    if (is_network_connected()) {
      trigger_data_update();
    } else {
      force_update_with_connection();
    }
    return;
  }

  /* Тап по свободному месту экрана — переключение полноэкранного режима */
  toggle_fullscreen();
}

static void init_fonts(void) {
  clock_font = OpenFont("Roboto-Bold", 140, 1);
  if (clock_font == NULL) {
    clock_font = OpenFont("Roboto", 140, 1);
  }
  date_font = OpenFont("Roboto", 44, 1);
  if (date_font == NULL) {
    fprintf(stderr, "Cannot open date font\n");
    CloseApp();
    return;
  }
  dayOfWeekCalendar = OpenFont("Roboto-Bold", 44, 1);
  if (dayOfWeekCalendar == NULL) {
    fprintf(stderr, "Cannot open dayOfWeekCalendar font\n");
    CloseApp();
    return;
  }

  day_font = OpenFont("Roboto", 100, 1);
  if (day_font == NULL) {
    fprintf(stderr, "Cannot open day font\n");
    CloseApp();
    return;
  }

  weather_temp_font = OpenFont("Roboto-Bold", 84, 1);
  if (weather_temp_font == NULL) {
    fprintf(stderr, "Cannot open weather_temp_font font\n");
    CloseApp();
    return;
  }
  weather_meta_font = OpenFont("Roboto", 32, 1);
  weather_footer_font = OpenFont("Roboto", 28, 1);
  settings_font = OpenFont("Roboto", 32, 1);
  settings_bold_font = OpenFont("Roboto-Bold", 36, 1);
}

static void free_fonts(void) {
  if (clock_font)
    CloseFont(clock_font);
  if (day_font)
    CloseFont(day_font);
  if (date_font)
    CloseFont(date_font);
  if (dayOfWeekCalendar)
    CloseFont(dayOfWeekCalendar);
  if (weather_temp_font)
    CloseFont(weather_temp_font);
  if (weather_meta_font)
    CloseFont(weather_meta_font);
  if (weather_footer_font)
    CloseFont(weather_footer_font);
  if (settings_font)
    CloseFont(settings_font);
  if (settings_bold_font)
    CloseFont(settings_bold_font);
}

static int main_handler(int type, int par1, int par2) {
  switch (type) {
  case EVT_INIT:
    SetPanelType(PANEL_DISABLED);
    panel_visible = 0;
    init_fonts();
    bg_bitmap = LoadPNG(BG_IMAGE_PATH, 1);

    currency_set_callback(on_currency_updated);

    if (settings_store_load(&weather_settings) == 1) {
      apply_weather_settings();
      apply_language_settings();
    } else {
      // Если настройки не загружены, определяем системный язык
      i18n_set_language(i18n_detect_system_language());
    }
    // Читаем время последнего обновления из кеша погоды
    time_t weather_upd = weather_get_last_update_time();
    if (weather_upd > last_update_time) {
      last_update_time = weather_upd;
    }

    schedule_periodic_update();
    break;

  case EVT_SHOW:
  case EVT_FOREGROUND:
    foreground = 1;
    if (!weather_settings.location_selected) {
      open_settings();
    } else if (settings_visible) {
      settings_draw(settings_font, foreground_color, background_color);
    } else {
      weather_set_active(1);
      full_redraw = 1;
      update_clock();
      if (last_update_time == 0) {
        trigger_data_update();
      }
    }
    break;

  case EVT_BACKGROUND:
    foreground = 0;
    ClearTimer(update_clock);
    weather_set_active(0);
    break;

  case EVT_POINTERUP:
    handle_pointer_up(par1, par2);
    break;

  case EVT_KEYPRESS:
    if (par1 == IV_KEY_BACK || par1 == IV_KEY_MENU) {
      if (settings_visible && weather_settings.location_selected) {
        close_settings(0);
      } else {
        CloseApp();
      }
    }
    break;

  case EVT_EXIT:
    ClearTimer(update_clock);
    ClearTimer(periodic_data_update);
    ClearTimer(reset_refresh_flag);
    weather_shutdown();
    currency_shutdown();
    if (bg_bitmap != NULL) {
      free(bg_bitmap);
      bg_bitmap = NULL;
    }
    free_fonts();
    break;

  default:
    break;
  }

  return 0;
}

int main(void) {
  InkViewMain(main_handler);
  return 0;
}