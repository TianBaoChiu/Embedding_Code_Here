# 編譯並執行單一題目：
#   mingw32-make t=leetcode/0206_reverse_list
# C++ 題一樣的用法（資料夾裡是 solution.hpp、solution.cpp、test.cpp，會自動改用 g++）：
#   mingw32-make t=cpp/<題名>
# 清除產物：
#   mingw32-make clean
#
# 產物放在 build/<題目路徑>/test.exe。
# MinGW gcc 沒有 ASan，因此只開 UBSan 的 trap 模式：遇到未定義行為時程式直接中止。

CC       := gcc
CFLAGS   := -std=c11 -Wall -Wextra -g -fsanitize=undefined -fsanitize-trap=all -fno-builtin
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g -fsanitize=undefined -fsanitize-trap=all -fno-builtin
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
# 題目資料夾裡有 solution.cpp 就當 C++ 題，用 g++ 編；否則是 C 題，用 gcc 編
ifneq ($(wildcard $(T)/solution.cpp),)
COMPILE := $(CXX) $(CPPFLAGS) $(CXXFLAGS)
SOURCES := $(T)/solution.cpp $(T)/test.cpp
SOL_H   := $(T)/solution.hpp
else
COMPILE := $(CC) $(CPPFLAGS) $(CFLAGS)
SOURCES := $(T)/solution.c $(T)/test.c
SOL_H   := $(T)/solution.h
endif
HEADERS := $(SOL_H) common/test_assert.h

.PHONY: run clean

run: $(TARGET)
	$(call RUN,$(TARGET))

$(TARGET): $(SOURCES) $(HEADERS)
	$(call MKDIR_P,$(dir $@))
	$(COMPILE) $(SOURCES) -o $@

# 沒有指定 t，或題目資料夾缺檔時給出明確訊息
ifneq ($(filter run,$(if $(MAKECMDGOALS),$(MAKECMDGOALS),run)),)
ifeq ($(T),)
$(error Usage: mingw32-make t=leetcode/0206_reverse_list)
endif
ifneq ($(words $(wildcard $(SOURCES) $(SOL_H))),3)
$(error "$(T)" must contain solution.h, solution.c and test.c (C++: solution.hpp, solution.cpp and test.cpp))
endif
endif

clean:
	$(call RM_RF,$(BUILD_DIR))
