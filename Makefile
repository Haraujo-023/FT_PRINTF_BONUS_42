NAME =	libftprintf.a
CC =	cc
FLAGS =	-Wall -Wextra -Werror
COMPRESS =	ar rcs
SRCS =	ft_printf.c\
					ft_print_char.c\
					ft_print_digit.c\
					ft_print_ptr.c\
					ft_print_str.c\
					ft_putnbr_base.c
BSRCS = ft_printf_bonus.c\
							ft_printf_flags_bonus.c\
							ft_printf_padding_flags_bonus.c
RM = rm -f
OBJS = $(SRCS:.c=.o)
BOBJS = $(BSRCS:.c=.o)
ALL_OBJS =	$(OBJS)

all:	$(NAME)

bonus:	$(OBJS) $(BOBJS)
						$(COMPRESS) $(NAME) $(OBJS) $(BOBJS)

$(NAME):	$(OBJS)
						$(COMPRESS) $(NAME) $(OBJS)

clean:
		$(RM) $(OBJS) $(BOBJS)

fclean:	clean
		$(RM) $(NAME)

re:	fclean all

.PHONY: all bonus clean fclean re