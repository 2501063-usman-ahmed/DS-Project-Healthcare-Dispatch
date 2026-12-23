# Build:      make
# Run:        make run      (or ./HealthcareDispatch from this folder)
# Tests:      make test

CXX = g++
CXXFLAGS = -Wall -std=c++17
SFML_LIBS = -lsfml-graphics -lsfml-window -lsfml-system

SOURCES = src/main.cpp src/EmergencySystem.cpp src/DecisionTree.cpp src/PatientAVL.cpp \
          src/PatientHashTable.cpp src/CityGraph.cpp src/CallQueue.cpp src/InputHelper.cpp \
          src/GuiWidgets.cpp

HealthcareDispatch: $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o HealthcareDispatch $(SFML_LIBS)

run: HealthcareDispatch
	./HealthcareDispatch

test:
	$(CXX) $(CXXFLAGS) tests/test_decision_tree.cpp src/DecisionTree.cpp src/InputHelper.cpp -o tests/test_decision_tree
	$(CXX) $(CXXFLAGS) tests/test_avl.cpp src/PatientAVL.cpp -o tests/test_avl
	$(CXX) $(CXXFLAGS) tests/test_hash_table.cpp src/PatientHashTable.cpp -o tests/test_hash_table
	$(CXX) $(CXXFLAGS) tests/test_graph.cpp src/CityGraph.cpp src/InputHelper.cpp -o tests/test_graph
	$(CXX) $(CXXFLAGS) tests/test_queue.cpp src/CallQueue.cpp -o tests/test_queue
	./tests/test_decision_tree
	./tests/test_avl
	./tests/test_hash_table
	./tests/test_graph
	./tests/test_queue

clean:
	rm -f HealthcareDispatch tests/test_decision_tree tests/test_avl tests/test_hash_table tests/test_graph tests/test_queue
