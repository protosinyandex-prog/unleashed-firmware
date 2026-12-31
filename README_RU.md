# Flipper Zero Unleashed — RU / EN Mod

Форк [DarkFlippers/unleashed-firmware](https://github.com/DarkFlippers/unleashed-firmware) с кириллицей, переключателем **EN / RU** и словарём на SD-карте (`/ext/lang_ru.txt`, 32 КБ).
Fork with Cyrillic font (`u8g2_font_5x7_t_cyrillic`), in-menu **EN / RU** switcher, and 32 KB SD-card dictionary.

## Русский
- **Язык в меню:** `Settings → System → Language` (`English` ↔ `Russian`), сохраняется в `/int/.lang`.
- **Установка:** прошейте `.tgz` через qFlipper или с SD-карты (`Browser → update → ... → update.fuf → Run in App`), скопируйте `lang_ru.txt` в корень SD-карты (`/ext/lang_ru.txt`) и выберите `Russian`.
- **Редактирование:** меняйте строки `English=Русский` (UTF-8, до 32 КБ) в `/ext/lang_ru.txt` и перезагрузите Flipper.

## English
- **Language menu:** `Settings → System → Language` (`English` ↔ `Russian`), saved in `/int/.lang`.
- **Install:** flash the `.tgz` via qFlipper or SD card (`Browser → update → ... → update.fuf → Run in App`), copy `lang_ru.txt` to the SD card root (`/ext/lang_ru.txt`), and select `Russian`.
- **Customize:** edit `English=Русский` lines (UTF-8, up to 32 KB) in `/ext/lang_ru.txt` and reboot Flipper.
