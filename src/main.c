#include <stdio.h>
#include <stdlib.h>

// Включаем заголовочные файлы модулей
#include "display.h"

int main(int argc, char *argv[]) {
    printf("Запуск приложения с чистой архитектурой\n");
    
    // Инициализация отображения
    if (init_display() != 0) {
        fprintf(stderr, "Ошибка инициализации отображения\n");
        return 1;
    }
    
    // Отображение текста
    display_text("Привет, мир!");
    
    // Ожидание ввода пользователя для закрытия
    printf("Нажмите Enter для выхода...\n");
    getchar();
    
    // Завершение отображения
    cleanup_display();
    
    return 0;
}