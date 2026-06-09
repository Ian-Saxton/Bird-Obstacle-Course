CXX = g++
CXXFLAGS = -g -Wall -std=c++17

#target executable
TARGET = birdTest

#cource and object files
SRCS = main.cpp flightlessBird.cpp ostrich.cpp penguin.cpp peacock.cpp ostrichNode.cpp ostrichLLL.cpp obstacleCourseCLL.cpp penguinVector.cpp
OBJS = $(SRCS:.cpp=.o)

#builds executables
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)


#compiles source files into on object file
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

#cleans up files
clean:
	rm -f $(TARGET) $(OBJS) *.zip

zip:
	zip -r Saxton-I-program1.zip $(SRCS) $(TARGET) Makefile *.txt *.h  


