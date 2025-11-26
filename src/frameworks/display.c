#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Включаем заголовочные файлы модулей
#include "display.h"
#include "display_interface.h"

// Определяем strdup для совместимости, если не поддерживается
#ifndef HAVE_STRDUP
char *strdup(const char *s) {
    size_t len = strlen(s) + 1;
    char *new = malloc(len);
    if (new == NULL) return NULL;
    return memcpy(new, s, len);
}
#endif

/**
 * Структура для хранения состояния отображения
 */
typedef struct {
    int initialized;
    char* text;
} display_state_t;

// Глобальное состояние отображения
static display_state_t display_state = {0, NULL};

// Интерфейс отображения
static display_interface_t g_display_interface = {
    .init = init_display,
    .display_text = display_text,
    .cleanup = cleanup_display
};

int init_display(void) {
    // Инициализация состояния
    display_state.initialized = 1;
    display_state.text = NULL;
    
    printf("Отображение инициализировано\n");
    return 0; // Успешно
}

void display_text(const char* text) {
    if (!display_state.initialized) {
        fprintf(stderr, "Ошибка: отображение не инициализировано\n");
        return;
    }
    
    if (text == NULL) {
        fprintf(stderr, "Ошибка: пустой текст для отображения\n");
        return;
    }
    
    // Освобождаем предыдущий текст
    if (display_state.text != NULL) {
        free(display_state.text);
    }
    
    // Копируем новый текст
    display_state.text = strdup(text);
    if (display_state.text == NULL) {
        fprintf(stderr, "Ошибка выделения памяти для текста\n");
        return;
    }
    
    // Выводим текст на экран
    printf("Отображается текст: %s\n", text);
}

void cleanup_display(void) {
    if (display_state.initialized) {
        // Освобождаем выделенную память
        if (display_state.text != NULL) {
            free(display_state.text);
            display_state.text = NULL;
        }
        
        display_state.initialized = 0;
        printf("Отображение очищено\n");
    }
}

/**
 * Получение интерфейса отображения
 * @return Указатель на интерфейс отображения
 */
const display_interface_t* get_display_interface(void) {
    return &g_display_interface;
}