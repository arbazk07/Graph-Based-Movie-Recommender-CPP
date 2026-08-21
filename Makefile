CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
SANFLAGS ?= -fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: all test sanitize clean

all: movie_recommender

movie_recommender: main.cpp DataStructures.cpp DataStructures.h Movie.h Utils.h
	$(CXX) $(CXXFLAGS) main.cpp DataStructures.cpp -o movie_recommender

test: test_engine
	./test_engine

test_engine: tests/test_engine.cpp DataStructures.cpp DataStructures.h Movie.h Utils.h
	$(CXX) $(CXXFLAGS) tests/test_engine.cpp DataStructures.cpp -o test_engine

sanitize:
	$(CXX) -std=c++17 -Wall -Wextra -Wpedantic -Werror $(SANFLAGS) tests/test_engine.cpp DataStructures.cpp -o test_engine_san
	./test_engine_san
	$(CXX) -std=c++17 -Wall -Wextra -Wpedantic -Werror $(SANFLAGS) main.cpp DataStructures.cpp -o movie_recommender_san

clean:
	rm -f movie_recommender test_engine test_engine_san movie_recommender_san *.exe
