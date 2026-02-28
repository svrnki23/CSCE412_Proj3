CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11

TARGET = loadbalancer
SRCS = main.cpp WebServer.cpp LoadBalancer.cpp Switch.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)