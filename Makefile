CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET   = bank
SRC      = bank.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)
	@echo "Build successful. Run with: ./$(TARGET)"

clean:
	rm -f $(TARGET) bank_data.txt

.PHONY: all clean
