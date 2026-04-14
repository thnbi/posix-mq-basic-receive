CC      = gcc
CFLAGS  = -Wall -Wextra -pedantic -std=c11 -D_POSIX_C_SOURCE=200809L
LDFLAGS = -lrt

SRC_DIR   = src
BUILD_DIR = build

TARGETS = $(BUILD_DIR)/sender \
          $(BUILD_DIR)/receiver_blocking \
          $(BUILD_DIR)/receiver_nonblocking \
          $(BUILD_DIR)/receiver_timeout

.PHONY: all clean

all: $(TARGETS)

$(BUILD_DIR)/%: $(SRC_DIR)/%.c $(SRC_DIR)/common.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)
