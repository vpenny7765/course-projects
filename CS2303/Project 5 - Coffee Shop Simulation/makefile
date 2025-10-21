CC = g++
CFLAGS = -Wall -std=c++11

TARGET = run_simulation

SOURCES = myShop.cpp Barista.cpp order.cpp shopQueue.cpp
HEADERS = Barista.h order.h shopQueue.h

OBJS = myShop.o Barista.o order.o shopQueue.o

all: $(TARGET)

myShop.o: myShop.cpp $(HEADERS)
	$(CC) $(CFLAGS) -c myShop.cpp -o myShop.o

Barista.o: Barista.cpp Barista.h
	$(CC) $(CFLAGS) -c Barista.cpp -o Barista.o

order.o: order.cpp order.h
	$(CC) $(CFLAGS) -c order.cpp -o order.o

shopQueue.o: shopQueue.cpp shopQueue.h order.h
	$(CC) $(CFLAGS) -c shopQueue.cpp -o shopQueue.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
