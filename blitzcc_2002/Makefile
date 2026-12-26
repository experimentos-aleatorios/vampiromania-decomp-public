CXX      ?= g++
CXXFLAGS ?= -O2
override CXXFLAGS += -fpermissive -Wno-write-strings -Wno-deprecated-declarations -Wno-narrowing -I. -Icompiler

SRCS := \
	blitzcc_main.cpp \
	stdutil/stdutil.cpp \
	compiler/decl.cpp \
	compiler/declnode.cpp \
	compiler/environ.cpp \
	compiler/exprnode.cpp \
	compiler/node.cpp \
	compiler/parser.cpp \
	compiler/prognode.cpp \
	compiler/stmtnode.cpp \
	compiler/toker.cpp \
	compiler/type.cpp \
	compiler/varnode.cpp \
	compiler/codegen_x86/codegen_x86.cpp \
	compiler/codegen_x86/tile.cpp \
	compiler/assem_x86/asm_insts.cpp \
	compiler/assem_x86/assem_x86.cpp \
	compiler/assem_x86/operand.cpp

OBJS := $(SRCS:.cpp=.o)

.PHONY: all clean

all: blitzcc_2002

blitzcc_2002: $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) blitzcc_2002
