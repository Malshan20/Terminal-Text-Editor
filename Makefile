CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

zenith: main.cpp Editor.cpp
	$(CXX) $(CXXFLAGS) -o zenith main.cpp Editor.cpp

clean:
	rm -f zenith