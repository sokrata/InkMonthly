#include "i18n.h"
#include <inkview.h>
#include <stdio.h>
#include <string.h>

typedef struct {
  /* Firmware language key, or NULL when the firmware has no suitable text. */
  const char *system_key;
  const char *english;
} StringEntry;

/* Keys were checked against /ebrmain/language/{en,ru}.txt on the device.
   Own translations for strings without system keys will be added here later. */
static const StringEntry strings[STR_COUNT] = {
    [STR_SETTINGS] = {"@Settings", "Settings"},
    [STR_SAVE] = {"@Save", "Save"},
    [STR_CANCEL] = {"@Cancel", "Cancel"},
    [STR_WEATHER_CITY] = {NULL, "Weather / City"},
    [STR_CITY] = {NULL, "City"},
    [STR_SEARCH] = {"@Search", "Search"},
    [STR_SEARCHING] = {NULL, "Searching..."},
    [STR_DETECT_BY_IP] = {NULL, "Detect by IP"},
    [STR_DETECTING] = {NULL, "Detecting..."},
    [STR_DETECTING_LOCATION] = {NULL, "Detecting location..."},
    [STR_UPDATE_INTERVAL] = {"@Update_interval", "Update interval"},
    [STR_MINUTES_SHORT] = {"@LegimiMinPoint", "min"},
    [STR_CONNECTING] = {"@Connecting", "Connecting"},
    [STR_NETWORK_ERROR] = {"@NetworkError", "Network error"},
    [STR_TIMEOUT] = {"@TimeOutError", "Request is timed out"},
    [STR_PREVIOUS_CONNECTION_BUSY] =
        {NULL, "Previous network connection is still finishing"},
    [STR_CANNOT_START_CONNECTION] = {NULL, "Cannot start network connection"},
    [STR_CANNOT_START_LOOKUP] = {NULL, "Cannot start location lookup"},
    [STR_SEARCH_FAILED] = {NULL, "City search failed"},
    [STR_LOCATION_NOT_DETECTED] = {NULL, "Could not detect a city"},
    [STR_NOTHING_FOUND] = {"@Nothing_found", "Nothing found"},
    [STR_ENTER_CITY] = {NULL, "Enter a city name"},
    [STR_CITY_TOO_LONG] = {NULL, "City name is too long"},
    [STR_SELECT_CITY] = {NULL, "Select a city:"},
    [STR_SELECT_IP_LOCATION] = {NULL, "Approximate IP location: tap to select"},
    [STR_SELECTED] = {NULL, "Selected"},
    [STR_IP_LOCATION] = {NULL, "IP location"},
    [STR_PLEASE_WAIT] = {"@Please_wait", "Please wait..."},
    [STR_SEARCH_AND_SELECT_FIRST] = {NULL, "Search and select a city first"},
    [STR_SETTINGS_UNREADABLE] =
        {NULL, "Cannot read saved settings. Select a location and save again."},
    [STR_SETTINGS_BUSY] = {NULL, "Cannot apply settings. A weather request may "
                                 "still be running. Try again shortly."},
    [STR_SETTINGS_SAVE_FAILED] =
        {NULL, "Cannot save settings. Previous settings were kept."},
    [STR_SETTINGS_APPLY_FAILED] =
        {NULL,
         "Settings were saved but could not be applied. Restart the app."},
    [STR_GOOGLE_CALENDAR] = {NULL, "Google Calendar"},
    [STR_CONNECT] = {NULL, "Connect"},
    [STR_DISCONNECT] = {NULL, "Disconnect"},
    [STR_NOT_CONNECTED] = {NULL, "Not connected"},
    [STR_CONNECTED] = {NULL, "Connected"},
    [STR_WAITING_FOR_BROWSER] = {NULL,
                                 "Allow access in the browser, then return"},
    [STR_SIGNING_IN] = {NULL, "Signing in..."},
    [STR_LOADING_CALENDARS] = {NULL, "Loading calendars..."},
    [STR_SIGN_IN_FAILED] = {NULL, "Sign-in failed. Try again."},
    [STR_ACCESS_DENIED] = {NULL, "Access was not granted"},
    [STR_RECONNECT_REQUIRED] =
        {NULL, "Google access expired. Connect again in settings."},
    [STR_CALENDAR_SYNC_FAILED] = {NULL, "Cannot update the calendar"},
    [STR_CALENDAR_UNAVAILABLE] = {NULL, "Not available in this build"},
    [STR_DAYS] = {NULL, "Days"},
    [STR_TODAY] = {NULL, "Today"},
    [STR_TOMORROW] = {NULL, "Tomorrow"},
    [STR_ALL_DAY] = {NULL, "All day"},
    [STR_NO_EVENTS] = {NULL, "No events"},
    [STR_NO_TITLE] = {NULL, "(No title)"},
    [STR_UPDATED] = {NULL, "Updated"},
    [STR_NO_CALENDARS] = {NULL, "Calendars will appear after connecting"},
       
    // Погода
    [STR_WEATHER_CLEAR] = {NULL, "Clear"},
    [STR_WEATHER_PARTLY_CLOUDY] = {NULL, "Partly cloudy"},
    [STR_WEATHER_VARIABLE_CLOUDS] = {NULL, "Variable clouds"},
    [STR_WEATHER_OVERCAST] = {NULL, "Overcast"},
    [STR_WEATHER_FOG] = {NULL, "Fog"},
    [STR_WEATHER_DRIZZLE] = {NULL, "Drizzle"},
    [STR_WEATHER_ICE_DRIZZLE] = {NULL, "Freezing drizzle"},
    [STR_WEATHER_RAIN] = {NULL, "Rain"},
    [STR_WEATHER_ICE_RAIN] = {NULL, "Freezing rain"},
    [STR_WEATHER_SNOW] = {NULL, "Snow"},
    [STR_WEATHER_SHOWER] = {NULL, "Rain shower"},
    [STR_WEATHER_SNOWFALL] = {NULL, "Snowfall"},
    [STR_WEATHER_THUNDERSTORM] = {NULL, "Thunderstorm"},
    [STR_WEATHER_DEFAULT] = {NULL, "Weather"},
};

/* Application dictionaries for strings without a firmware key.
   Missing entries fall back to English. Machine-assisted; native review
   welcome. */

