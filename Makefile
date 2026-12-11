# Build with w64devkit's make:  make          (debug)
#                               make BUILD=release
#                               make run / make clean
# Every .cpp file in this folder (and src/, if you add one) is compiled into one program.

TARGET  := main.exe
BUILD   ?= debug

CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -I. -IC:/raylib/w64devkit/include
LDLIBS   := -lraylib -lopengl32 -lgdi32 -lwinmm

ifeq ($(BUILD),release)
    CXXFLAGS += -O2 -DNDEBUG
    LDFLAGS  += -s -mwindows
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
