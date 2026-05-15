CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

TARGET = log_analyzer
SRCS = main.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) *.txt *.csv

run: $(TARGET)
	./$(TARGET) sample_test.log

.PHONY: all clean run