/* Russian */
static const char *const lang_ru[STR_COUNT] = {
    [STR_WEATHER_CITY] = "Погода / Город",
    [STR_CITY] = "Город",
    [STR_SEARCHING] = "Поиск...",
    [STR_DETECT_BY_IP] = "Определить по IP",
    [STR_DETECTING] = "Определение...",
    [STR_DETECTING_LOCATION] = "Определение местоположения...",
    [STR_PREVIOUS_CONNECTION_BUSY] = "Предыдущее подключение ещё не завершено",
    [STR_CANNOT_START_CONNECTION] = "Не удалось начать подключение к сети",
    [STR_CANNOT_START_LOOKUP] = "Не удалось начать поиск местоположения",
    [STR_SEARCH_FAILED] = "Ошибка поиска города",
    [STR_LOCATION_NOT_DETECTED] = "Не удалось определить город",
    [STR_ENTER_CITY] = "Введите название города",
    [STR_CITY_TOO_LONG] = "Слишком длинное название города",
    [STR_SELECT_CITY] = "Выберите город:",
    [STR_SELECT_IP_LOCATION] =
        "Примерное местоположение по IP: нажмите, чтобы выбрать",
    [STR_SELECTED] = "Выбрано",
    [STR_IP_LOCATION] = "По IP",
    [STR_SEARCH_AND_SELECT_FIRST] = "Сначала найдите и выберите город",
    [STR_SETTINGS_UNREADABLE] = "Не удалось прочитать сохранённые настройки. "
                                "Выберите город и сохраните снова.",
    [STR_SETTINGS_BUSY] = "Не удалось применить настройки: идёт запрос погоды. "
                          "Повторите чуть позже.",
    [STR_SETTINGS_SAVE_FAILED] =
        "Не удалось сохранить настройки. Оставлены прежние.",
    [STR_SETTINGS_APPLY_FAILED] =
        "Настройки сохранены, но не применены. Перезапустите приложение.",
    [STR_GOOGLE_CALENDAR] = "Google Календарь",
    [STR_CONNECT] = "Подключить",
    [STR_DISCONNECT] = "Отключить",
    [STR_NOT_CONNECTED] = "Не подключён",
    [STR_CONNECTED] = "Подключён",
    [STR_WAITING_FOR_BROWSER] = "Разрешите доступ в браузере и вернитесь",
    [STR_SIGNING_IN] = "Вход...",
    [STR_LOADING_CALENDARS] = "Загрузка календарей...",
    [STR_SIGN_IN_FAILED] = "Не удалось войти. Попробуйте снова.",
    [STR_ACCESS_DENIED] = "Доступ не предоставлен",
    [STR_RECONNECT_REQUIRED] =
        "Доступ Google истёк. Подключите снова в настройках.",
    [STR_CALENDAR_SYNC_FAILED] = "Не удалось обновить календарь",
    [STR_CALENDAR_UNAVAILABLE] = "Недоступно в этой сборке",
    [STR_DAYS] = "Дней",
    [STR_TODAY] = "Сегодня",
    [STR_TOMORROW] = "Завтра",
    [STR_ALL_DAY] = "Весь день",
    [STR_NO_EVENTS] = "Нет событий",
    [STR_NO_TITLE] = "(Без названия)",
    [STR_UPDATED] = "Обновлено",
    [STR_NO_CALENDARS] = "Календари появятся после подключения",
     
    // Погода
    [STR_WEATHER_CLEAR] = "Ясно",
    [STR_WEATHER_PARTLY_CLOUDY] = "Малооблачно",
    [STR_WEATHER_VARIABLE_CLOUDS] = "Переменная облачность",
    [STR_WEATHER_OVERCAST] = "Пасмурно",
    [STR_WEATHER_FOG] = "Туман",
    [STR_WEATHER_DRIZZLE] = "Морось",
    [STR_WEATHER_ICE_DRIZZLE] = "Ледяная морось",
    [STR_WEATHER_RAIN] = "Дождь",
    [STR_WEATHER_ICE_RAIN] = "Ледяной дождь",
    [STR_WEATHER_SNOW] = "Снег",
    [STR_WEATHER_SHOWER] = "Ливень",
    [STR_WEATHER_SNOWFALL] = "Снегопад",
    [STR_WEATHER_THUNDERSTORM] = "Гроза",
    [STR_WEATHER_DEFAULT] = "Погода",
};

/* Belarusian */
static const char *const lang_be[STR_COUNT] = {
    [STR_WEATHER_CITY] = "Надвор'е / Горад",
    [STR_CITY] = "Горад",
    [STR_SEARCHING] = "Пошук...",
    [STR_DETECT_BY_IP] = "Вызначыць па IP",
    [STR_DETECTING] = "Вызначэнне...",
    [STR_DETECTING_LOCATION] = "Вызначэнне месцазнаходжання...",
    [STR_PREVIOUS_CONNECTION_BUSY] = "Папярэдняе падключэнне яшчэ не завершана",
    [STR_CANNOT_START_CONNECTION] = "Не ўдалося пачаць падключэнне да сеткі",
    [STR_CANNOT_START_LOOKUP] = "Не ўдалося пачаць пошук месцазнаходжання",
    [STR_SEARCH_FAILED] = "Памылка пошуку горада",
    [STR_LOCATION_NOT_DETECTED] = "Не ўдалося вызначыць горад",
    [STR_ENTER_CITY] = "Увядзіце назву горада",
    [STR_CITY_TOO_LONG] = "Занадта доўгая назва горада",
    [STR_SELECT_CITY] = "Выберыце горад:",
    [STR_SELECT_IP_LOCATION] =
        "Прыблізнае месцазнаходжанне па IP: націсніце, каб выбраць",
    [STR_SELECTED] = "Выбрана",
    [STR_IP_LOCATION] = "Па IP",
    [STR_SEARCH_AND_SELECT_FIRST] = "Спачатку знайдзіце і выберыце горад",
    [STR_SETTINGS_UNREADABLE] = "Не ўдалося прачытаць захаваныя налады. "
                                "Выберыце горад і захавайце зноў.",
    [STR_SETTINGS_BUSY] =
        "Не ўдалося ўжыць налады: ідзе запыт надвор'я. Паўтарыце крыху пазней.",
    [STR_SETTINGS_SAVE_FAILED] =
        "Не ўдалося захаваць налады. Пакінуты папярэднія.",
    [STR_SETTINGS_APPLY_FAILED] =
        "Налады захаваны, але не ўжыты. Перазапусціце праграму.",
    [STR_GOOGLE_CALENDAR] = "Google Каляндар",
    [STR_CONNECT] = "Падключыць",
    [STR_DISCONNECT] = "Адключыць",
    [STR_NOT_CONNECTED] = "Не падключаны",
    [STR_CONNECTED] = "Падключаны",
    [STR_WAITING_FOR_BROWSER] = "Дазвольце доступ у браўзеры і вярніцеся",
    [STR_SIGNING_IN] = "Уваход...",
    [STR_LOADING_CALENDARS] = "Загрузка каляндароў...",
    [STR_SIGN_IN_FAILED] = "Не ўдалося ўвайсці. Паспрабуйце зноў.",
    [STR_ACCESS_DENIED] = "Доступ не дадзены",
    [STR_RECONNECT_REQUIRED] =
        "Доступ Google скончыўся. Падключыце зноў у наладах.",
    [STR_CALENDAR_SYNC_FAILED] = "Не ўдалося абнавіць каляндар",
    [STR_CALENDAR_UNAVAILABLE] = "Недаступна ў гэтай зборцы",
    [STR_DAYS] = "Дзён",
    [STR_TODAY] = "Сёння",
    [STR_TOMORROW] = "Заўтра",
    [STR_ALL_DAY] = "Увесь дзень",
    [STR_NO_EVENTS] = "Няма падзей",
    [STR_NO_TITLE] = "(Без назвы)",
    [STR_UPDATED] = "Абноўлена",
    [STR_NO_CALENDARS] = "Каляндары з'явяцца пасля падключэння",
    
    // Надвор'е
    [STR_WEATHER_CLEAR] = "Ясна",
    [STR_WEATHER_PARTLY_CLOUDY] = "Малавоблачна",
    [STR_WEATHER_VARIABLE_CLOUDS] = "Пераменная воблачнасць",
    [STR_WEATHER_OVERCAST] = "Пахмурна",
    [STR_WEATHER_FOG] = "Туман",
    [STR_WEATHER_DRIZZLE] = "Імжа",
    [STR_WEATHER_ICE_DRIZZLE] = "Ледзяная імжа",
    [STR_WEATHER_RAIN] = "Дождж",
    [STR_WEATHER_ICE_RAIN] = "Ледзяны дождж",
    [STR_WEATHER_SNOW] = "Снег",
    [STR_WEATHER_SHOWER] = "Лівень",
    [STR_WEATHER_SNOWFALL] = "Снегапад",
    [STR_WEATHER_THUNDERSTORM] = "Навальніца",
    [STR_WEATHER_DEFAULT] = "Надвор'е",
};

