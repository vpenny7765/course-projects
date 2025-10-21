CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11

all: teamData

teamData: analyze_team.o team_member.o
	$(CC) $(CFLAGS) -o teamData analyze_team.o team_member.o

analyze_team.o: analyze_team.c team_member.h
	$(CC) $(CFLAGS) -c analyze_team.c -o analyze_team.o

team_member.o: team_member.c team_member.h
	$(CC) $(CFLAGS) -c team_member.c -o team_member.o

clean:
	rm -f *.o teamData
