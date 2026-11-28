CPPOPT=-g -Og -D_DEBUG
# -O2 -Os -Ofast
# -fprofile-generate -fprofile-use

# C++11 (not -ansi = C++98): the public test kit builds its plans with
# brace-initialized key lists such as {0, 1}, which need C++11.
CPPFLAGS=$(CPPOPT) -std=c++11 -Wall -pedantic
# -Wparentheses -Wno-unused-parameter -Wformat-security

# documents and scripts
DOCS=Tasks.txt README.md
SCRS=

# headers and code sources
HDRS=	defs.h Record.h MemHierarchy.h PlanTypes.h \
		Iterator.h Scan.h Filter.h Sort.h InStream.h \
		MergeJoin.h Witness.h Write.h
SRCS=	defs.cpp Assert.cpp Record.cpp Test.cpp \
		Iterator.cpp Scan.cpp Filter.cpp Sort.cpp InStream.cpp \
		MergeJoin.cpp Witness.cpp Write.cpp

# compilation targets: one object file per source file
OBJS=	$(SRCS:.cpp=.o)

# the TA's public test kit (a sibling folder of this one)
KIT=../public_tests_released

# default target
#
Test.exe : Makefile $(OBJS)
	g++ $(CPPFLAGS) -o Test.exe $(OBJS)

# our own test driver (Test.cpp)
test : Test.exe
	./Test.exe

# the TA's 19 public tests, built against the sources in this folder;
# e.g. "make publictest TESTS='t02 t09'" runs only some of them
publictest :
	$(MAKE) -C $(KIT) test ENGINE=$(CURDIR) TESTS="$(TESTS)"

trace : Test.exe Makefile
	@date > trace
	./Test.exe >> trace
	@size -t Test.exe $(OBJS) | sort -r >> trace

# every object depends on every header: the project is small, so a full
# rebuild after a header change is cheap and never leaves stale objects
$(OBJS) : Makefile $(HDRS)

list : Makefile
	echo Makefile $(HDRS) $(SRCS) $(DOCS) $(SCRS) > list
count : list
	@wc `cat list`

clean :
	@rm -f $(OBJS) Test.exe Test.exe.stackdump trace output.txt list
	@$(MAKE) -s -C $(KIT) clean ENGINE=$(CURDIR) > /dev/null 2>&1 || true

.PHONY : test publictest clean