/* Ukrainian */
static const char *const lang_uk[STR_COUNT] = {
    [STR_WEATHER_CITY] = "Погода / Місто",
    [STR_CITY] = "Місто",
    [STR_SEARCHING] = "Пошук...",
    [STR_DETECT_BY_IP] = "Визначити за IP",
    [STR_DETECTING] = "Визначення...",
    [STR_DETECTING_LOCATION] = "Визначення місцезнаходження...",
    [STR_PREVIOUS_CONNECTION_BUSY] = "Попереднє підключення ще не завершено",
    [STR_CANNOT_START_CONNECTION] =
        "Не вдалося розпочати підключення до мережі",
    [STR_CANNOT_START_LOOKUP] = "Не вдалося розпочати пошук місцезнаходження",
    [STR_SEARCH_FAILED] = "Помилка пошуку міста",
    [STR_LOCATION_NOT_DETECTED] = "Не вдалося визначити місто",
    [STR_ENTER_CITY] = "Введіть назву міста",
    [STR_CITY_TOO_LONG] = "Задовга назва міста",
    [STR_SELECT_CITY] = "Виберіть місто:",
    [STR_SELECT_IP_LOCATION] =
        "Приблизне місцезнаходження за IP: торкніться, щоб вибрати",
    [STR_SELECTED] = "Вибрано",
    [STR_IP_LOCATION] = "За IP",
    [STR_SEARCH_AND_SELECT_FIRST] = "Спочатку знайдіть і виберіть місто",
    [STR_SETTINGS_UNREADABLE] = "Не вдалося прочитати збережені налаштування. "
                                "Виберіть місто і збережіть знову.",
    [STR_SETTINGS_BUSY] = "Не вдалося застосувати налаштування: триває запит "
                          "погоди. Спробуйте трохи пізніше.",
    [STR_SETTINGS_SAVE_FAILED] =
        "Не вдалося зберегти налаштування. Залишено попередні.",
    [STR_SETTINGS_APPLY_FAILED] =
        "Налаштування збережено, але не застосовано. Перезапустіть застосунок.",
    [STR_GOOGLE_CALENDAR] = "Google Календар",
    [STR_CONNECT] = "Підключити",
    [STR_DISCONNECT] = "Відключити",
    [STR_NOT_CONNECTED] = "Не підключено",
    [STR_CONNECTED] = "Підключено",
    [STR_WAITING_FOR_BROWSER] = "Дозвольте доступ у браузері й поверніться",
    [STR_SIGNING_IN] = "Вхід...",
    [STR_LOADING_CALENDARS] = "Завантаження календарів...",
    [STR_SIGN_IN_FAILED] = "Не вдалося увійти. Спробуйте ще раз.",
    [STR_ACCESS_DENIED] = "Доступ не надано",
    [STR_RECONNECT_REQUIRED] =
        "Доступ Google закінчився. Підключіть знову в налаштуваннях.",
    [STR_CALENDAR_SYNC_FAILED] = "Не вдалося оновити календар",
    [STR_CALENDAR_UNAVAILABLE] = "Недоступно в цій збірці",
    [STR_DAYS] = "Днів",
    [STR_TODAY] = "Сьогодні",
    [STR_TOMORROW] = "Завтра",
    [STR_ALL_DAY] = "Увесь день",
    [STR_NO_EVENTS] = "Немає подій",
    [STR_NO_TITLE] = "(Без назви)",
    [STR_UPDATED] = "Оновлено",
    [STR_NO_CALENDARS] = "Календарі з'являться після підключення",
    // Погода
    [STR_WEATHER_CLEAR] = "Ясно",
    [STR_WEATHER_PARTLY_CLOUDY] = "Малохмарно",
    [STR_WEATHER_VARIABLE_CLOUDS] = "Мінлива хмарність",
    [STR_WEATHER_OVERCAST] = "Похмуро",
    [STR_WEATHER_FOG] = "Туман",
    [STR_WEATHER_DRIZZLE] = "Мряка",
    [STR_WEATHER_ICE_DRIZZLE] = "Крижана мряка",
    [STR_WEATHER_RAIN] = "Дощ",
    [STR_WEATHER_ICE_RAIN] = "Крижаний дощ",
    [STR_WEATHER_SNOW] = "Сніг",
    [STR_WEATHER_SHOWER] = "Злива",
    [STR_WEATHER_SNOWFALL] = "Снігопад",
    [STR_WEATHER_THUNDERSTORM] = "Гроза",
    [STR_WEATHER_DEFAULT] = "Погода",
};

/* Polish */
static const char *const lang_pl[STR_COUNT] = {
    [STR_WEATHER_CITY] = "Pogoda / Miasto",
    [STR_CITY] = "Miasto",
    [STR_SEARCHING] = "Wyszukiwanie...",
    [STR_DETECT_BY_IP] = "Wykryj po IP",
    [STR_DETECTING] = "Wykrywanie...",
    [STR_DETECTING_LOCATION] = "Wykrywanie lokalizacji...",
    [STR_PREVIOUS_CONNECTION_BUSY] =
        "Poprzednie połączenie jeszcze się nie zakończyło",
    [STR_CANNOT_START_CONNECTION] = "Nie można nawiązać połączenia z siecią",
    [STR_CANNOT_START_LOOKUP] = "Nie można rozpocząć wyszukiwania lokalizacji",
    [STR_SEARCH_FAILED] = "Błąd wyszukiwania miasta",
    [STR_LOCATION_NOT_DETECTED] = "Nie udało się wykryć miasta",
    [STR_ENTER_CITY] = "Wpisz nazwę miasta",
    [STR_CITY_TOO_LONG] = "Nazwa miasta jest za długa",
    [STR_SELECT_CITY] = "Wybierz miasto:",
    [STR_SELECT_IP_LOCATION] =
        "Przybliżona lokalizacja z IP: dotknij, aby wybrać",
    [STR_SELECTED] = "Wybrano",
    [STR_IP_LOCATION] = "Z IP",
    [STR_SEARCH_AND_SELECT_FIRST] = "Najpierw wyszukaj i wybierz miasto",
    [STR_SETTINGS_UNREADABLE] = "Nie można odczytać zapisanych ustawień. "
                                "Wybierz miasto i zapisz ponownie.",
    [STR_SETTINGS_BUSY] = "Nie można zastosować ustawień: trwa pobieranie "
                          "pogody. Spróbuj za chwilę.",
    [STR_SETTINGS_SAVE_FAILED] =
        "Nie można zapisać ustawień. Zachowano poprzednie.",
    [STR_SETTINGS_APPLY_FAILED] =
        "Ustawienia zapisano, ale nie zastosowano. Uruchom aplikację ponownie.",
    [STR_GOOGLE_CALENDAR] = "Kalendarz Google",
    [STR_CONNECT] = "Połącz",
    [STR_DISCONNECT] = "Rozłącz",
    [STR_NOT_CONNECTED] = "Nie połączono",
    [STR_CONNECTED] = "Połączono",
    [STR_WAITING_FOR_BROWSER] = "Zezwól na dostęp w przeglądarce i wróć",
    [STR_SIGNING_IN] = "Logowanie...",
    [STR_LOADING_CALENDARS] = "Wczytywanie kalendarzy...",
    [STR_SIGN_IN_FAILED] = "Logowanie nie powiodło się. Spróbuj ponownie.",
    [STR_ACCESS_DENIED] = "Nie udzielono dostępu",
    [STR_RECONNECT_REQUIRED] =
        "Dostęp Google wygasł. Połącz ponownie w ustawieniach.",
    [STR_CALENDAR_SYNC_FAILED] = "Nie można zaktualizować kalendarza",
    [STR_CALENDAR_UNAVAILABLE] = "Niedostępne w tej wersji",
    [STR_DAYS] = "Dni",
    [STR_TODAY] = "Dzisiaj",
    [STR_TOMORROW] = "Jutro",
    [STR_ALL_DAY] = "Cały dzień",
    [STR_NO_EVENTS] = "Brak wydarzeń",
    [STR_NO_TITLE] = "(Bez tytułu)",
    [STR_UPDATED] = "Zaktualizowano",
    [STR_NO_CALENDARS] = "Kalendarze pojawią się po połączeniu",
    // Pogoda
    [STR_WEATHER_CLEAR] = "Bezchmurnie",
    [STR_WEATHER_PARTLY_CLOUDY] = "Częściowe zachmurzenie",
    [STR_WEATHER_VARIABLE_CLOUDS] = "Zmienne zachmurzenie",
    [STR_WEATHER_OVERCAST] = "Pochmurno",
    [STR_WEATHER_FOG] = "Mgła",
    [STR_WEATHER_DRIZZLE] = "Mżawka",
    [STR_WEATHER_ICE_DRIZZLE] = "Marznąca mżawka",
    [STR_WEATHER_RAIN] = "Deszcz",
    [STR_WEATHER_ICE_RAIN] = "Marznący deszcz",
    [STR_WEATHER_SNOW] = "Śnieg",
    [STR_WEATHER_SHOWER] = "Przelotny deszcz",
    [STR_WEATHER_SNOWFALL] = "Opady śniegu",
    [STR_WEATHER_THUNDERSTORM] = "Burza",
    [STR_WEATHER_DEFAULT] = "Pogoda",
};

