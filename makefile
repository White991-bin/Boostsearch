
# PARSER=parser
# DUG=debug

# cc=g++

# .PHONY:all
# all:$(PARSER) $(DUG)

# $(PARSER):parser.cc
# 	$(cc) -o $@ $^ -lboost_system -lboost_filesystem -std=c++11
# $(DUG):debug.cc
# 	$(cc) -o $@ $^ -ljsoncpp -std=c++11
# .PHONY:clean
# 	rm -f $(PARSER) $(DUG)

# CXX = g++
# CXXFLAGS = -std=c++11 -Wall -g -I. -I./limonp/include -I./cppjieba
# LDFLAGS = -ljsoncpp -lpthread

# TARGET = debug
# SRC = debug.cc

# $(TARGET): $(SRC)
# 	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# clean:
# 	rm -f $(TARGET)

# .PHONY: clean

# PARSER=parser
# DUG=debug
# HTTP_SERVER=http_server
# cc=g++

# .PHONY:all
# all:$(PARSER) $(DUG) $(HTTP_SERVER)

# $(PARSER):parser.cc
# 	$(cc) -o $@ $^ -lboost_system -lboost_filesystem -std=c++11
# $(DUG):debug.cc
# 	$(cc) -o $@ $^ -ljsoncpp -std=c++11
# $(HTTP_SERVER):http_server.cc
# 	$(cc) -o $@ $^ -ljsoncpp -lpthread -std=c++11
# .PHONY:clean
# clean:
# 	rm -f $(PARSER) $(DUG) $(HTTP_SERVER)

# CXX = g++
# CXXFLAGS = -std=c++11 -Wall -g -I. -I./cppjieba -I./cppjieba/limonp/include
# LDFLAGS = -ljsoncpp -lpthread -lboost_system -lboost_filesystem

# TARGETS = parser http_server debug

# all: $(TARGETS)

# parser: parser.cc
# 	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# http_server: http_server.cc
# 	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# debug: debug.cc
# 	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# clean:
# 	rm -f $(TARGETS)

# .PHONY: all clean

CXX = g++
#去掉 -g，加 -O2 降低内存占用
CXXFLAGS = -std=c++11 -Wall -O0 -I. -I./cppjieba -I./cppjieba/limonp/include
LDFLAGS = -ljsoncpp -lpthread -lboost_system -lboost_filesystem
      
TARGETS = parser http_server debug

all: $(TARGETS)

parser: parser.cc
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

http_server: http_server.cc
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

debug: debug.cc
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(TARGETS)

.PHONY: all clean