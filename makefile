.PHONY: all run clean

DEBUG ?= 0

ifeq ($(DEBUG), 1)
    CXXFLAGS := -g -O0 -DDEBUG
	TARGET := x64/Debug/MadGameTemplate_d3d11.exe
else
    CXXFLAGS := -O2 -DNDEBUG
	TARGET := x64/Release/MadGameTemplate_d3d11.exe
endif

SOURCES := $(wildcard MadGameTemplate_d3d11/src/*.cpp)
INCLUDES := -I MadGameTemplate_d3d11/include/
LIBS := -ld3d11 -ldxgi -ld3dcompiler

all:
	g++ $(CXXFLAGS) $(SOURCES) $(INCLUDES) -o $(TARGET) -mwindows -municode $(LIBS)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)