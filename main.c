#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/param.h>
#include <string.h>

#include "io.h"
#include "struct.h"
#include "life.h"

#define true 1
#define CPYFACTOR 0.3
#define MUTATEFACTOR 0.001
#define ALIVEFACTOR 0.5
#define MUTATEPROB 0.25
#define ELITISM 1

int cmpResults(const void *a, const void *b) {
  results_t *ra = (results_t *) a ;
  results_t *rb = (results_t *) b ;

  return ra->alive < rb->alive ;
}

// exemplo de nome de arquivo
// - base_01, base_02, ...
// - mutacao50_01, mutacao50_02, ...
// - semelitismo_01, semelitismo_02, ...
// - vivas10_01, vivas10_02, ...
int main() {
  srand(time(NULL)) ;

  short ROWS, COLUMNS;
  int indNum, genNum, rounds;
  char filename[100];
  
  scanf("%hd %hd %d %d %d",
    &ROWS,
    &COLUMNS,
    &indNum,
    &genNum,
    &rounds) ;

  getchar();

  fgets(filename, sizeof(filename), stdin);
  filename[strcspn(filename, "\n")] = '\0';

  writeLogHeader(filename, ROWS, COLUMNS, genNum) ;
  writeGenDataLogHeader(filename, rounds) ;
  // Allocates the structures
  short ***indStart = (short ***) malloc(indNum * sizeof(short **)) ;
  short ***indExec = (short ***) malloc(indNum * sizeof(short **)) ;
  short ***indSwap = (short ***) malloc(indNum * sizeof(short **)) ;
  for(int i = 0; i<indNum; i++){
    indStart[i] = mallocGrid(ROWS, COLUMNS) ;
    indExec[i] = mallocGrid(ROWS, COLUMNS) ;
    indSwap[i] = mallocGrid(ROWS, COLUMNS) ;
  }
  results_t *finalAlives = (results_t *) calloc(indNum, sizeof(results_t)) ;
  
  int mostAlive = 0 ;
  // Main training loop
  for(int r = 0; r<rounds; r++) {
    //If first generation, randomize individuals
    if(r==0){
      for(int i = 0; i<indNum; i++) {
        randGen(ROWS, COLUMNS, indStart[i], ALIVEFACTOR) ;
        copyGrid(ROWS, COLUMNS, indExec[i], indStart[i]) ;
        copyGrid(ROWS, COLUMNS, indSwap[i], indStart[i]) ;
      }
    } //Else, keeps best individuals and reproduce them 
    else {
      int bestIdx = 0 ;
      if (ELITISM){
        bestIdx = MAX(CPYFACTOR * indNum, 2) ;
        for(int bi = 0; bi<bestIdx; bi++) // copy best individuals
          copyGrid(ROWS, COLUMNS, indSwap[bi], indStart[finalAlives[bi].idx]) ;
      }
      while(true) {
        if(bestIdx == indNum) break ;
        for(int i1 = 0; i1 < indNum; i1++){ // reproduce first individual with next individuals
          for(int i2 = i1+1; i2<indNum; i2++){
            reproduceGrids(ROWS, COLUMNS, 
              indStart[finalAlives[i1].idx],
              indStart[finalAlives[i2].idx],
              indSwap[bestIdx++]
            ) ;
            double randFloat = (double)rand() / (double)RAND_MAX;
            if (randFloat < MUTATEPROB) {
              mutateGrid(ROWS, COLUMNS, MUTATEFACTOR, indSwap[bestIdx-1]) ;
            }
            if (bestIdx == indNum) i1 = i2 = indNum ;
          }
        }
      }
      // set next generation grids on indStart and indExec
      short ***aux = indStart ;
      indStart = indSwap ;
      indSwap = aux ;
      for(int iaux = 0; iaux<indNum; iaux++)
        copyGrid(ROWS, COLUMNS, indExec[iaux], indStart[iaux]) ;
    }

    // simulate indNum individuals
    for(int i = 0; i<indNum; i++){
      finalAlives[i].idx = i ;
      for (int g = 0; g<genNum; g++){
        finalAlives[i].alive = newGen(ROWS, COLUMNS, indExec[i]) ;
      }
    }
    // get individual with most cells alive
    qsort(finalAlives, indNum, sizeof(results_t), cmpResults) ;
    if(finalAlives[0].alive > mostAlive)
      mostAlive = finalAlives[0].alive ;

    #ifdef VERBOSE
    printf("Generation %d results:\n", r) ; 
    #endif

    int summAlv = 0 ;
    for(int i = 0; i<indNum; i++){
      #ifdef VERBOSE
      printf("Individual %d has %d alive cells\n", 
        finalAlives[i].idx,
        finalAlives[i].alive
      ) ;
      #endif
      summAlv += finalAlives[i].alive ;
    }

    logBest(filename, ROWS, COLUMNS, indStart[finalAlives[0].idx]) ;
    logGenData(filename, finalAlives[0].alive, finalAlives[indNum-1].alive, (int) summAlv/indNum);
    
    #ifdef VERBOSE
    printf("Mean of total alives: %d\n", (int) summAlv/indNum) ;
    printf("##########################################\n\n") ;
    #else
    printf("\rProgress: %d/%d generations", r+1, rounds);
    fflush(stdout);
    #endif
  }
  printf("\nMost cells alive was %d\n", mostAlive) ;

  for(int i = 0; i<indNum; i++) {
    freeGrid(ROWS, indStart[i]) ;
    freeGrid(ROWS, indExec[i]) ;
    freeGrid(ROWS, indSwap[i]) ;
  }
  free(indSwap) ;
  free(indStart) ;
  free(indExec) ;
  free(finalAlives) ;
  return 0 ;
}
