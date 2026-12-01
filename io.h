#define LOGBESTPREF "experiments/logbests/bests_"
#define GRAPHLOGPREF "experiments/graphlog/graphlog_"
#define LOGEXT ".txt"

void printGrid(short ROWS, short COLUMNS, short **grid) ;
void printNumbGrid(short ROWS, short COLUMNS, short **grid) ;
void writeLogHeader(char filename[100], short ROWS, short COLUMNS, short goliter) ;
void writeGenDataLogHeader(char filename[100], int rounds) ;
void logBest(char filename[100], short ROWS, short COLUMNS, short **grid)  ;
void logGenData(char filename[100], int best, int worst, int mean) ;
