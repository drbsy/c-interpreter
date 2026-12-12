TARGET := interp
SRC    := $(wildcard src/*.c)
OBJ    := $(patsubst src/%.c,build/%.o,$(SRC))
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -g -O0 -MMD -MP -Isrc

ifeq ($(OS),Windows_NT)
  SHELL := cmd.exe
  EXE   := .exe
  MKDIR := if not exist build mkdir build
  CLEAN := if exist build rmdir /s /q build & if exist $(TARGET).exe del /q $(TARGET).exe
  RUN   := $(TARGET).exe
else
  EXE   :=
  MKDIR := mkdir -p build
  CLEAN := rm -rf build $(TARGET)
  RUN   := ./$(TARGET)
endif

all: $(TARGET)$(EXE)

$(TARGET)$(EXE): $(OBJ)
	gcc $(OBJ) -o $@ -lm

build/%.o: src/%.c
	@$(MKDIR)
	gcc $(CFLAGS) -c $< -o $@

run: all
	$(RUN) $(FILE)

clean:
	$(CLEAN)

.PHONY: all run clean

-include $(OBJ:.o=.d)