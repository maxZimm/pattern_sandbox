CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -O2
LDFLAGS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# Targets
all: observer_pain observer_clean

observer_pain: observer_pain.c
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

observer_clean: observer_clean.c
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

clean:
	rm -f observer_pain observer_clean

.PHONY: all clean
