NAME = libftprintf.a
CC = cc
CFLAGS = -Wall -Wextra -Werror

GREEN = \033[1;32m #green color
BLUE = \033[1;34m #blue color
RESET = \033[0m #reset to default color

SRC = ft_printf.c ft_put_utils.c ft_put_utils2.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	@echo "$(BLUE)-Creating $(NAME)...$(RESET)"
	@ar rcs $(NAME) $(OBJ)
	@echo "$(GREEN)-$(NAME) created successfully!$(RESET)"

%.o: %.c ft_printf.h
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "Removing object files..."
	@rm -f $(OBJ)
	@echo "$(GREEN)-object files removed successfully!$(RESET)"

fclean: clean
	@echo "Removing $(NAME)..."
	@rm -f $(NAME)
	@echo "$(GREEN)-$(NAME) removed successfully!$(RESET)"


re: fclean all

.PHONY: all clean fclean re