int randGen(short ROWS, short COLUMNS, short **grid, double ALIVEFACTOR) ;
int newGen(short ROWS, short COLUMNS, short **grid) ;
int reproduceGrids(short ROWS, short COLUMNS, short **g1, short **g2, short **gr) ;
int mutateGrid(short ROWS, short COLUMNS, double REPFACTOR,  short **grid) ;
