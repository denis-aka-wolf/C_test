#ifndef DISPLAY_INTERFACE_H
#define DISPLAY_INTERFACE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Интерфейс отображения
 */
typedef struct display_interface_t {
    /**
     * Инициализация отображения
     * @return 0 в случае успеха, ненулевое значение в случае ошибки
     */
    int (*init)(void);
    
    /**
     * Отображение текста на экране
     * @param text Текст для отображения
     */
    void (*display_text)(const char* text);
    
    /**
     * Завершение работы с отображением
     */
    void (*cleanup)(void);
} display_interface_t;

#ifdef __cplusplus
}
#endif

#endif // DISPLAY_INTERFACE_H