#ifndef DISPLAY_H
#define DISPLAY_H

#include "display_interface.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Инициализация отображения
 * @return 0 в случае успеха, ненулевое значение в случае ошибки
 */
int init_display(void);

/**
 * Отображение текста на экране
 * @param text Текст для отображения
 */
void display_text(const char* text);

/**
 * Завершение работы с отображением
 */
void cleanup_display(void);

/**
 * Получение интерфейса отображения
 * @return Указатель на интерфейс отображения
 */
const display_interface_t* get_display_interface(void);

#ifdef __cplusplus
}
#endif

#endif // DISPLAY_H