#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "business_logic.h"
#include "display_interface.h"
#include "business_logic_interface.h"

// Глобальный интерфейс отображения
static const display_interface_t* g_display_interface = NULL;

// Установка интерфейса отображения
void set_display_interface(const display_interface_t* display_intf) {
    g_display_interface = display_intf;
}

/**
 * Вспомогательная функция для копирования строки
 * @param s Исходная строка
 * @return Копия строки или NULL в случае ошибки
 */
static char* my_strdup(const char* s) {
    if (s == NULL) return NULL;
    size_t len = strlen(s) + 1;
    char *new = malloc(len);
    if (new == NULL) return NULL;
    return memcpy(new, s, len);
}

// Структура для хранения состояния бизнес-логики
typedef struct {
    int initialized;
    record_t** records;
    int capacity;
    int count;
} business_logic_state_t;

// Глобальное состояние бизнес-логики
static business_logic_state_t business_state = {0, NULL, 0, 0};

// Вспомогательная функция для поиска записи по ID
static record_t* find_record_by_id(int id) {
    if (!business_state.initialized || business_state.records == NULL) {
        return NULL;
    }
    
    for (int i = 0; i < business_state.count; i++) {
        if (business_state.records[i] != NULL && business_state.records[i]->id == id) {
            return business_state.records[i];
        }
    }
    return NULL;
}

/**
 * Инициализация бизнес-логики
 * @return 0 в случае успеха, ненулевое значение в случае ошибки
 */
int init_business_logic(void) {
    // Инициализация состояния
    business_state.initialized = 1;
    business_state.records = NULL;
    business_state.capacity = 0;
    business_state.count = 0;
    
    printf("Business logic initialized\n");
    return 0; // Успешно
}

/**
 * Создание новой записи
 * @param name Имя записи
 * @param data Данные записи
 * @return Указатель на новую запись или NULL в случае ошибки
 */
record_t* create_record(const char* name, const char* data) {
    if (!business_state.initialized) {
        fprintf(stderr, "Error: business logic not initialized\n");
        return NULL;
    }
    
    if (name == NULL || data == NULL) {
        fprintf(stderr, "Error: empty parameters for creating record\n");
        return NULL;
    }
    
    // Выделяем память для новой записи
    record_t* new_record = malloc(sizeof(record_t));
    if (new_record == NULL) {
        fprintf(stderr, "Error allocating memory for new record\n");
        return NULL;
    }
    
    // Инициализируем поля записи
    new_record->id = business_state.count + 1;
    new_record->name = my_strdup(name);
    new_record->data = my_strdup(data);
    
    if (new_record->name == NULL || new_record->data == NULL) {
        fprintf(stderr, "Error allocating memory for record data\n");
        free_record(new_record);
        return NULL;
    }
    
    // Увеличиваем размер массива, если необходимо
    if (business_state.count >= business_state.capacity) {
        int new_capacity = (business_state.capacity == 0) ? 4 : business_state.capacity * 2;
        record_t** new_records = realloc(business_state.records, new_capacity * sizeof(record_t*));
        if (new_records == NULL) {
            fprintf(stderr, "Error reallocating memory for records\n");
            free_record(new_record);
            return NULL;
        }
        
        business_state.records = new_records;
        business_state.capacity = new_capacity;
    }
    
    // Добавляем запись в массив
    business_state.records[business_state.count] = new_record;
    business_state.count++;
    
    // Выводим сообщение через интерфейс отображения, если он установлен
    if (g_display_interface != NULL && g_display_interface->display_text != NULL) {
        char message[256];
        snprintf(message, sizeof(message), "Создана запись с ID: %d", new_record->id);
        g_display_interface->display_text(message);
    } else {
        printf("Created new record with ID: %d\n", new_record->id);
    }
    
    return new_record;
}

/**
 * Получение записи по ID
 * @param id ID записи
 * @return Указатель на запись или NULL если не найдена
 */
record_t* get_record(int id) {
    if (!business_state.initialized) {
        fprintf(stderr, "Error: business logic not initialized\n");
        return NULL;
    }
    
    return find_record_by_id(id);
}

/**
 * Обновление записи
 * @param id ID записи
 * @param name Новое имя записи
 * @param data Новые данные записи
 * @return 0 в случае успеха, ненулевое значение в случае ошибки
 */
