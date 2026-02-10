NAME_ASM = asm

NAME_COREWAR = corewar

SRC_ASM_PATH = ./srcs_asm/

SRC_COREWAR_PATH = ./srcs_corewar/

SRC_INSTRUCTION_PATH = $(SRC_COREWAR_PATH)instructions/

SRC_DISPLAY_PATH = $(SRC_COREWAR_PATH)display/

SRC_COMMON_PATH = ./srcs_common/

INCLUDE_PATH = ./includes/

OBJ_ASM_PATH = ./objs_asm/

OBJ_COREWAR_PATH = ./objs_corewar/

OBJ_COMMON_PATH = ./objs_common/

SRC_ASM_NAME = main.c ft_tokenize.c ft_extract_comment.c ft_only_valid_chars.c ft_contain_label.c ft_extract_label.c ft_handle_instr.c ft_add_instr.c ft_handle_args.c ft_add_arg.c ft_handle_label_args.c ft_add_label_args.c ft_is_register.c ft_is_direct.c ft_is_indirect.c ft_perror_join.c ft_print_error_join.c ft_is_number.c ft_strsplit_count.c ft_get_name_n_comment.c ft_add_to_tab.c ft_write_binary.c ft_replace_s_to_cor.c ft_free_struct.c ft_update_arg_code.c ft_strchar_count.c

SRC_COREWAR_NAME = main.c \
			init.c \
			check_arg.c \
			del_err.c \
			read_champ.c \
			arena.c

SRC_INSTRUCTION_NAME = exec_process.c \
			tools.c \
			tools_bis.c \
			live_ld_st_add.c \
			sub_and_or_xor.c \
			zjmp_ldi_sti_fork.c \
			lld_lldi_lfork_aff.c

SRC_DISPLAY_NAME = display.c \
			init_display.c \
			display_info.c \
			display_process_winner.c \
			pthread.c \
			pthread_bis.c

SRC_COMMON_NAME = op.c

INCLUDE_ASM_NAME = asm.h

INCLUDE_COREWAR_NAME = corewar.h

INCLUDE_INSTRUCTION_NAME = instructions.h

INCLUDE_DISPLAY_NAME = display.h

INCLUDE_OP_NAME = op.h

OBJ_ASM_NAME = $(SRC_ASM_NAME:.c=.o)

OBJ_COREWAR_NAME = $(SRC_COREWAR_NAME:.c=.o)

OBJ_INSTRUCTION_NAME = $(SRC_INSTRUCTION_NAME:.c=.o)

OBJ_DISPLAY_NAME = $(SRC_DISPLAY_NAME:.c=.o)

OBJ_COMMON_NAME = $(SRC_COMMON_NAME:.c=.o)

SRC_ASM = $(addprefix $(SRC_ASM_PATH), $(SRC_ASM_NAME))

SRC_COREWAR = $(addprefix $(SRC_COREWAR_PATH), $(SRC_COREWAR_NAME))

SRC_INSTRUCTION = $(addprefix $(SRC_INSTRUCTION_PATH), $(SRC_INSTRUCTION_NAME))

SRC_DISPLAY = $(addprefix $(SRC_DISPLAY_PATH), $(SRC_DISPLAY_NAME))

SRC_COMMON = $(addprefix $(SRC_COMMON_PATH), $(SRC_COMMON_NAME))

OBJ_ASM = $(addprefix $(OBJ_ASM_PATH), $(OBJ_ASM_NAME))

OBJ_COREWAR = $(addprefix $(OBJ_COREWAR_PATH), $(OBJ_COREWAR_NAME))

OBJ_INSTRUCTION = $(addprefix $(OBJ_COREWAR_PATH), $(OBJ_INSTRUCTION_NAME))

OBJ_DISPLAY = $(addprefix $(OBJ_COREWAR_PATH), $(OBJ_DISPLAY_NAME))

OBJ_COMMON = $(addprefix $(OBJ_COMMON_PATH), $(OBJ_COMMON_NAME))

HEADER_ASM = $(addprefix $(INCLUDE_PATH), $(INCLUDE_ASM_NAME) $(INCLUDE_OP_NAME))

HEADER_COREWAR = $(addprefix $(INCLUDE_PATH), $(INCLUDE_COREWAR_NAME) $(INCLUDE_OP_NAME))

