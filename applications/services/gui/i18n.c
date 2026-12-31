#include "i18n.h"
#include <furi.h>
#include <storage/storage.h>
#include <string.h>
#include <stdlib.h>

#define I18N_CONFIG_PATH INT_PATH(".lang")
#define I18N_DICT_PATH   EXT_PATH("lang_ru.txt")
#define I18N_MAX_BUF     32768

static I18nLang i18n_current_lang = I18nLangEn;

typedef struct {
    char* en;
    char* ru;
} I18nEntry;

static I18nEntry* i18n_entries = NULL;
static size_t i18n_count = 0;
static char* i18n_buf = NULL;

static void i18n_dict_free(void) {
    if(i18n_entries) {
        free(i18n_entries);
        i18n_entries = NULL;
    }
    if(i18n_buf) {
        free(i18n_buf);
        i18n_buf = NULL;
    }
    i18n_count = 0;
}

static void i18n_dict_load(void) {
    i18n_dict_free();
    if(i18n_current_lang != I18nLangRu) return;

    Storage* storage = furi_record_open(RECORD_STORAGE);
    File* file = storage_file_alloc(storage);
    if(storage_file_open(file, I18N_DICT_PATH, FSAM_READ, FSOM_OPEN_EXISTING)) {
        uint64_t size = storage_file_size(file);
        if(size > 0 && size <= I18N_MAX_BUF) {
            i18n_buf = malloc(size + 1);
            if(i18n_buf) {
                uint16_t read = storage_file_read(file, i18n_buf, size);
                i18n_buf[read] = '\0';

                size_t cap = 0;
                for(char* p = i18n_buf; *p; p++) {
                    if(*p == '=') cap++;
                }
                if(cap > 0) {
                    i18n_entries = malloc(sizeof(I18nEntry) * cap);
                    if(i18n_entries) {
                        char* line = i18n_buf;
                        while(*line && i18n_count < cap) {
                            char* nl = strchr(line, '\n');
                            if(nl) *nl = '\0';
                            size_t len = strlen(line);
                            if(len > 0 && line[len - 1] == '\r') line[len - 1] = '\0';

                            char* eq = strchr(line, '=');
                            if(eq && eq != line && *(eq + 1) != '\0') {
                                *eq = '\0';
                                i18n_entries[i18n_count].en = line;
                                i18n_entries[i18n_count].ru = eq + 1;
                                i18n_count++;
                            }
                            if(!nl) break;
                            line = nl + 1;
                        }
                    }
                }
            }
        }
        storage_file_close(file);
    }
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
}

void i18n_load(void) {
    Storage* storage = furi_record_open(RECORD_STORAGE);
    File* file = storage_file_alloc(storage);
    uint8_t val = 0;
    if(storage_file_open(file, I18N_CONFIG_PATH, FSAM_READ, FSOM_OPEN_EXISTING)) {
        if(storage_file_read(file, &val, 1) == 1 && val < I18nLangCount) {
            i18n_current_lang = (I18nLang)val;
        }
        storage_file_close(file);
    }
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
    i18n_dict_load();
}

I18nLang i18n_get_lang(void) {
    return i18n_current_lang;
}

void i18n_set_lang(I18nLang lang) {
    if(lang >= I18nLangCount) return;
    i18n_current_lang = lang;
    Storage* storage = furi_record_open(RECORD_STORAGE);
    File* file = storage_file_alloc(storage);
    uint8_t val = (uint8_t)lang;
    if(storage_file_open(file, I18N_CONFIG_PATH, FSAM_WRITE, FSOM_CREATE_ALWAYS)) {
        storage_file_write(file, &val, 1);
        storage_file_close(file);
    }
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
    i18n_dict_load();
}

const char* i18n_tr(const char* str) {
    if(!str || i18n_current_lang == I18nLangEn || !i18n_entries) return str;
    for(size_t i = 0; i < i18n_count; i++) {
        if(strcmp(str, i18n_entries[i].en) == 0) {
            return i18n_entries[i].ru;
        }
    }
    return str;
}
