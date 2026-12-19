# Cross-platform build (Windows via w64devkit/MSYS2 make, Linux, macOS)
#   make                 debug build
#   make BUILD=release   optimized build
#   make run / make clean
# Every .cpp file in this folder (and src/, if you add one) is compiled into one program.
#
# Windows: raylib is expected in RAYLIB_DIR (override with make RAYLIB_DIR=...).
# Linux/macOS: raylib is found via pkg-config, falling back to standard libs.

BUILD ?= debug

ifeq ($(OS),Windows_NT)
    PLATFORM := windows
else
    UNAME_S := $(shell uname -s)
    ifeq ($(UNAME_S),Darwin)
        PLATFORM := macos
    else
        PLATFORM := linux
    endif
endif

CXX      := g++
CXXFLAGS := --std=c++20 -fsyntax-only -Wconversion -Wdouble-promotion src/main.cpp
LDFLAGS  :=
LDLIBS   :=

ifeq ($(PLATFORM),windows)
    EXEEXT     := .exe
    RAYLIB_DIR ?= C:/raylib/w64devkit
    CXXFLAGS   += -I$(RAYLIB_DIR)/include
    LDFLAGS    += -L$(RAYLIB_DIR)/lib
    LDLIBS     += -lraylib -lopengl32 -lgdi32 -lwinmm
else
    EXEEXT :=
    RAYLIB_CFLAGS := $(shell pkg-config --cflags raylib 2>/dev/null)
    RAYLIB_LIBS   := $(shell pkg-config --libs raylib 2>/dev/null)
    ifeq ($(PLATFORM),macos)
        CXX := clang++
        LDLIBS += $(if $(RAYLIB_LIBS),$(RAYLIB_LIBS),-lraylib) \
                  -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
    else
        LDLIBS += $(if $(RAYLIB_LIBS),$(RAYLIB_LIBS),-lraylib) -lGL -lm -lpthread -ldl -lrt -lX11
    endif
    CXXFLAGS += $(RAYLIB_CFLAGS)
endif

TARGET := main$(EXEEXT)

ifeq ($(BUILD),release)
    CXXFLAGS += -O2 -DNDEBUG
    LDFLAGS  += -s
    ifeq ($(PLATFORM),windows)
        LDFLAGS += -mwindows
    endif
else
    CXXFLAGS += -g -O0
endif

SRCS := $(wildcard *.cpp) $(wildcard src/*.cpp)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $@ $(LDFLAGS) $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