HEADER_INSTRUCTION = $(addprefix $(INCLUDE_PATH), $(INCLUDE_COREWAR_NAME) $(INCLUDE_INSTRUCTION_NAME) $(INCLUDE_OP_NAME))

HEADER_DISPLAY = $(addprefix $(INCLUDE_PATH), $(INCLUDE_COREWAR_NAME) $(INCLUDE_DISPLAY_NAME) $(INCLUDE_OP_NAME))

HEADER_OP = $(addprefix $(INCLUDE_PATH), $(INCLUDE_OP_NAME))

PATHFT = ./libft/

INCLUDEFT = -I./libft/includes/

FLAGS = -Wall -Werror -Wextra

INCLUDE = -I$(INCLUDE_PATH)

LIBFT = -L$(PATHFT) -lft

NCURSES = -lncurses

PTHREAD = -lpthread -D_REENTRANT

LIBFT_FILE = $(PATHFT)libft.a

.PHONY: all clean fclean re libft norminette

all: libft $(NAME_ASM) $(NAME_COREWAR)

libft:
	@make -C $(PATHFT)

$(NAME_ASM): $(LIBFT_FILE) $(OBJ_ASM) $(OBJ_COMMON)
	gcc $(FLAGS) $(INCLUDE) $(INCLUDEFT) -o $@ $(filter-out $(word 1, $^), $^) $(LIBFT)

$(NAME_COREWAR): $(LIBFT_FILE) $(OBJ_COREWAR) $(OBJ_INSTRUCTION) $(OBJ_DISPLAY) $(OBJ_COMMON)
	gcc $(FLAGS) $(INCLUDE) $(INCLUDEFT) $(NCURSES) $(PTHREAD) -O -o $@ $(filter-out $(word 1, $^), $^) $(LIBFT)

$(OBJ_ASM_PATH)%.o: $(SRC_ASM_PATH)%.c $(HEADER_ASM)
	@mkdir $(OBJ_ASM_PATH) 2> /dev/null || true
	gcc $(FLAGS) $(INCLUDE) $(INCLUDEFT) -O -o $@ -c $<

$(OBJ_COREWAR_PATH)%.o: $(SRC_COREWAR_PATH)%.c $(HEADER_COREWAR)
	@mkdir $(OBJ_COREWAR_PATH) 2> /dev/null || true
	gcc $(FLAGS) $(INCLUDE) $(INCLUDEFT) -O -o $@ -c $<

$(OBJ_COREWAR_PATH)%.o: $(SRC_INSTRUCTION_PATH)%.c $(HEADER_INSTRUCTION)
	@mkdir $(OBJ_COREWAR_PATH) 2> /dev/null || true
	gcc $(FLAGS) $(INCLUDE) $(INCLUDEFT) -O -o $@ -c $<

$(OBJ_COREWAR_PATH)%.o: $(SRC_DISPLAY_PATH)%.c $(HEADER_DISPLAY)
	@mkdir $(OBJ_COREWAR_PATH) 2> /dev/null || true
	gcc $(FLAGS) $(INCLUDE) $(INCLUDEFT) -O -o $@ -c $<

$(OBJ_COMMON_PATH)%.o: $(SRC_COMMON_PATH)%.c $(HEADER_OP)
	@mkdir $(OBJ_COMMON_PATH) 2> /dev/null || true
	gcc $(FLAGS) $(INCLUDE) -o $@ -c $<

clean:
	@make -C $(PATHFT) clean
	/bin/rm -f $(OBJ_ASM)
	/bin/rm -f $(OBJ_COREWAR)
	/bin/rm -f $(OBJ_INSTRUCTION)
	/bin/rm -f $(OBJ_DISPLAY)
	/bin/rm -f $(OBJ_COMMON)
	@rmdir $(OBJ_ASM_PATH) 2> /dev/null || true
	@rmdir $(OBJ_COREWAR_PATH) 2> /dev/null || true
	@rmdir $(OBJ_COMMON_PATH) 2> /dev/null || true

fclean: clean
	@make -C $(PATHFT) fclean
	/bin/rm -f $(NAME_ASM)
	/bin/rm -f $(NAME_COREWAR)

re: fclean all

norminette:
	make -C $(PATHFT) norminette
	norminette $(INCLUDE_PATH)
	norminette $(SRC_ASM_PATH)
	norminette $(SRC_COREWAR_PATH)
	norminette $(SRC_COMMON_PATH)
