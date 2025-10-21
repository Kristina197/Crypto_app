CXX = g++
CXXFLAGS = -Wall -std=c++17 -Iinclude
SHARED_FLAGS = -fPIC -shared
LDFLAGS = -L. -Wl,-rpath,.

all: libvigenere.so libbacon.so libpermutation.so main

libvigenere.so: lib/vigenere.cpp lib/open_files.cpp
	$(CXX) $(CXXFLAGS) $(SHARED_FLAGS) -o libvigenere.so lib/vigenere.cpp lib/open_files.cpp

libbacon.so: lib/bacon.cpp lib/open_files.cpp
	$(CXX) $(CXXFLAGS) $(SHARED_FLAGS) -o libbacon.so lib/bacon.cpp lib/open_files.cpp

libpermutation.so: lib/permutation.cpp lib/open_files.cpp
	$(CXX) $(CXXFLAGS) $(SHARED_FLAGS) -o libpermutation.so lib/permutation.cpp lib/open_files.cpp

main: src/main.cpp src/vigenere_menu.cpp src/bacon_menu.cpp src/permutation_menu.cpp
	$(CXX) $(CXXFLAGS) -o main src/main.cpp src/vigenere_menu.cpp src/bacon_menu.cpp src/permutation_menu.cpp $(LDFLAGS) -lvigenere -lbacon -lpermutation

clean:
	rm -f *.so main

run: main
	./main

.PHONY: all clean run