/* German */
static const char *const lang_de[STR_COUNT] = {
    [STR_WEATHER_CITY] = "Wetter / Stadt",
    [STR_CITY] = "Stadt",
    [STR_SEARCHING] = "Suche...",
    [STR_DETECT_BY_IP] = "Per IP ermitteln",
    [STR_DETECTING] = "Ermittlung...",
    [STR_DETECTING_LOCATION] = "Standort wird ermittelt...",
    [STR_PREVIOUS_CONNECTION_BUSY] =
        "Vorherige Netzwerkverbindung wird noch beendet",
    [STR_CANNOT_START_CONNECTION] =
        "Netzwerkverbindung kann nicht gestartet werden",
    [STR_CANNOT_START_LOOKUP] = "Standortsuche kann nicht gestartet werden",
    [STR_SEARCH_FAILED] = "Stadtsuche fehlgeschlagen",
    [STR_LOCATION_NOT_DETECTED] = "Stadt konnte nicht ermittelt werden",
    [STR_ENTER_CITY] = "Stadtnamen eingeben",
    [STR_CITY_TOO_LONG] = "Stadtname ist zu lang",
    [STR_SELECT_CITY] = "Stadt auswählen:",
    [STR_SELECT_IP_LOCATION] =
        "Ungefährer Standort per IP: zum Auswählen tippen",
    [STR_SELECTED] = "Ausgewählt",
    [STR_IP_LOCATION] = "Per IP",
    [STR_SEARCH_AND_SELECT_FIRST] = "Zuerst eine Stadt suchen und auswählen",
    [STR_SETTINGS_UNREADABLE] =
        "Gespeicherte Einstellungen können nicht gelesen werden. Stadt "
        "auswählen und erneut speichern.",
    [STR_SETTINGS_BUSY] = "Einstellungen können nicht übernommen werden: "
                          "Wetterabfrage läuft. Bitte gleich erneut versuchen.",
    [STR_SETTINGS_SAVE_FAILED] =
        "Einstellungen können nicht gespeichert werden. Vorherige "
        "Einstellungen bleiben erhalten.",
    [STR_SETTINGS_APPLY_FAILED] =
        "Einstellungen gespeichert, aber nicht übernommen. App neu starten.",
    [STR_GOOGLE_CALENDAR] = "Google Kalender",
    [STR_CONNECT] = "Verbinden",
    [STR_DISCONNECT] = "Trennen",
    [STR_NOT_CONNECTED] = "Nicht verbunden",
    [STR_CONNECTED] = "Verbunden",
    [STR_WAITING_FOR_BROWSER] =
        "Zugriff im Browser erlauben, dann zurückkehren",
    [STR_SIGNING_IN] = "Anmeldung...",
    [STR_LOADING_CALENDARS] = "Kalender werden geladen...",
    [STR_SIGN_IN_FAILED] = "Anmeldung fehlgeschlagen. Erneut versuchen.",
    [STR_ACCESS_DENIED] = "Zugriff wurde nicht gewährt",
    [STR_RECONNECT_REQUIRED] =
        "Google-Zugriff abgelaufen. In den Einstellungen neu verbinden.",
    [STR_CALENDAR_SYNC_FAILED] = "Kalender kann nicht aktualisiert werden",
    [STR_CALENDAR_UNAVAILABLE] = "In diesem Build nicht verfügbar",
    [STR_DAYS] = "Tage",
    [STR_TODAY] = "Heute",
    [STR_TOMORROW] = "Morgen",
    [STR_ALL_DAY] = "Ganztägig",
    [STR_NO_EVENTS] = "Keine Termine",
    [STR_NO_TITLE] = "(Ohne Titel)",
    [STR_UPDATED] = "Aktualisiert",
    [STR_NO_CALENDARS] = "Kalender erscheinen nach dem Verbinden",
    // Wetter
    [STR_WEATHER_CLEAR] = "Klar",
    [STR_WEATHER_PARTLY_CLOUDY] = "Teilweise bewölkt",
    [STR_WEATHER_VARIABLE_CLOUDS] = "Wechselnde Bewölkung",
    [STR_WEATHER_OVERCAST] = "Bewölkt",
    [STR_WEATHER_FOG] = "Nebel",
    [STR_WEATHER_DRIZZLE] = "Nieselregen",
    [STR_WEATHER_ICE_DRIZZLE] = "Eisiger Nieselregen",
    [STR_WEATHER_RAIN] = "Regen",
    [STR_WEATHER_ICE_RAIN] = "Eisregen",
    [STR_WEATHER_SNOW] = "Schnee",
    [STR_WEATHER_SHOWER] = "Schauer",
    [STR_WEATHER_SNOWFALL] = "Schneefall",
    [STR_WEATHER_THUNDERSTORM] = "Gewitter",
    [STR_WEATHER_DEFAULT] = "Wetter",
};

