CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET   = daytime
SRC      = daytime.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean
