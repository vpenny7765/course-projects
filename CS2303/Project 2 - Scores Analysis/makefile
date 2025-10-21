all: runScores

runScores: analyze_scores.o analysis_functions.o
	gcc -g -Wall analyze_scores.o analysis_functions.o -o runScores

analyze_scores.o: analyze_scores.c analysis_functions.h
	gcc -g -Wall -c analyze_scores.c

analysis_functions.o: analysis_functions.c analysis_functions.h
	gcc -g -Wall -c analysis_functions.c

clean:
	rm -f analyze_scores.o analysis_functions.o runScores
