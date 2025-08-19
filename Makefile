CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = tictactoe.exe
SOURCE = tictactoe.c

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

clean:
	del $(TARGET)

run: $(TARGET)
	$(TARGET)