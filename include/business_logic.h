#ifndef BUSINESS_LOGIC_H
#define BUSINESS_LOGIC_H

#include "display_interface.h"
#include "business_logic_interface.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Тип данных для представления записи
 */
typedef struct {
    int id;
    char* name;
    char* data;
} record_t;

/**
 * Инициализация бизнес-логики
 * @return 0 в случае успеха, ненулевое значение в случае ошибки
 */
int init_business_logic(void);

/**
 * Создание новой записи
 * @param name Имя записи
 * @param data Данные записи
 * @return Указатель на новую запись или NULL в случае ошибки
 */
record_t* create_record(const char* name, const char* data);

/**
 * Получение записи по ID
 * @param id ID записи
 * @return Указатель на запись или NULL если не найдена
 */
record_t* get_record(int id);

/**
 * Обновление записи
 * @param id ID записи
 * @param name Новое имя записи
 * @param data Новые данные записи
 * @return 0 в случае успеха, ненулевое значение в случае ошибки
 */
int update_record(int id, const char* name, const char* data);

/**
 * Удаление записи
 * @param id ID записи
 * @return 0 в случае успеха, ненулевое значение в случае ошибки
 */
int delete_record(int id);

/**
 * Получение списка всех записей
 * @param count Указатель на переменную для получения количества записей
 * @return Массив указателей на записи или NULL в случае ошибки
 */
record_t** get_all_records(int* count);

/**
 * Освобождение памяти записи
 * @param record Указатель на запись
 */
void free_record(record_t* record);

/**
 * Завершение работы с бизнес-логикой
 */
void cleanup_business_logic(void);

/**
 * Получение интерфейса бизнес-логики
 * @return Указатель на интерфейс бизнес-логики
 */
const business_logic_interface_t* get_business_logic_interface(void);

/**
 * Установка интерфейса отображения
 * @param display_intf Интерфейс отображения
 */
void set_display_interface(const display_interface_t* display_intf);

#ifdef __cplusplus
}
#endif

#endif // BUSINESS_LOGIC_H