/* French */
static const char *const lang_fr[STR_COUNT] = {
    [STR_WEATHER_CITY] = "Météo / Ville",
    [STR_CITY] = "Ville",
    [STR_SEARCHING] = "Recherche...",
    [STR_DETECT_BY_IP] = "Détecter par IP",
    [STR_DETECTING] = "Détection...",
    [STR_DETECTING_LOCATION] = "Détection de la position...",
    [STR_PREVIOUS_CONNECTION_BUSY] =
        "La connexion réseau précédente n'est pas terminée",
    [STR_CANNOT_START_CONNECTION] = "Impossible de lancer la connexion réseau",
    [STR_CANNOT_START_LOOKUP] = "Impossible de lancer la recherche de position",
    [STR_SEARCH_FAILED] = "Échec de la recherche de ville",
    [STR_LOCATION_NOT_DETECTED] = "Impossible de détecter la ville",
    [STR_ENTER_CITY] = "Saisissez le nom d'une ville",
    [STR_CITY_TOO_LONG] = "Nom de ville trop long",
    [STR_SELECT_CITY] = "Choisissez une ville :",
    [STR_SELECT_IP_LOCATION] =
        "Position approximative par IP : touchez pour choisir",
    [STR_SELECTED] = "Sélectionné",
    [STR_IP_LOCATION] = "Par IP",
    [STR_SEARCH_AND_SELECT_FIRST] =
        "Recherchez et choisissez d'abord une ville",
    [STR_SETTINGS_UNREADABLE] =
        "Impossible de lire les paramètres enregistrés. Choisissez une ville "
        "et enregistrez à nouveau.",
    [STR_SETTINGS_BUSY] = "Impossible d'appliquer les paramètres : requête "
                          "météo en cours. Réessayez dans un instant.",
    [STR_SETTINGS_SAVE_FAILED] = "Impossible d'enregistrer les paramètres. Les "
                                 "précédents sont conservés.",
    [STR_SETTINGS_APPLY_FAILED] =
        "Paramètres enregistrés mais non appliqués. Redémarrez l'application.",
    [STR_GOOGLE_CALENDAR] = "Google Agenda",
    [STR_CONNECT] = "Connecter",
    [STR_DISCONNECT] = "Déconnecter",
    [STR_NOT_CONNECTED] = "Non connecté",
    [STR_CONNECTED] = "Connecté",
    [STR_WAITING_FOR_BROWSER] =
        "Autorisez l'accès dans le navigateur, puis revenez",
    [STR_SIGNING_IN] = "Connexion...",
    [STR_LOADING_CALENDARS] = "Chargement des agendas...",
    [STR_SIGN_IN_FAILED] = "Échec de la connexion. Réessayez.",
    [STR_ACCESS_DENIED] = "Accès non accordé",
    [STR_RECONNECT_REQUIRED] =
        "L'accès Google a expiré. Reconnectez-vous dans les paramètres.",
    [STR_CALENDAR_SYNC_FAILED] = "Impossible de mettre à jour l'agenda",
    [STR_CALENDAR_UNAVAILABLE] = "Indisponible dans cette version",
    [STR_DAYS] = "Jours",
    [STR_TODAY] = "Aujourd'hui",
    [STR_TOMORROW] = "Demain",
    [STR_ALL_DAY] = "Toute la journée",
    [STR_NO_EVENTS] = "Aucun événement",
    [STR_NO_TITLE] = "(Sans titre)",
    [STR_UPDATED] = "Mis à jour",
    [STR_NO_CALENDARS] = "Les agendas apparaîtront après la connexion",
    // Météo
    [STR_WEATHER_CLEAR] = "Dégagé",
    [STR_WEATHER_PARTLY_CLOUDY] = "Partiellement nuageux",
    [STR_WEATHER_VARIABLE_CLOUDS] = "Nuages variables",
    [STR_WEATHER_OVERCAST] = "Couvert",
    [STR_WEATHER_FOG] = "Brouillard",
    [STR_WEATHER_DRIZZLE] = "Bruine",
    [STR_WEATHER_ICE_DRIZZLE] = "Bruine verglaçante",
    [STR_WEATHER_RAIN] = "Pluie",
    [STR_WEATHER_ICE_RAIN] = "Pluie verglaçante",
    [STR_WEATHER_SNOW] = "Neige",
    [STR_WEATHER_SHOWER] = "Averse",
    [STR_WEATHER_SNOWFALL] = "Chute de neige",
    [STR_WEATHER_THUNDERSTORM] = "Orage",
    [STR_WEATHER_DEFAULT] = "Météo",
};

/* Spanish */
static const char *const lang_es[STR_COUNT] = {
    [STR_WEATHER_CITY] = "Tiempo / Ciudad",
    [STR_CITY] = "Ciudad",
    [STR_SEARCHING] = "Buscando...",
    [STR_DETECT_BY_IP] = "Detectar por IP",
    [STR_DETECTING] = "Detectando...",
    [STR_DETECTING_LOCATION] = "Detectando ubicación...",
    [STR_PREVIOUS_CONNECTION_BUSY] =
        "La conexión de red anterior aún no ha terminado",
    [STR_CANNOT_START_CONNECTION] = "No se puede iniciar la conexión de red",
    [STR_CANNOT_START_LOOKUP] = "No se puede iniciar la búsqueda de ubicación",
    [STR_SEARCH_FAILED] = "Error al buscar la ciudad",
    [STR_LOCATION_NOT_DETECTED] = "No se pudo detectar la ciudad",
    [STR_ENTER_CITY] = "Introduce el nombre de una ciudad",
    [STR_CITY_TOO_LONG] = "El nombre de la ciudad es demasiado largo",
    [STR_SELECT_CITY] = "Selecciona una ciudad:",
    [STR_SELECT_IP_LOCATION] =
        "Ubicación aproximada por IP: toca para seleccionar",
    [STR_SELECTED] = "Seleccionado",
    [STR_IP_LOCATION] = "Por IP",
    [STR_SEARCH_AND_SELECT_FIRST] = "Primero busca y selecciona una ciudad",
    [STR_SETTINGS_UNREADABLE] = "No se pueden leer los ajustes guardados. "
                                "Selecciona una ciudad y guarda de nuevo.",
    [STR_SETTINGS_BUSY] = "No se pueden aplicar los ajustes: hay una consulta "
                          "del tiempo en curso. Inténtalo en un momento.",
    [STR_SETTINGS_SAVE_FAILED] =
        "No se pueden guardar los ajustes. Se mantienen los anteriores.",
    [STR_SETTINGS_APPLY_FAILED] =
        "Ajustes guardados, pero no aplicados. Reinicia la aplicación.",
    [STR_GOOGLE_CALENDAR] = "Google Calendar",
    [STR_CONNECT] = "Conectar",
    [STR_DISCONNECT] = "Desconectar",
    [STR_NOT_CONNECTED] = "No conectado",
    [STR_CONNECTED] = "Conectado",
    [STR_WAITING_FOR_BROWSER] = "Permite el acceso en el navegador y vuelve",
    [STR_SIGNING_IN] = "Iniciando sesión...",
    [STR_LOADING_CALENDARS] = "Cargando calendarios...",
    [STR_SIGN_IN_FAILED] = "Error al iniciar sesión. Inténtalo de nuevo.",
    [STR_ACCESS_DENIED] = "No se concedió el acceso",
    [STR_RECONNECT_REQUIRED] =
        "El acceso a Google caducó. Vuelve a conectar en ajustes.",
    [STR_CALENDAR_SYNC_FAILED] = "No se puede actualizar el calendario",
    [STR_CALENDAR_UNAVAILABLE] = "No disponible en esta versión",
    [STR_DAYS] = "Días",
    [STR_TODAY] = "Hoy",
    [STR_TOMORROW] = "Mañana",
    [STR_ALL_DAY] = "Todo el día",
    [STR_NO_EVENTS] = "Sin eventos",
    [STR_NO_TITLE] = "(Sin título)",
    [STR_UPDATED] = "Actualizado",
    [STR_NO_CALENDARS] = "Los calendarios aparecerán tras conectar",
    // Tiempo
    [STR_WEATHER_CLEAR] = "Despejado",
    [STR_WEATHER_PARTLY_CLOUDY] = "Parcialmente nublado",
    [STR_WEATHER_VARIABLE_CLOUDS] = "Nubes variables",
    [STR_WEATHER_OVERCAST] = "Nublado",
    [STR_WEATHER_FOG] = "Niebla",
    [STR_WEATHER_DRIZZLE] = "Llovizna",
    [STR_WEATHER_ICE_DRIZZLE] = "Llovizna helada",
    [STR_WEATHER_RAIN] = "Lluvia",
    [STR_WEATHER_ICE_RAIN] = "Lluvia helada",
    [STR_WEATHER_SNOW] = "Nieve",
    [STR_WEATHER_SHOWER] = "Chubasco",
    [STR_WEATHER_SNOWFALL] = "Nevada",
    [STR_WEATHER_THUNDERSTORM] = "Tormenta",
    [STR_WEATHER_DEFAULT] = "Tiempo",
};

