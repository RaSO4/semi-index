LIBDIR = ~/zstd-dev/lib
CPPFLAGS += -I$(LIBDIR)
LIB = $(LIBDIR)/libzstd.a

cc = g++
EXEC1 = decompress
EXEC2 = compress
EXEC3 = query
EXEC4 = multiquery
EXEC5 = multicompress

SRCS = abstract.cpp dict.cpp index.cpp meta.cpp parser.cpp query.cpp table.cpp template.cpp tPP.cpp unit.cpp utils.cpp 
OBJDIR = O
HS = $(SRCS:%.cpp=%.h) constant.h goodchar.h str.h
OBJS = $(SRCS:%.cpp=$(OBJDIR)/%.o)

all: $(EXEC1) $(EXEC2) $(EXEC3) $(EXEC4) $(EXEC5)

$(EXEC1): $(OBJS) $(OBJDIR)/decompress.o $(HS)
	$(cc) -O2 -o $(EXEC1) $(OBJS) $(OBJDIR)/decompress.o $(LIB) -Wno-unused-result

$(EXEC2): $(OBJS) $(OBJDIR)/main.o $(HS)
	$(cc) -O2 -o $(EXEC2) $(OBJS) $(OBJDIR)/main.o $(LIB) -Wno-unused-result

$(EXEC3): $(OBJS) $(OBJDIR)/main_query.o $(HS)
	$(cc) -O2 -o $(EXEC3) $(OBJS) $(OBJDIR)/main_query.o $(LIB) -Wno-unused-result

$(EXEC4): $(OBJS) $(OBJDIR)/main_multiquery.o $(HS)
	$(cc) -O2 -o $(EXEC4) $(OBJS) $(OBJDIR)/main_multiquery.o $(LIB) -Wno-unused-result

$(EXEC5): $(OBJS) $(OBJDIR)/main_multicprs.o $(HS)
	$(cc) -O2 -o $(EXEC5) $(OBJS) $(OBJDIR)/main_multicprs.o $(LIB) -Wno-unused-result

$(OBJDIR)/%.o: %.cpp | $(OBJDIR)
	$(cc) -std=c++11 -I$(LIBDIR) -g -o $@ -c $^ -O2 -Wno-unused-result


clean:
	rm -rf $(EXEC1) $(EXEC2) $(EXEC3) $(EXEC4) $(EXEC5) $(OBJDIR)/*.o