int update_record(int id, const char* name, const char* data) {
    if (!business_state.initialized) {
        fprintf(stderr, "Error: business logic not initialized\n");
        return -1;
    }
    
    if (name == NULL || data == NULL) {
        fprintf(stderr, "Error: empty parameters for updating record\n");
        return -1;
    }
    
    record_t* record = find_record_by_id(id);
    if (record == NULL) {
        fprintf(stderr, "Error: record with ID %d not found\n", id);
        return -1;
    }
    
    // Освобождаем старые данные
    free(record->name);
    free(record->data);
    
    // Копируем новые данные
    record->name = my_strdup(name);
    record->data = my_strdup(data);
    
    if (record->name == NULL || record->data == NULL) {
        fprintf(stderr, "Error allocating memory for updated record data\n");
        return -1;
    }
    
    // Выводим сообщение через интерфейс отображения, если он установлен
    if (g_display_interface != NULL && g_display_interface->display_text != NULL) {
        char message[256];
        snprintf(message, sizeof(message), "Обновлена запись с ID: %d", id);
        g_display_interface->display_text(message);
    } else {
        printf("Updated record with ID: %d\n", id);
    }
    
    return 0;
}

/**
 * Удаление записи
 * @param id ID записи
 * @return 0 в случае успеха, ненулевое значение в случае ошибки
 */
int delete_record(int id) {
    if (!business_state.initialized) {
        fprintf(stderr, "Error: business logic not initialized\n");
        return -1;
    }
    
    record_t* record = find_record_by_id(id);
    if (record == NULL) {
        fprintf(stderr, "Error: record with ID %d not found\n", id);
        return -1;
    }
    
    // Находим индекс записи
    int index = -1;
    for (int i = 0; i < business_state.count; i++) {
        if (business_state.records[i] == record) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        fprintf(stderr, "Error: record with ID %d not found in array\n", id);
        return -1;
    }
    
    // Удаляем запись
    free_record(record);
    
    // Сдвигаем оставшиеся записи
    for (int i = index; i < business_state.count - 1; i++) {
        business_state.records[i] = business_state.records[i + 1];
    }
    
    business_state.count--;
    
    // Выводим сообщение через интерфейс отображения, если он установлен
    if (g_display_interface != NULL && g_display_interface->display_text != NULL) {
        char message[256];
        snprintf(message, sizeof(message), "Удалена запись с ID: %d", id);
        g_display_interface->display_text(message);
    } else {
        printf("Deleted record with ID: %d\n", id);
    }
    
    return 0;
}

/**
 * Получение списка всех записей
 * @param count Указатель на переменную для получения количества записей
 * @return Массив указателей на записи или NULL в случае ошибки
 */
record_t** get_all_records(int* count) {
    if (!business_state.initialized) {
        fprintf(stderr, "Error: business logic not initialized\n");
        *count = 0;
        return NULL;
    }
    
    *count = business_state.count;
    return business_state.records;
}

/**
 * Освобождение памяти записи
 * @param record Указатель на запись
 */
void free_record(record_t* record) {
    if (record != NULL) {
        if (record->name != NULL) {
            free(record->name);
        }
        if (record->data != NULL) {
            free(record->data);
        }
        free(record);
    }
}

/**
 * Завершение работы с бизнес-логикой
 */
void cleanup_business_logic(void) {
    if (business_state.initialized) {
        // Освобождаем все записи
        for (int i = 0; i < business_state.count; i++) {
            free_record(business_state.records[i]);
        }
        
        // Освобождаем массив записей
        if (business_state.records != NULL) {
            free(business_state.records);
        }
        
        business_state.initialized = 0;
        business_state.records = NULL;
        business_state.capacity = 0;
        business_state.count = 0;
        
        printf("Business logic cleaned up\n");
    }
}

/**
 * Получение интерфейса бизнес-логики
 * @return Указатель на интерфейс бизнес-логики
 */
const business_logic_interface_t* get_business_logic_interface(void) {
    static business_logic_interface_t interface = {
        .init = (int (*)(void))init_business_logic,
        .create_record = (void* (*)(const char*, const char*))create_record,
        .get_record = (void* (*)(int))get_record,
        .update_record = (int (*)(int, const char*, const char*))update_record,
        .delete_record = (int (*)(int))delete_record,
        .get_all_records = (void** (*)(int*))get_all_records,
        .free_record = (void (*)(void*))free_record,
        .cleanup = (void (*)(void))cleanup_business_logic
    };
    return &interface;
}