/* Italian */
static const char *const lang_it[STR_COUNT] = {
    [STR_WEATHER_CITY] = "Meteo / Città",
    [STR_CITY] = "Città",
    [STR_SEARCHING] = "Ricerca...",
    [STR_DETECT_BY_IP] = "Rileva da IP",
    [STR_DETECTING] = "Rilevamento...",
    [STR_DETECTING_LOCATION] = "Rilevamento posizione...",
    [STR_PREVIOUS_CONNECTION_BUSY] =
        "La connessione di rete precedente non è ancora terminata",
    [STR_CANNOT_START_CONNECTION] =
        "Impossibile avviare la connessione di rete",
    [STR_CANNOT_START_LOOKUP] =
        "Impossibile avviare la ricerca della posizione",
    [STR_SEARCH_FAILED] = "Ricerca della città non riuscita",
    [STR_LOCATION_NOT_DETECTED] = "Impossibile rilevare la città",
    [STR_ENTER_CITY] = "Inserisci il nome di una città",
    [STR_CITY_TOO_LONG] = "Nome della città troppo lungo",
    [STR_SELECT_CITY] = "Seleziona una città:",
    [STR_SELECT_IP_LOCATION] =
        "Posizione approssimativa da IP: tocca per selezionare",
    [STR_SELECTED] = "Selezionato",
    [STR_IP_LOCATION] = "Da IP",
    [STR_SEARCH_AND_SELECT_FIRST] = "Prima cerca e seleziona una città",
    [STR_SETTINGS_UNREADABLE] = "Impossibile leggere le impostazioni salvate. "
                                "Seleziona una città e salva di nuovo.",
    [STR_SETTINGS_BUSY] = "Impossibile applicare le impostazioni: richiesta "
                          "meteo in corso. Riprova tra poco.",
    [STR_SETTINGS_SAVE_FAILED] =
        "Impossibile salvare le impostazioni. Mantenute quelle precedenti.",
    [STR_SETTINGS_APPLY_FAILED] =
        "Impostazioni salvate ma non applicate. Riavvia l'app.",
    [STR_GOOGLE_CALENDAR] = "Google Calendar",
    [STR_CONNECT] = "Connetti",
    [STR_DISCONNECT] = "Disconnetti",
    [STR_NOT_CONNECTED] = "Non connesso",
    [STR_CONNECTED] = "Connesso",
    [STR_WAITING_FOR_BROWSER] = "Consenti l'accesso nel browser, poi torna",
    [STR_SIGNING_IN] = "Accesso...",
    [STR_LOADING_CALENDARS] = "Caricamento calendari...",
    [STR_SIGN_IN_FAILED] = "Accesso non riuscito. Riprova.",
    [STR_ACCESS_DENIED] = "Accesso non concesso",
    [STR_RECONNECT_REQUIRED] =
        "Accesso Google scaduto. Riconnetti nelle impostazioni.",
    [STR_CALENDAR_SYNC_FAILED] = "Impossibile aggiornare il calendario",
    [STR_CALENDAR_UNAVAILABLE] = "Non disponibile in questa build",
    [STR_DAYS] = "Giorni",
    [STR_TODAY] = "Oggi",
    [STR_TOMORROW] = "Domani",
    [STR_ALL_DAY] = "Tutto il giorno",
    [STR_NO_EVENTS] = "Nessun evento",
    [STR_NO_TITLE] = "(Senza titolo)",
    [STR_UPDATED] = "Aggiornato",
    [STR_NO_CALENDARS] = "I calendari appariranno dopo la connessione",
    // Meteo
    [STR_WEATHER_CLEAR] = "Sereno",
    [STR_WEATHER_PARTLY_CLOUDY] = "Parzialmente nuvoloso",
    [STR_WEATHER_VARIABLE_CLOUDS] = "Nuvole variabili",
    [STR_WEATHER_OVERCAST] = "Coperto",
    [STR_WEATHER_FOG] = "Nebbia",
    [STR_WEATHER_DRIZZLE] = "Pioviggine",
    [STR_WEATHER_ICE_DRIZZLE] = "Pioviggine gelata",
    [STR_WEATHER_RAIN] = "Pioggia",
    [STR_WEATHER_ICE_RAIN] = "Pioggia gelata",
    [STR_WEATHER_SNOW] = "Neve",
    [STR_WEATHER_SHOWER] = "Rovescio",
    [STR_WEATHER_SNOWFALL] = "Nevicata",
    [STR_WEATHER_THUNDERSTORM] = "Temporale",
    [STR_WEATHER_DEFAULT] = "Meteo",
};

