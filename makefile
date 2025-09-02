# Makefile para proyecto TP-LISTINGS
# Estructura: src/Capitulo X/X.Y.c -> bin/Capitulo X/X.Y

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
SRCDIR = src
BINDIR = bin

.PHONY: all clean

all:
	@echo "Compilando todos los programas..."
	@for chapter_dir in $(SRCDIR)/Capitulo*; do \
		if [ -d "$$chapter_dir" ]; then \
			chapter=$$(basename "$$chapter_dir"); \
			mkdir -p "$(BINDIR)/$$chapter"; \
			for srcfile in "$$chapter_dir"/*.c; do \
				if [ -f "$$srcfile" ]; then \
					filename=$$(basename "$$srcfile" .c); \
					$(CC) $(CFLAGS) "$$srcfile" -o "$(BINDIR)/$$chapter/$$filename"; \
					echo "Compilado: $$srcfile -> $(BINDIR)/$$chapter/$$filename"; \
				fi; \
			done; \
		fi; \
	done

listing-%:
	@echo "Buscando archivo $*.c..."
	@found=false; \
	for chapter_dir in $(SRCDIR)/Capitulo*; do \
		if [ -d "$$chapter_dir" ] && [ -f "$$chapter_dir/$*.c" ]; then \
			chapter=$$(basename "$$chapter_dir"); \
			mkdir -p "$(BINDIR)/$$chapter"; \
			$(CC) $(CFLAGS) "$$chapter_dir/$*.c" -o "$(BINDIR)/$$chapter/$*"; \
			echo "Compilado: $$chapter_dir/$*.c -> $(BINDIR)/$$chapter/$*"; \
			found=true; \
			break; \
		fi; \
	done; \
	if [ "$$found" = "false" ]; then \
		echo "Error: No se encontró $*.c en ningún capítulo"; \
		exit 1; \
	fi

clean:
	rm -rf $(BINDIR)
	@echo "Directorio $(BINDIR) eliminado"