PINK = \033[38;2;255;182;193m
LILAC = \033[38;2;200;162;200m
BLUE = \033[38;2;173;216;230m
RESET = \033[0m

CC = cc
CFLAGS = -Wall -Wextra -std=c11
TARGET = huehaven
OBJDIR = obj
SRCS = main.c huehaven.c palettes.c config.c favorites.c export.c clipboard.c image.c
HDRS = huehaven.h config.h favorites.h export.h clipboard.h image.h
OBJS = $(SRCS:%.c=$(OBJDIR)/%.o)
FORMAT_FILES = $(SRCS) $(HDRS)

all: $(TARGET)

$(OBJDIR):
	@mkdir -p $(OBJDIR)

$(TARGET): $(OBJS)
	@printf "$(PINK)✧･ﾟ: *✧･ﾟ:* Making $(TARGET)... *:･ﾟ✧*:･ﾟ✧$(RESET)\n"
	@$(CC) $(CFLAGS) -o $@ $^ -lm
	@printf "$(LILAC)\033[3mSprinkling some magic dust...\033[0m $(RESET)\n"
	@printf "$(BLUE)["
	@for i in 1 2 3 4 5 6 7 8 9 10; do \
		printf " * ✧ ･ﾟ "; \
		sleep 0.08; \
	done
	@printf "] 100%%$(RESET)\n"
	@printf "$(PINK)Build Complete! You can now run ./$(TARGET)$(RESET)\n"

$(OBJDIR)/%.o: %.c $(HDRS) | $(OBJDIR)
	@printf "$(BLUE)Compiling $<...$(RESET)\n"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@printf "$(PINK)Sweeping away the old files...$(RESET)\n"
	@rm -rf $(OBJDIR) $(TARGET)
	@rm -f $(SRCS:.c=.o)
	@printf "$(LILAC)✨ All clean! ✨$(RESET)\n"

format:
	@command -v clang-format >/dev/null 2>&1 || { printf "clang-format not found; install it (e.g. pacman -S clang) and retry.\n" >&2; exit 1; }
	clang-format -i $(FORMAT_FILES)

.PHONY: all clean format