/* Dutch */
static const char *const lang_nl[STR_COUNT] = {
    [STR_WEATHER_CITY] = "Weer / Stad",
    [STR_CITY] = "Stad",
    [STR_SEARCHING] = "Zoeken...",
    [STR_DETECT_BY_IP] = "Via IP bepalen",
    [STR_DETECTING] = "Bepalen...",
    [STR_DETECTING_LOCATION] = "Locatie bepalen...",
    [STR_PREVIOUS_CONNECTION_BUSY] =
        "Vorige netwerkverbinding wordt nog afgerond",
    [STR_CANNOT_START_CONNECTION] = "Kan netwerkverbinding niet starten",
    [STR_CANNOT_START_LOOKUP] = "Kan locatie zoeken niet starten",
    [STR_SEARCH_FAILED] = "Zoeken naar stad mislukt",
    [STR_LOCATION_NOT_DETECTED] = "Kan stad niet bepalen",
    [STR_ENTER_CITY] = "Voer een plaatsnaam in",
    [STR_CITY_TOO_LONG] = "Plaatsnaam is te lang",
    [STR_SELECT_CITY] = "Kies een stad:",
    [STR_SELECT_IP_LOCATION] = "Geschatte locatie via IP: tik om te kiezen",
    [STR_SELECTED] = "Gekozen",
    [STR_IP_LOCATION] = "Via IP",
    [STR_SEARCH_AND_SELECT_FIRST] = "Zoek en kies eerst een stad",
    [STR_SETTINGS_UNREADABLE] = "Kan opgeslagen instellingen niet lezen. Kies "
                                "een stad en sla opnieuw op.",
    [STR_SETTINGS_BUSY] = "Kan instellingen niet toepassen: weergegevens "
                          "worden opgehaald. Probeer het zo opnieuw.",
    [STR_SETTINGS_SAVE_FAILED] =
        "Kan instellingen niet opslaan. Vorige instellingen behouden.",
    [STR_SETTINGS_APPLY_FAILED] =
        "Instellingen opgeslagen maar niet toegepast. Start de app opnieuw.",
    [STR_GOOGLE_CALENDAR] = "Google Agenda",
    [STR_CONNECT] = "Verbinden",
    [STR_DISCONNECT] = "Ontkoppelen",
    [STR_NOT_CONNECTED] = "Niet verbonden",
    [STR_CONNECTED] = "Verbonden",
    [STR_WAITING_FOR_BROWSER] = "Sta toegang toe in de browser en keer terug",
    [STR_SIGNING_IN] = "Aanmelden...",
    [STR_LOADING_CALENDARS] = "Agenda's laden...",
    [STR_SIGN_IN_FAILED] = "Aanmelden mislukt. Probeer opnieuw.",
    [STR_ACCESS_DENIED] = "Toegang niet verleend",
    [STR_RECONNECT_REQUIRED] =
        "Google-toegang verlopen. Verbind opnieuw in de instellingen.",
    [STR_CALENDAR_SYNC_FAILED] = "Kan de agenda niet bijwerken",
    [STR_CALENDAR_UNAVAILABLE] = "Niet beschikbaar in deze build",
    [STR_DAYS] = "Dagen",
    [STR_TODAY] = "Vandaag",
    [STR_TOMORROW] = "Morgen",
    [STR_ALL_DAY] = "Hele dag",
    [STR_NO_EVENTS] = "Geen afspraken",
    [STR_NO_TITLE] = "(Geen titel)",
    [STR_UPDATED] = "Bijgewerkt",
    [STR_NO_CALENDARS] = "Agenda's verschijnen na verbinden",
    // Weer
    [STR_WEATHER_CLEAR] = "Helder",
    [STR_WEATHER_PARTLY_CLOUDY] = "Gedeeltelijk bewolkt",
    [STR_WEATHER_VARIABLE_CLOUDS] = "Variabele bewolking",
    [STR_WEATHER_OVERCAST] = "Bewolkt",
    [STR_WEATHER_FOG] = "Mist",
    [STR_WEATHER_DRIZZLE] = "Motregen",
    [STR_WEATHER_ICE_DRIZZLE] = "IJzelige motregen",
    [STR_WEATHER_RAIN] = "Regen",
    [STR_WEATHER_ICE_RAIN] = "IJsregen",
    [STR_WEATHER_SNOW] = "Sneeuw",
    [STR_WEATHER_SHOWER] = "Bui",
    [STR_WEATHER_SNOWFALL] = "Sneeuwval",
    [STR_WEATHER_THUNDERSTORM] = "Onweer",
    [STR_WEATHER_DEFAULT] = "Weer",
};

/* Turkish */
static const char *const lang_tr[STR_COUNT] = {
    [STR_WEATHER_CITY] = "Hava / Şehir",
    [STR_CITY] = "Şehir",
    [STR_SEARCHING] = "Aranıyor...",
    [STR_DETECT_BY_IP] = "IP ile bul",
    [STR_DETECTING] = "Belirleniyor...",
    [STR_DETECTING_LOCATION] = "Konum belirleniyor...",
    [STR_PREVIOUS_CONNECTION_BUSY] = "Önceki ağ bağlantısı henüz tamamlanmadı",
    [STR_CANNOT_START_CONNECTION] = "Ağ bağlantısı başlatılamıyor",
    [STR_CANNOT_START_LOOKUP] = "Konum araması başlatılamıyor",
    [STR_SEARCH_FAILED] = "Şehir araması başarısız",
    [STR_LOCATION_NOT_DETECTED] = "Şehir belirlenemedi",
    [STR_ENTER_CITY] = "Bir şehir adı girin",
    [STR_CITY_TOO_LONG] = "Şehir adı çok uzun",
    [STR_SELECT_CITY] = "Bir şehir seçin:",
    [STR_SELECT_IP_LOCATION] = "IP'ye göre yaklaşık konum: seçmek için dokunun",
    [STR_SELECTED] = "Seçildi",
    [STR_IP_LOCATION] = "IP ile",
    [STR_SEARCH_AND_SELECT_FIRST] = "Önce bir şehir arayıp seçin",
    [STR_SETTINGS_UNREADABLE] =
        "Kayıtlı ayarlar okunamıyor. Bir şehir seçip yeniden kaydedin.",
    [STR_SETTINGS_BUSY] = "Ayarlar uygulanamıyor: hava durumu isteği sürüyor. "
                          "Biraz sonra tekrar deneyin.",
    [STR_SETTINGS_SAVE_FAILED] =
        "Ayarlar kaydedilemiyor. Önceki ayarlar korundu.",
    [STR_SETTINGS_APPLY_FAILED] =
        "Ayarlar kaydedildi ancak uygulanamadı. Uygulamayı yeniden başlatın.",
    [STR_GOOGLE_CALENDAR] = "Google Takvim",
    [STR_CONNECT] = "Bağlan",
    [STR_DISCONNECT] = "Bağlantıyı kes",
    [STR_NOT_CONNECTED] = "Bağlı değil",
    [STR_CONNECTED] = "Bağlı",
    [STR_WAITING_FOR_BROWSER] =
        "Tarayıcıda erişime izin verin, sonra geri dönün",
    [STR_SIGNING_IN] = "Oturum açılıyor...",
    [STR_LOADING_CALENDARS] = "Takvimler yükleniyor...",
    [STR_SIGN_IN_FAILED] = "Oturum açılamadı. Tekrar deneyin.",
    [STR_ACCESS_DENIED] = "Erişim izni verilmedi",
    [STR_RECONNECT_REQUIRED] =
        "Google erişiminin süresi doldu. Ayarlardan yeniden bağlanın.",
    [STR_CALENDAR_SYNC_FAILED] = "Takvim güncellenemiyor",
    [STR_CALENDAR_UNAVAILABLE] = "Bu sürümde kullanılamıyor",
    [STR_DAYS] = "Gün",
    [STR_TODAY] = "Bugün",
    [STR_TOMORROW] = "Yarın",
    [STR_ALL_DAY] = "Tüm gün",
    [STR_NO_EVENTS] = "Etkinlik yok",
    [STR_NO_TITLE] = "(Başlıksız)",
    [STR_UPDATED] = "Güncellendi",
    [STR_NO_CALENDARS] = "Takvimler bağlandıktan sonra görünecek",
    // Hava durumu
    [STR_WEATHER_CLEAR] = "Açık",
    [STR_WEATHER_PARTLY_CLOUDY] = "Parçalı bulutlu",
    [STR_WEATHER_VARIABLE_CLOUDS] = "Değişken bulutlu",
    [STR_WEATHER_OVERCAST] = "Kapalı",
    [STR_WEATHER_FOG] = "Sis",
    [STR_WEATHER_DRIZZLE] = "Çiseleme",
    [STR_WEATHER_ICE_DRIZZLE] = "Donarak çiseleme",
    [STR_WEATHER_RAIN] = "Yağmur",
    [STR_WEATHER_ICE_RAIN] = "Dondurucu yağmur",
    [STR_WEATHER_SNOW] = "Kar",
    [STR_WEATHER_SHOWER] = "Sağanak",
    [STR_WEATHER_SNOWFALL] = "Kar yağışı",
    [STR_WEATHER_THUNDERSTORM] = "Gök gürültülü fırtına",
    [STR_WEATHER_DEFAULT] = "Hava durumu",
};

