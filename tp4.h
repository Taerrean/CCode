#ifndef TP4_H    
    #define TP4_H    
         
    #include <stdio.h>    
         
    #define PMAX 5    
    #define KMAX 20    
    #define RMIN 0.01f    
    #define RMAX 99.00f    
    #define eps 0.0000005f    
    #define VMIN (-99.00f)    
    #define VMAX 99.00f    
         
    #define ERR_NONE 0    
    #define ERR_ARGS 1    
    #define ERR_OPEN_OUT 2    
    #define ERR_OPEN_IN 3    
    #define ERR_READ_K 4    
    #define ERR_K_RANGE 5    
    #define ERR_READ_R 6    
    #define ERR_R_RANGE 7    
    #define ERR_READ_X 8    
    #define ERR_X_RANGE 9    
    #define ERR_READ_Y 10    
    #define ERR_Y_RANGE 11    
    #define ERR_WRITE 12    
         
    void readData(FILE *fin, int *k, float *r, float p[PMAX][KMAX],    
                  int *flag, int *errCode);    
    void writeInput(FILE *fout, int k, float r, float p[PMAX][KMAX],    
                    int *flag, int *errCode);    
    void findClosePair(float p[PMAX][KMAX], int k, float r,    
                       int *pairFound, int *iPair, int *jPair, int *flag);    
    void transformPoints(float p[PMAX][KMAX], int k, float r,    
                         int *changed, int *flag);    
    void writeResult(FILE *fout, int k, float p[PMAX][KMAX],    
                     int pairFound, int iPair, int jPair, int changed,    
                     int *flag, int *errCode);    
    void writeError(FILE *fout, int errCode);    
         
    #endif    