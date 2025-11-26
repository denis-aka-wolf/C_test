#ifndef BUSINESS_LOGIC_INTERFACE_H
#define BUSINESS_LOGIC_INTERFACE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Интерфейс бизнес-логики
 */
typedef struct business_logic_interface_t {
    /**
     * Инициализация бизнес-логики
     * @return 0 в случае успеха, ненулевое значение в случае ошибки
     */
    int (*init)(void);
    
    /**
     * Создание новой записи
     * @param name Имя записи
     * @param data Данные записи
     * @return Указатель на новую запись или NULL в случае ошибки
     */
    void* (*create_record)(const char* name, const char* data);
    
    /**
     * Получение записи по ID
     * @param id ID записи
     * @return Указатель на запись или NULL если не найдена
     */
    void* (*get_record)(int id);
    
    /**
     * Обновление записи
     * @param id ID записи
     * @param name Новое имя записи
     * @param data Новые данные записи
     * @return 0 в случае успеха, ненулевое значение в случае ошибки
     */
    int (*update_record)(int id, const char* name, const char* data);
    
    /**
     * Удаление записи
     * @param id ID записи
     * @return 0 в случае успеха, ненулевое значение в случае ошибки
     */
    int (*delete_record)(int id);
    
    /**
     * Получение списка всех записей
     * @param count Указатель на переменную для получения количества записей
     * @return Массив указателей на записи или NULL в случае ошибки
     */
    void** (*get_all_records)(int* count);
    
    /**
     * Освобождение памяти записи
     * @param record Указатель на запись
     */
    void (*free_record)(void* record);
    
    /**
     * Завершение работы с бизнес-логикой
     */
    void (*cleanup)(void);
} business_logic_interface_t;

#ifdef __cplusplus
}
#endif

#endif // BUSINESS_LOGIC_INTERFACE_H