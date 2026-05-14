# Project makefile

EXT_DIR := ../tuya-iot-core-sdk

.PHONY: all src clean check

all: src

src: ext
	$(MAKE) -C src

ext:
	cmake -S $(EXT_DIR) -DBUILD_SHARED_LIBS=ON -B $(EXT_DIR)/build
	cmake --build $(EXT_DIR)/build
check:
	$(MAKE) -C src check

clean:
	$(MAKE) -C src clean