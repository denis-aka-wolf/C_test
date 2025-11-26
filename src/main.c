#include <stdio.h>
#include <stdlib.h>

// Включаем заголовочные файлы модулей
#include "display.h"
#include "business_logic.h"
#include "display_interface.h"
#include "business_logic_interface.h"

int main(int argc, char *argv[]) {
    printf("Запуск приложения с чистой архитектурой\n");
    
    // Получаем интерфейсы
    const display_interface_t* display_intf = get_display_interface();
    const business_logic_interface_t* business_logic_intf = get_business_logic_interface();
    
    // Инициализация бизнес-логики через интерфейс
    if (business_logic_intf->init() != 0) {
        fprintf(stderr, "Ошибка инициализации бизнес-логики\n");
        return 1;
    }
    
    // Инициализация отображения через интерфейс
    if (display_intf->init() != 0) {
        fprintf(stderr, "Ошибка инициализации отображения\n");
        return 1;
    }
    
    // Устанавливаем интерфейс отображения в бизнес-логике
    set_display_interface(display_intf);
    
    // Создание записи через интерфейс бизнес-логики
    record_t* record = business_logic_intf->create_record("Тестовая запись", "Данные записи");
    if (record != NULL) {
        printf("Создана запись с ID: %d\n", record->id);
        
        // Отображение текста через интерфейс отображения
        display_intf->display_text("Привет, мир! Запись создана.");
        
        // Получение записи по ID через интерфейс бизнес-логики
        record_t* retrieved_record = business_logic_intf->get_record(record->id);
        if (retrieved_record != NULL) {
            printf("Получена запись: %s (ID: %d)\n", retrieved_record->name, retrieved_record->id);
        }
        
        // Обновление записи через интерфейс бизнес-логики
        if (business_logic_intf->update_record(record->id, "Обновленная запись", "Обновленные данные")) {
            printf("Запись успешно обновлена\n");
        }
        
        // Отображение обновленного текста через интерфейс отображения
        display_intf->display_text("Запись обновлена");
    }
    
    // Ожидание ввода пользователя для закрытия
    printf("Нажмите Enter для выхода...\n");
    getchar();
    
    // Завершение отображения через интерфейс
    display_intf->cleanup();
    
    // Завершение бизнес-логики через интерфейс
    business_logic_intf->cleanup();
    
    return 0;
}