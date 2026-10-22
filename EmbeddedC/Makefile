# 編譯並執行單一題目：
#   mingw32-make t=leetcode/0206_reverse_list
# 清除產物：
#   mingw32-make clean
#
# 產物放在 build/<題目路徑>/test.exe。
# MinGW gcc 沒有 ASan，因此只開 UBSan 的 trap 模式：遇到未定義行為時程式直接中止。

CC       := gcc
CFLAGS   := -std=c11 -Wall -Wextra -g -fsanitize=undefined -fsanitize-trap=all -fno-builtin
CPPFLAGS := -Icommon

BUILD_DIR := build

# 去掉結尾的斜線，讓 t=leetcode/0206_reverse_list/ 也能用
T := $(patsubst %/,%,$(subst \,/,$(t)))

ifeq ($(OS),Windows_NT)
# 固定使用 cmd.exe，在 PowerShell 與 Git Bash 下行為一致
SHELL       := cmd.exe
.SHELLFLAGS := /c
EXE         := .exe
win_path     = $(subst /,\,$(1))
MKDIR_P      = if not exist "$(call win_path,$(1))" mkdir "$(call win_path,$(1))"
RM_RF        = if exist "$(call win_path,$(1))" rmdir /s /q "$(call win_path,$(1))"
RUN          = "$(call win_path,$(1))"
else
EXE         :=
MKDIR_P      = mkdir -p "$(1)"
RM_RF        = rm -rf "$(1)"
RUN          = "./$(1)"
endif

TARGET  := $(BUILD_DIR)/$(T)/test$(EXE)
SOURCES := $(T)/solution.c $(T)/test.c
HEADERS := $(T)/solution.h common/test_assert.h

.PHONY: run clean

run: $(TARGET)
	$(call RUN,$(TARGET))

$(TARGET): $(SOURCES) $(HEADERS)
	$(call MKDIR_P,$(dir $@))
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) -o $@

# 沒有指定 t，或題目資料夾缺檔時給出明確訊息
ifneq ($(filter run,$(if $(MAKECMDGOALS),$(MAKECMDGOALS),run)),)
ifeq ($(T),)
$(error Usage: mingw32-make t=leetcode/0206_reverse_list)
endif
ifneq ($(words $(wildcard $(SOURCES) $(T)/solution.h)),3)
$(error "$(T)" must contain solution.h, solution.c and test.c)
endif
endif

clean:
	$(call RM_RF,$(BUILD_DIR))
