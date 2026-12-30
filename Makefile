CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -MMD -MP
CPPFLAGS = -I database -I utils -I storage -I serialization
OBJECTS = main.o database/database.o utils/utils.o storage/storage.o serialization/serialization.o
DEPS = $(OBJECTS:.o=.d)

database.exe: $(OBJECTS)
	$(CC) $^ -o $@

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

.PHONY: run clean

run: database.exe
	./database.exe

clean:
	del /Q build\*.o build\*.d build\*.exe

-include $(DEPS)