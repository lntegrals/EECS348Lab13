CC := g++
CFLAGS := -Wall -Wextra -std=c++17
TARGET := lab13
SOURCES := lab13.cpp

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

.PHONY: clean
clean:
	rm -f $(TARGET)