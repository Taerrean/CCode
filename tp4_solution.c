#include <math.h>    
    #include "tp4.h"    
         
    void findClosePair(float p[PMAX][KMAX], int k, float r,    
                       int *pairFound, int *iPair, int *jPair, int *flag)    
    {    
        int i, j;    
        double dx, dy, d;    
         
        *pairFound = 0;    
        *iPair = 0;    
        *jPair = 0;    
         
        for (i = 0; i < k - 1 && *flag && !(*pairFound); i++) {    
            for (j = i + 1; j < k && *flag && !(*pairFound); j++) {    
                dx = (double)p[0][i] - (double)p[0][j];    
                dy = (double)p[1][i] - (double)p[1][j];    
                d = sqrt(dx * dx + dy * dy);    
         
                if (d + (double)eps < (double)r) {    
                    *pairFound = 1;    
                    *iPair = i + 1;    
                    *jPair = j + 1;    
                }    
            }    
        }
        return;    
    }    
         
    void transformPoints(float p[PMAX][KMAX], int k, float r,    
                         int *changed, int *flag)    
    {    
        int i;    
         
        *changed = 0;    
         
        for (i = 0; i < k && *flag; i++) {    
            if (p[0][i] < 0.00f) {    
                p[0][i] = 0.00f;    
                p[1][i] += r;    
                *changed = *changed + 1;    
            }    
        }
        return;    
    }    