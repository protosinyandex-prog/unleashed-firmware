#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    I18nLangEn = 0,
    I18nLangRu = 1,
    I18nLangCount,
} I18nLang;

void i18n_load(void);
I18nLang i18n_get_lang(void);
void i18n_set_lang(I18nLang lang);
const char* i18n_tr(const char* str);

#ifdef __cplusplus
}
#endif
