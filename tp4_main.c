#include <stdio.h>    
#include "tp4.h"    
         
int main(int argc, char *argv[]) {   
    FILE *fin = NULL;    
    FILE *fout = NULL;    
    float p[PMAX][KMAX];    
    float r = 0.0f;    
    int k = 0;    
    int flag = 1;    
    int errCode = ERR_NONE;    
    int pairFound = 0;    
    int iPair = 0;    
    int jPair = 0;    
    int changed = 0;    
         
    if (argc != 3) {    
        flag = 0;    
        errCode = ERR_ARGS;    
    }    
         
    if (flag) {    
        fout = fopen(argv[2], "w");    
        if (fout == NULL) {    
            flag = 0;    
            errCode = ERR_OPEN_OUT;    
        }    
    }    
         
    if (flag) {    
        fin = fopen(argv[1], "r");    
        if (fin == NULL) {    
            flag = 0;    
            errCode = ERR_OPEN_IN;    
        }    
    }    
         
    if (flag) {    
        readData(fin, &k, &r, p, &flag, &errCode);       

        if (flag) {    
        writeInput(fout, k, r, p, &flag, &errCode);     
        findClosePair(p, k, r, &pairFound, &iPair, &jPair, &flag);     
        if (!pairFound) {   
            transformPoints(p, k, r, &changed, &flag);    
        }    
        writeResult(fout, k, p, pairFound, iPair, jPair, changed,    
                    &flag, &errCode);    
        }    
    }    

    if (!flag) {
        if (errCode == ERR_WRITE) {
            writeError(NULL, errCode);
        } else {
            writeError(fout, errCode);
        }
        if (errCode == ERR_ARGS) {
            fprintf(stderr, "Использование: %s <входной_файл> <выходной_файл>\n", argv[0]);
            fprintf(stderr, "Пример: %s tp4dat_01.txt tp4res_01.txt\n", argv[0]);
        }
    }    
         
    if (fin != NULL) {    
        fclose(fin);    
    }    
    if (fout != NULL) {    
        fclose(fout);    
    }    
    return 0;
}