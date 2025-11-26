# Makefile для проекта C с чистой архитектурой

# Компилятор
CC = gcc

# Флаги компиляции
CFLAGS = -Wall -Wextra -std=c99 -O0 -g

# Директории
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build

# Имя исполняемого файла
TARGET = clean_arch_app

# Все исходные файлы
SOURCES = $(wildcard $(SRC_DIR)/**/*.c)
# Объектные файлы
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Цели
.PHONY: all clean run debug

all: $(TARGET)

# Создание директории для объектных файлов
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Сборка исполняемого файла
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -I$(INC_DIR) -o $@ $^

# Компиляция объектных файлов
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

# Запуск программы
run: $(TARGET)
	./$(TARGET)

# Отладка программы
debug: CFLAGS += -DDEBUG
debug: $(TARGET)
	gdb ./$(TARGET)

# Очистка
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Проверка зависимостей
depend:
	$(CC) -MM $(CFLAGS) -I$(INC_DIR) $(SOURCES) > .depend

# Подключение зависимостей
-include .depend