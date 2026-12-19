CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGETS  = echo_client 

all: $(TARGETS)

echo_client: echo_client.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f $(TARGETS) *.o

.PHONY: all clean
