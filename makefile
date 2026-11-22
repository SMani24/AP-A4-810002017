CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -O2

sources = src/main.cpp src/Csv.cpp src/UTCab.cpp src/Dispatch.cpp src/CarEvents.cpp \
          src/User.cpp src/Car.cpp src/ChargingStation.cpp src/Point.cpp
headers = src/Csv.h src/UTCab.h src/Constants.h src/User.h src/Car.h \
          src/ChargingStation.h src/Point.h

UTCab: $(sources) $(headers)
	$(CXX) $(CXXFLAGS) $(sources) $(LDFLAGS) -o UTCab

.PHONY: clean
clean:
	rm -f UTCab
