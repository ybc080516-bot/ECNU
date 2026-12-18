CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -g

MOD_SRCS = place_hash.c graph.c activity_queue.c history_stack.c favorites_list.c
MOD_HDRS = place_hash.h graph.h activity_queue.h history_stack.h favorites_list.h

.PHONY: all test clean run

all: campus_nav test_campus_nav

campus_nav: campus_nav.c $(MOD_SRCS) $(MOD_HDRS)
	$(CC) $(CFLAGS) -o $@ campus_nav.c $(MOD_SRCS)

test_campus_nav: test_campus_nav.c $(MOD_SRCS) $(MOD_HDRS)
	$(CC) $(CFLAGS) -o $@ test_campus_nav.c $(MOD_SRCS)

test: test_campus_nav
	./test_campus_nav

run: campus_nav
	./campus_nav

clean:
	rm -f campus_nav test_campus_nav
