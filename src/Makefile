# src makefile
CPPCHK := cppcheck
SUPPRESS_FLAGS = --suppress=missingIncludeSystem --suppress=checkersReport
CPPCHK_FLAGS = --enable=all $(foreach DIR, $(INC_DIRS), -I$(DIR)) $(SUPPRESS_FLAGS)



BUILD_DIR := ../build
EXT_INC_DIRS := /include /interface /utils /middleware $(wildcard /libraries/*/source/include) /libraries-mbedtls-include-mbedtls /libraries/coreHTTP/source/dependency/3rdparty/http_parser
EXT_DIR := ../../tuya-iot-core-sdk
EXT_LIB_DIR := $(EXT_DIR)/build/lib

INC_DIRS := $(foreach DIR, $(EXT_INC_DIRS), $(EXT_DIR)$(DIR)) ../include/

SRC := $(wildcard *.c)
OBJ := $(patsubst %.c, $(BUILD_DIR)/%.o, $(SRC))
TARGET := $(BUILD_DIR)/tuya-daemon

CFLAGS := -Wall -Wextra -g $(foreach DIR, $(INC_DIRS), -I$(DIR)) -Wno-unused-parameter
LDLIBS := -llink_core -lmiddleware_implementation -lplatform_port -lutils_modules
LDFLAGS := -g -L$(EXT_LIB_DIR) -Wl,-rpath=$(EXT_LIB_DIR)

.PHONY: all clean check

all: $(TARGET)

$(TARGET): $(OBJ)
	@echo "Linking $(TARGET)"
	@$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(BUILD_DIR)
	@$(CC) -c $(CFLAGS) $< -o $@
	@echo "Compiling $<"

check: $(SRC)
	$(CPPCHK) $(CPPCHK_FLAGS) $^ 

clean:
	@echo "Removing .o files and binary"
	@$(RM) $(OBJ) $(TARGET)
	@echo "Deleting build dir"
	@rmdir $(BUILD_DIR)