/* Chinese (Simplified) */
static const char *const lang_zh[STR_COUNT] = {
    [STR_WEATHER_CITY] = "天气 / 城市",
    [STR_CITY] = "城市",
    [STR_SEARCHING] = "正在搜索...",
    [STR_DETECT_BY_IP] = "通过 IP 定位",
    [STR_DETECTING] = "正在定位...",
    [STR_DETECTING_LOCATION] = "正在确定位置...",
    [STR_PREVIOUS_CONNECTION_BUSY] = "上一个网络连接尚未结束",
    [STR_CANNOT_START_CONNECTION] = "无法启动网络连接",
    [STR_CANNOT_START_LOOKUP] = "无法启动位置查询",
    [STR_SEARCH_FAILED] = "城市搜索失败",
    [STR_LOCATION_NOT_DETECTED] = "无法确定城市",
    [STR_ENTER_CITY] = "请输入城市名称",
    [STR_CITY_TOO_LONG] = "城市名称过长",
    [STR_SELECT_CITY] = "请选择城市：",
    [STR_SELECT_IP_LOCATION] = "基于 IP 的大致位置：点击选择",
    [STR_SELECTED] = "已选择",
    [STR_IP_LOCATION] = "IP 定位",
    [STR_SEARCH_AND_SELECT_FIRST] = "请先搜索并选择城市",
    [STR_SETTINGS_UNREADABLE] = "无法读取已保存的设置。请选择城市并重新保存。",
    [STR_SETTINGS_BUSY] = "无法应用设置：天气请求正在进行。请稍后重试。",
    [STR_SETTINGS_SAVE_FAILED] = "无法保存设置。已保留之前的设置。",
    [STR_SETTINGS_APPLY_FAILED] = "设置已保存但未能应用。请重新启动应用。",
    [STR_GOOGLE_CALENDAR] = "Google 日历",
    [STR_CONNECT] = "连接",
    [STR_DISCONNECT] = "断开连接",
    [STR_NOT_CONNECTED] = "未连接",
    [STR_CONNECTED] = "已连接",
    [STR_WAITING_FOR_BROWSER] = "请在浏览器中允许访问，然后返回",
    [STR_SIGNING_IN] = "正在登录...",
    [STR_LOADING_CALENDARS] = "正在加载日历...",
    [STR_SIGN_IN_FAILED] = "登录失败，请重试。",
    [STR_ACCESS_DENIED] = "未授予访问权限",
    [STR_RECONNECT_REQUIRED] = "Google 访问已过期，请在设置中重新连接。",
    [STR_CALENDAR_SYNC_FAILED] = "无法更新日历",
    [STR_CALENDAR_UNAVAILABLE] = "此版本不可用",
    [STR_DAYS] = "天数",
    [STR_TODAY] = "今天",
    [STR_TOMORROW] = "明天",
    [STR_ALL_DAY] = "全天",
    [STR_NO_EVENTS] = "没有日程",
    [STR_NO_TITLE] = "(无标题)",
    [STR_UPDATED] = "更新于",
    [STR_NO_CALENDARS] = "连接后将显示日历",
    // 天气
    [STR_WEATHER_CLEAR] = "晴",
    [STR_WEATHER_PARTLY_CLOUDY] = "少云",
    [STR_WEATHER_VARIABLE_CLOUDS] = "多云",
    [STR_WEATHER_OVERCAST] = "阴",
    [STR_WEATHER_FOG] = "雾",
    [STR_WEATHER_DRIZZLE] = "毛毛雨",
    [STR_WEATHER_ICE_DRIZZLE] = "冻毛毛雨",
    [STR_WEATHER_RAIN] = "雨",
    [STR_WEATHER_ICE_RAIN] = "冻雨",
    [STR_WEATHER_SNOW] = "雪",
    [STR_WEATHER_SHOWER] = "阵雨",
    [STR_WEATHER_SNOWFALL] = "降雪",
    [STR_WEATHER_THUNDERSTORM] = "雷暴",
    [STR_WEATHER_DEFAULT] = "天气",
};

typedef struct {
  const char *code;
  const char *const *texts;
} Language;

static const Language languages[] = {
    {"ru", lang_ru}, {"be", lang_be}, {"uk", lang_uk}, {"pl", lang_pl},
    {"de", lang_de}, {"fr", lang_fr}, {"es", lang_es}, {"it", lang_it},
    {"nl", lang_nl}, {"tr", lang_tr}, {"zh", lang_zh},
};

static const char *const *current_texts;

static char loaded_code[16];

void i18n_set_language(const char *code) {
  if (code == NULL || code[0] == '\0') {
    code = "en";
  }

  /* InkView reads the firmware dictionary only at startup; reload it when the
     reader language changed while InkMonthly was in the background. */
  if (strcmp(code, loaded_code) != 0) {
    LoadLanguage(code);
    snprintf(loaded_code, sizeof(loaded_code), "%s", code);
    fprintf(stderr, "i18n: language %s\n", code);
  }

  current_texts = NULL;

  /* Accept both "ru" and regional forms such as "pt_br" or "zh-cn". */
  const size_t length = strcspn(code, "_-");
  for (size_t i = 0; i < sizeof(languages) / sizeof(languages[0]); ++i) {
    if (strlen(languages[i].code) == length &&
        strncmp(code, languages[i].code, length) == 0) {
      current_texts = languages[i].texts;
      return;
    }
  }
}

const char *tr(StringId id) {
  if ((unsigned)id >= STR_COUNT || strings[id].english == NULL) {
    fprintf(stderr, "i18n: unknown string id %d\n", (int)id);
    return "?";
  }

  const StringEntry *entry = &strings[id];
  if (entry->system_key != NULL) {
    const char *text = GetLangText(entry->system_key);

    /* A missing key is returned unchanged (with or without '@'). */
    if (text != NULL && text[0] != '\0' &&
        strcmp(text, entry->system_key) != 0 &&
        strcmp(text, entry->system_key + 1) != 0) {
      return text;
    }
  }
  if (current_texts != NULL && current_texts[id] != NULL) {
    return current_texts[id];
  }
  return entry->english;
}

const char *i18n_detect_system_language(void) {
  const char *settings = GetLangText("@Settings");
  if (settings == NULL) return "en";
  
  if (strcmp(settings, "Настройки") == 0) return "ru";
  if (strcmp(settings, "Налады") == 0) return "be";
  if (strcmp(settings, "Налаштування") == 0) return "uk";
  if (strcmp(settings, "Ustawienia") == 0) return "pl";
  if (strcmp(settings, "Einstellungen") == 0) return "de";
  if (strcmp(settings, "Paramètres") == 0) return "fr";
  if (strcmp(settings, "Ajustes") == 0) return "es";
  if (strcmp(settings, "Impostazioni") == 0) return "it";
  if (strcmp(settings, "Instellingen") == 0) return "nl";
  if (strcmp(settings, "Ayarlar") == 0) return "tr";
  if (strcmp(settings, "设置") == 0) return "zh";
  
  return "en";
}