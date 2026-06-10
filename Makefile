CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
LDFLAGS = -lm
BUILD_DIR = build

SRCS = src/vector.c src/matrix.c src/stats.c
OBJS = $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(SRCS))
OBJS_PIC = $(patsubst src/%.c,$(BUILD_DIR)/%_pic.o,$(SRCS))

STATIC_LIB = $(BUILD_DIR)/libmathlib.a
SHARED_LIB = $(BUILD_DIR)/libmathlib.so

.PHONY: all clean static shared demo test plugins loader

all: static shared demo test plugins loader

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Правило для об'єктних файлів (статична бібліотека)
$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Правило для PIC об'єктних файлів (динамічна бібліотека)
$(BUILD_DIR)/%_pic.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

# Статична бібліотека
static: $(STATIC_LIB)
$(STATIC_LIB): $(OBJS)
	ar rcs $@ $^

# Динамічна бібліотека
shared: $(SHARED_LIB)
$(SHARED_LIB): $(OBJS_PIC)
	$(CC) -shared -o $@ $^ $(LDFLAGS)

# Демонстраційні програми (статичне та динамічне зв'язування)
demo: static shared
	$(CC) $(CFLAGS) examples/demo.c $(STATIC_LIB) $(LDFLAGS) -o $(BUILD_DIR)/demo_static
	$(CC) $(CFLAGS) examples/demo.c -L$(BUILD_DIR) -lmathlib $(LDFLAGS) -o $(BUILD_DIR)/demo_dynamic

# Тести
test: static shared
	$(CC) $(CFLAGS) tests/test_mathlib.c -L$(BUILD_DIR) -lmathlib $(LDFLAGS) -o $(BUILD_DIR)/test
	LD_LIBRARY_PATH=$(BUILD_DIR) ./$(BUILD_DIR)/test

# Плагіни (динамічні бібліотеки)
plugins: $(BUILD_DIR)/plugin_trig.so $(BUILD_DIR)/plugin_complex.so

$(BUILD_DIR)/plugin_trig.so: plugins/plugin_trig.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@ $(LDFLAGS)

$(BUILD_DIR)/plugin_complex.so: plugins/plugin_complex.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@ $(LDFLAGS)

# Завантажувач плагінів
loader:
	$(CC) -Iinclude -Iplugins examples/plugin_loader.c -ldl -o $(BUILD_DIR)/plugin_loader

clean:
	rm -rf $(BUILD_DIR)