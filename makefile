# Define the compiler and the flags constants
CXX = g++
CXXFLAGS = -Wall -std=c++11
PORTFLAGS = -pthread -lportaudio -lasound -lm -lpthread
FFTWFLAGS = -lfftw3

# Define the target executable
TARGET = tuner

# Define the object files
OBJ = tuner_lib.o tuner_main.o

# Define test executables
TEST_TARGET = tuner_tests
MEMORY_TARGET = tuner_memory_test

# Build the target
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(TARGET) $(PORTFLAGS) $(FFTWFLAGS)

# Explicit rule to create object files from .cpp files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Creates a cleanup routine to remove object and target files
clean:
	rm -f $(OBJ) $(TARGET) $(TEST_TARGET) $(MEMORY_TARGET)

# Creates a run routine to run your program
run: $(TARGET)
	./$(TARGET)

# Build and run memory test with valgrind
memtest: tuner_memory_test.cpp tuner_lib.cpp tuner_lib.h
	$(CXX) $(CXXFLAGS) -g -O0 tuner_memory_test.cpp tuner_lib.cpp -o $(MEMORY_TARGET)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(MEMORY_TARGET)

# Build and run unit tests (requires GoogleTest)
test: tuner_unit_test.cpp tuner_lib.cpp tuner_lib.h
	$(CXX) -Wall -std=c++14 tuner_unit_test.cpp tuner_lib.cpp -lgtest -lgtest_main -pthread -o $(TEST_TARGET)
	./$(TEST_TARGET)
