CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g
LDFLAGS = -lcheck -pthread -lsubunit -lm
GCOV_FLAGS = -fprofile-arcs -ftest-coverage # то же самое одним флагом --coverage 

SRCS := $(shell find . -type f -name '*.c')
HDRS := $(shell find . -type f -name '*.h')

BUILD_DIR = build
BACK_DIR = brick_game/tetris
GUI_DIR = gui/cli
TEST_DIR = test
COVERAGE_DIR = coverage
COVERAGE_INFO = $(COVERAGE_DIR)/coverage.info
COVERAGE_HTML = $(COVERAGE_DIR)/html
DOC_DIR = docs
DOC_HTML = $(DOC_DIR)/html

BACKEND_FILE = $(wildcard $(BACK_DIR)/*.c)
FRONTEND_FILE = $(GUI_DIR)/frontend.c
MAIN_FILE = $(BACK_DIR)/tetris.c
TEST_FILE = $(TEST_DIR)/test.c

BACKEND_OBJ = $(patsubst $(BACK_DIR)/%.c,$(BUILD_DIR)/%.o,$(BACKEND_FILE))
FRONTEND_OBJ = $(BUILD_DIR)/frontend.o
MAIN_OBJ = $(BUILD_DIR)/tetris.o
TEST_OBJ = $(BUILD_DIR)/test.o

LIBRARY = $(BUILD_DIR)/libtetris.a
EXECUTABLE = $(BUILD_DIR)/tetris
TEST = $(BUILD_DIR)/test

OS_NAME = $(shell uname)

$(BUILD_DIR):
	mkdir $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(BACK_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $< -o $@

$(FRONTEND_OBJ): $(FRONTEND_FILE) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBRARY): $(BACKEND_OBJ) 
	ar rcs $@ $^

$(TEST_OBJ): $(TEST_FILE) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(MAIN_OBJ): $(MAIN_FILE) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(EXECUTABLE): $(MAIN_OBJ) $(LIBRARY) $(FRONTEND_OBJ)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $^ -L$(BUILD_DIR) -lncurses $(LDFLAGS) -o $@
	echo 0 > ../max_score.txt

$(TEST): CFLAGS+=-DTEST_FLAG
$(TEST): $(TEST_OBJ) $(LIBRARY)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $^ -L$(BUILD_DIR) -lncurses $(LDFLAGS) -o $@	
	echo 0 > max_score.txt 

.PHONY: all \
		install \        	
		test \
		gcov_report \
		dvi \
		dist \		
		clang_format \
		valgrind \
		clean \	
		uninstall

all: install

install: clean $(EXECUTABLE)

test: $(TEST)
	cd $(BUILD_DIR)

gcov_report: CFLAGS += -fprofile-arcs -ftest-coverage
gcov_report: LDFLAGS += -lgcov
gcov_report: test
	mkdir -p $(COVERAGE_DIR)
	lcov --capture --directory . --output-file $(COVERAGE_INFO)
	genhtml $(COVERAGE_INFO) -o $(COVERAGE_HTML)
	@{ \
                if command -v xdg-open > /dev/null; then \
                        xdg-open $(COVERAGE_HTML)/index.html; \
                elif command -v open > /dev/null; then \
                        open $(COVERAGE_HTML)/index.html; \
                elif command -v start > /dev/null; then \
                        start $(COVERAGE_HTML)/index.html; \
                else \
                        echo "Report generated at $(COVERAGE_HTML)/index.html"; \
                fi \
        }
	
dvi: 
	doxygen Doxyfile
	@{ \
            if command -v xdg-open > /dev/null; then \
                    xdg-open $(DOC_HTML)/files.html; \
            elif command -v open > /dev/null; then \
                    open $(DOC_HTML)/files.html; \
            elif command -v start > /dev/null; then \
                    start $(DOC_HTML)/files.html; \
            else \
                    echo "Report generated at $(DOC_HTML)/files.html"; \
            fi \
    }

dist: 
	tar -czvf tetris.tar.gz \
	Makefile \
	brick_game \
	gui \
	test \
	FSM.png

clang_format:
	cp ../materials/linters/.clang-format .clang-format
	clang-format -n $(SRCS) $(HDRS)
	clang-format -i $(SRCS) $(HDRS)
	rm -f .clang-format

valgrind: test
	valgrind --leak-check=full --show-leak-kinds=all  --track-origins=yes --tool=memcheck --log-file=$(TEST_DIR)/valgrind_test.txt $(TEST)

clean:
	rm -rf $(BUILD_DIR) $(COVERAGE_DIR) $(DOC_DIR)
	rm -f $(TEST_DIR)/*.txt
	rm -f high_score.txt
	rm -f tetris.tar.gz

uninstall: clean