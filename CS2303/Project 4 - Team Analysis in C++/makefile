CC = g++
CFLAGS = -Wall -std=c++11
all: teamData

analyze_teams.o: analyze_team.cpp Player.h
	$(CC) $(CFLAGS) -c analyze_team.cpp -o analyze_team.o

Player.o: Player.cpp Player.h
	$(CC) $(CFLAGS) -c Player.cpp -o Player.o

teamData: analyze_teams.o Player.o Player.h
	$(CC) $(CFLAGS) analyze_team.o Player.o -o teamData

clean:
	rm -f analyze_team.o Player.o teamData
