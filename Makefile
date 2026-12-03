CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic

.PHONY: all clean
all: bin/testTableEntry bin/testHashTable bin/testBSTree bin/testBSTreeDict

bin:
	mkdir -p bin

bin/testTableEntry: testTableEntry.cpp TableEntry.h | bin
	$(CXX) $(CXXFLAGS) -o $@ testTableEntry.cpp

bin/testHashTable: testHashTable.cpp Dict.h HashTable.h TableEntry.h | bin
	$(CXX) $(CXXFLAGS) -o $@ testHashTable.cpp

bin/testBSTree: testBSTree.cpp BSTree.h BSNode.h | bin
	$(CXX) $(CXXFLAGS) -o $@ testBSTree.cpp

bin/testBSTreeDict: testBSTreeDict.cpp Dict.h BSTreeDict.h BSTree.h BSNode.h TableEntry.h | bin
	$(CXX) $(CXXFLAGS) -o $@ testBSTreeDict.cpp

clean:
	rm -rf *.o *.gch *.pch bin
