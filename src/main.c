#include <stdio.h>
#include <stdlib.h>

// Включаем заголовочные файлы модулей
#include "display.h"
#include "business_logic.h"

int main(int argc, char *argv[]) {
    printf("Запуск приложения с чистой архитектурой\n");
    
    // Инициализация бизнес-логики
    if (init_business_logic() != 0) {
        fprintf(stderr, "Ошибка инициализации бизнес-логики\n");
        return 1;
    }
    
    // Инициализация отображения
    if (init_display() != 0) {
        fprintf(stderr, "Ошибка инициализации отображения\n");
        return 1;
    }
    
    // Создание записи через бизнес-логику
    record_t* record = create_record("Тестовая запись", "Данные записи");
    if (record != NULL) {
        printf("Создана запись с ID: %d\n", record->id);
        
        // Отображение текста через бизнес-логику
        display_text("Привет, мир! Запись создана.");
        
        // Получение записи по ID
        record_t* retrieved_record = get_record(record->id);
        if (retrieved_record != NULL) {
            printf("Получена запись: %s (ID: %d)\n", retrieved_record->name, retrieved_record->id);
        }
        
        // Обновление записи
        if (update_record(record->id, "Обновленная запись", "Обновленные данные")) {
            printf("Запись успешно обновлена\n");
        }
        
        // Отображение обновленного текста
        display_text("Запись обновлена");
    }
    
    // Ожидание ввода пользователя для закрытия
    printf("Нажмите Enter для выхода...\n");
    getchar();
    
    // Завершение отображения
    cleanup_display();
    
    // Завершение бизнес-логики
    cleanup_business_logic();
    
    return 0;
}