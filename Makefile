LIBRARY_PATH="C:\Users\Admin\Documents\Learn C the Hard Way\test_reps\hashmaps\build"
CFLAGS=-g -O2 -Wall -Wextra -Iheader_files -fPIC 
LIBS=-L$(LIBRARY_PATH)
prefix?=/usr/local

SOURCES=$(wildcard src/**/*.c, src/*.c)
OBJECTS=$(patsubst %.c, %.o, $(SOURCES))

TEST_SRC=$(wildcard tests/*_tests.c)
TESTS=$(patsubst %.c,%,$(TEST_SRC))

TEST2_SRC=$(wildcard tests/test2/*_tests.c)
TESTS2=$(patsubst %.c,%,$(TEST2_SRC))

TARGET=build/libhashmap.a
DLL_TARGET=$(patsubst %.a, %.dll, $(TARGET))

all: $(TARGET) $(DLL_TARGET) tests

dev: CFLAGS=-g -O2 -Wall -Wextra -Isrc
dev: all
	
$(TARGET): CFLAGS+=-fPIC $(LIBS)
$(TARGET): build $(OBJECTS)
	ar rcs $@ $(OBJECTS)
	ranlib $@

$(DLL_TARGET): $(TARGET) $(OBJECTS)
	$(CC) -shared $(LIBS) -o $@ $(OBJECTS)

build:
	@mkdir -p build
	@mkdir -p bin

#Unit tests
.PHONY: tests
tests:
	#$(CC)	$(CFLAGS)	$(TEST_SRC)	$(TARGET)	-o	$(TESTS)
	#sh ./tests/runtests.sh
	$(CC)	$(CFLAGS)	$(TEST2_SRC)	$(TARGET)	-o	$(TESTS2)
	sh ./tests/test2/runtests.sh

# The Cleaner
clean:
	rm -rf build $(OBJECTS) $(TESTS)
	rm -f tests/tests.log
	find . -name "*.gc" -exec rm {} \;
	rm -rf 'find . name "*.dSYM" -print'

# The Install
install:	all
	#install	-d	$(DESTDIR)/$(PREFIX)/lib/
	install	-d	$(DESTDIR)/lib/
	#install	$(TARGET)	$(DESTDIR)/$(PREFIX)/lib/
	install	$(TARGET)	$(DESTDIR)/lib/

#The Checker
check:
	@echo	Files	with	potentially	dangerous	functions.
	@egrep '[^_.>a-zA-Z0-9]	(str(n?cpy|n?cat|xfrm|n?dup|str|pbrk|tok|_)|stpn?cpy|a?sn?prinf|byte_)'	$(SOURCES)	||	true
