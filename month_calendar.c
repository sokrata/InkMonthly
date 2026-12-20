#include "month_calendar.h"
#include <stdio.h>

static const char *const month_names[] = {
    "Январь", "Февраль", "Март",     "Апрель",  "Май",    "Июнь",
    "Июль",   "Август",  "Сентябрь", "Октябрь", "Ноябрь", "Декабрь"};

static const char *const weekday_short[] = {"Пн", "Вт", "Ср", "Чт",
                                            "Пт", "Сб", "Вс"};

static int days_in_month(int year, int month) {
  static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (month == 1) {
    const int leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    return leap ? 29 : 28;
  }
  return days[month];
}

/* Возвращает день недели для 1-го числа месяца: 0 = Пн ... 6 = Вс. */
static int first_weekday_mon0(int year, int month) {
  struct tm first = {0};
  first.tm_year = year - 1900;
  first.tm_mon = month;
  first.tm_mday = 1;
  first.tm_hour = 12;
  mktime(&first);
  return (first.tm_wday + 6) % 7;
}

void month_calendar_draw(int x, int y, int width, int height,
                         const struct tm *today, ifont *header_font,
                         ifont *day_font, ifont *dayOfWeekCalendar_font,
                         int foreground_color, int background_color) {
  if (today == NULL || width <= 0 || height <= 0) {
    return;
  }

  const int year = today->tm_year + 1900;
  const int month = today->tm_mon;
  const int cur_day = today->tm_mday;
  const int total_days = days_in_month(year, month);
  const int start_col = first_weekday_mon0(year, month);

  const int title_h = 56;
  const int wday_h = 44;
  const int col_w = width / 7;
  const int grid_y = y + title_h + wday_h + 10;
  int row_h = (height - title_h - wday_h - 10) / 6;
  if (row_h > 90) {
    row_h = 90;
  }
  if (row_h < 40) {
    row_h = 40;
  }

  /* Заголовок: Месяц Год */
  char title[64];
  snprintf(title, sizeof(title), "%s %d", month_names[month], year);
  SetFont(header_font, foreground_color);
  DrawTextRect(x, y, width, title_h, title, ALIGN_CENTER | VALIGN_MIDDLE);

  /* Разделительная линия */
  DrawLine(x + 20, y + title_h, x + width - 20, y + title_h, foreground_color);

  /* Дни недели: Пн..Вс */
  SetFont(dayOfWeekCalendar_font, foreground_color);
  for (int col = 0; col < 7; ++col) {
    DrawTextRect(x + col * col_w, y + title_h + 4, col_w, wday_h,
                 weekday_short[col], ALIGN_CENTER | VALIGN_MIDDLE);
  }

  SetFont(day_font, foreground_color);
  /* Сетка чисел месяца */
  for (int day = 1; day <= total_days; ++day) {
    const int idx = start_col + (day - 1);
    const int row = idx / 7;
    const int col = idx % 7;
    const int cell_x = x + col * col_w;
    const int cell_y = grid_y + row * row_h;

    char num[4];
    snprintf(num, sizeof(num), "%d", day);

    if (day == cur_day) {
      /* Выделение сегодняшнего дня контрастным квадратом */
      const int box = (row_h < col_w ? row_h : col_w) - 12;
      const int bx = cell_x + (col_w - box) / 2;
      const int by = cell_y + (row_h - box) / 2;
      FillArea(bx, by, box, box, foreground_color);
      SetFont(day_font, background_color);
      DrawTextRect(cell_x, cell_y, col_w, row_h, num,
                   ALIGN_CENTER | VALIGN_MIDDLE);
      SetFont(day_font, foreground_color);
    } else {
      DrawTextRect(cell_x, cell_y, col_w, row_h, num,
                   ALIGN_CENTER | VALIGN_MIDDLE);
    }
  }
}