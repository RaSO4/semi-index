CXX      ?= g++
CXXFLAGS  = -std=c++11 -O2 -Wall -Wno-unused-result
CPPFLAGS +=

# ZSTD: prefer pkg-config, then common install paths
PKG_CONFIG ?= pkg-config
ifeq ($(shell $(PKG_CONFIG) --exists libzstd 2>/dev/null && echo yes),yes)
  ZSTD_CFLAGS := $(shell $(PKG_CONFIG) --cflags libzstd)
  ZSTD_LIBS   := $(shell $(PKG_CONFIG) --libs libzstd)
else ifneq ($(wildcard /opt/homebrew/opt/zstd/include/zstd.h),)
  ZSTD_CFLAGS := -I/opt/homebrew/opt/zstd/include
  ZSTD_LIBS   := -L/opt/homebrew/opt/zstd/lib -lzstd
else ifneq ($(wildcard /usr/local/include/zstd.h),)
  ZSTD_CFLAGS := -I/usr/local/include
  ZSTD_LIBS   := -L/usr/local/lib -lzstd
else
  ZSTD_CFLAGS :=
  ZSTD_LIBS   := -lzstd
endif

CPPFLAGS += $(ZSTD_CFLAGS)
LDFLAGS  += $(ZSTD_LIBS)

EXEC1 = decompress
EXEC2 = compress
EXEC3 = query
EXEC4 = multiquery
EXEC5 = multicompress

SRCS = abstract.cpp dict.cpp index.cpp meta.cpp parser.cpp query.cpp table.cpp template.cpp tPP.cpp unit.cpp utils.cpp
OBJDIR = O
HS = $(SRCS:%.cpp=%.h) constant.h goodchar.h str.h IO.h
OBJS = $(SRCS:%.cpp=$(OBJDIR)/%.o)

.PHONY: all clean

all: $(EXEC1) $(EXEC2) $(EXEC3) $(EXEC4) $(EXEC5)

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(EXEC1): $(OBJS) $(OBJDIR)/decompress.o | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(OBJDIR)/decompress.o $(LDFLAGS)

$(EXEC2): $(OBJS) $(OBJDIR)/main.o | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(OBJDIR)/main.o $(LDFLAGS)

$(EXEC3): $(OBJS) $(OBJDIR)/main_query.o | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(OBJDIR)/main_query.o $(LDFLAGS)

$(EXEC4): $(OBJS) $(OBJDIR)/main_multiquery.o | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(OBJDIR)/main_multiquery.o $(LDFLAGS)

$(EXEC5): $(OBJS) $(OBJDIR)/main_multicprs.o | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(OBJDIR)/main_multicprs.o $(LDFLAGS)

$(OBJDIR)/%.o: %.cpp $(HS) | $(OBJDIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -g -c $< -o $@

clean:
	rm -rf $(EXEC1) $(EXEC2) $(EXEC3) $(EXEC4) $(EXEC5) $(OBJDIR)
