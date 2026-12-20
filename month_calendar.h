#ifndef MONTH_CALENDAR_H
#define MONTH_CALENDAR_H

#include <inkview.h>
#include <time.h>

void month_calendar_draw(int x, int y, int width, int height,
                         const struct tm *today, ifont *header_font,
                         ifont *day_font, ifont *dayOfWeekCalendar_font,
                         int foreground_color, int background_color);

#endif