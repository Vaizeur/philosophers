NAME = philo

INCLUDES = ./includes 

MY_SOURCES = $(addprefix src/, \
			ft_init.c \
			ft_parsing.c \
			ft_philo_utils.c \
			ft_philo.c \
			ft_utils.c \
			main.c)

MY_OBJECTS = $(MY_SOURCES:.c=.o)

CFLAGS += -Wall -Wextra -Werror -g3 $(addprefix -I, $(INCLUDES))

all: $(NAME)

$(NAME): $(MY_OBJECTS)
	cc $(CFLAGS) $(MY_SOURCES) $(LIBS) -o $(NAME)
	
clean:
	rm -f $(MY_OBJECTS)

fclean: clean
	rm -f $(NAME)

re: fclean all
