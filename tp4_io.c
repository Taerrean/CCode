#include <stdio.h>    
    #include "tp4.h"    
         
    void readData(FILE *fin, int *k, float *r, float p[PMAX][KMAX],    
                  int *flag, int *errCode)    
    {    
        int i;    
         
        if (*flag) {    
            if (fscanf(fin, "%d", k) != 1) {    
                *flag = 0;    
                *errCode = ERR_READ_K;    
            }    
        }    
         
        if (*flag) {    
            if (*k < 1 || *k > KMAX) {    
                *flag = 0;    
                *errCode = ERR_K_RANGE;    
            }    
        }    
         
        if (*flag) {    
            if (fscanf(fin, "%f", r) != 1) {    
                *flag = 0;    
                *errCode = ERR_READ_R;    
            }    
        }    
         
        if (*flag) {    
            if (!(*r >= RMIN && *r <= RMAX)) {    
                *flag = 0;    
                *errCode = ERR_R_RANGE;    
            }    
        }    
         
        for (i = 0; i < *k && *flag; i++) {    
            if (fscanf(fin, "%f", &p[0][i]) != 1) {    
                *flag = 0;    
                *errCode = ERR_READ_X;    
            }    
            if (*flag && !(p[0][i] >= VMIN && p[0][i] <= VMAX)) {    
                *flag = 0;    
                *errCode = ERR_X_RANGE;    
            }    
        }    
         
        for (i = 0; i < *k && *flag; i++) {    
            if (fscanf(fin, "%f", &p[1][i]) != 1) {    
                *flag = 0;    
                *errCode = ERR_READ_Y;    
            }    
            if (*flag && !(p[1][i] >= VMIN && p[1][i] <= VMAX)) {    
                *flag = 0;    
                *errCode = ERR_Y_RANGE;    
            }    
        }
        return;    
    }    
         
    static void writeMatrix(FILE *fout, int k, float p[PMAX][KMAX],    
                            int isResult, int *flag, int *errCode)    
    {    
        int i;    
         
        if (*flag) {    
            if (isResult) {    
                fprintf(fout, "x': ");    
            } else {    
                fprintf(fout, "x: ");    
            }    
         
            for (i = 0; i < k && *flag; i++) {    
                fprintf(fout, "%9.2f", p[0][i]);    
                if (ferror(fout)) {    
                    *flag = 0;    
                    *errCode = ERR_WRITE;    
                }    
            }    
         
            if (*flag) {    
                if (isResult) {    
                    fprintf(fout, "\ny': ");    
                } else {    
                    fprintf(fout, "\ny: ");    
                }    
         
                for (i = 0; i < k && *flag; i++) {    
                    fprintf(fout, "%9.2f", p[1][i]);    
                    if (ferror(fout)) {    
                        *flag = 0;    
                        *errCode = ERR_WRITE;    
                    }    
                }    
                fprintf(fout, "\n");    
            }    
        }    
         
        if (ferror(fout)) {    
            *flag = 0;    
            *errCode = ERR_WRITE;    
        }
        return;    
    }    
         
    void writeInput(FILE *fout, int k, float r, float p[PMAX][KMAX],    
                    int *flag, int *errCode)    
    {       
        fprintf(fout, "ТР, вариант 4\n");    
        fprintf(fout, "Количество точек K = %d\n", k);    
        fprintf(fout, "Пороговое расстояние R = %.3f\n", r);    
        fprintf(fout, "Исходная матрица P (2 x %d):\n", k);    
        writeMatrix(fout, k, p, 0, flag, errCode);    
        fprintf(fout, "\n");
        return;    
        }      
         
    void writeResult(FILE *fout, int k, float p[PMAX][KMAX],    
                     int pairFound, int iPair, int jPair, int changed,    
                     int *flag, int *errCode)    
    {       
        if (pairFound) {    
            fprintf(fout, "Найдена пара P%d и P%d. Матрица не изменена.\n",    
                    iPair, jPair);    
        } else if (changed > 0) {    
            fprintf(fout, "Близких пар нет. Изменено точек: %d.\n", changed);    
        } else {    
            fprintf(fout, "Близких пар нет. Отрицательных абсцисс нет.\n");    
        }    
         
        fprintf(fout, "\nРезультирующая матрица P' (2 x %d):\n", k);    
        writeMatrix(fout, k, p, 1, flag, errCode);
        return;    
        } 
         
    void writeError(FILE *fout, int errCode)    
    {    
        FILE *out;    
         
        out = fout;    
        if (out == NULL) {    
            out = stderr;    
        }    
         
        fprintf(out, "Ошибка.\nПричина: ");    
         
        if (errCode == ERR_ARGS) {    
            fprintf(out, "неверное количество аргументов; нужны входной и выходной файлы.\n");    
        } else if (errCode == ERR_OPEN_OUT) {    
            fprintf(out, "не удалось открыть выходной файл для записи.\n");    
        } else if (errCode == ERR_OPEN_IN) {    
            fprintf(out, "не удалось открыть входной файл для чтения.\n");    
        } else if (errCode == ERR_READ_K) {    
            fprintf(out, "не удалось прочитать целое число K.\n");    
        } else if (errCode == ERR_K_RANGE) {    
            fprintf(out, "K должно находиться в диапазоне от 1 до 20.\n");    
        } else if (errCode == ERR_READ_R) {    
            fprintf(out, "не удалось прочитать вещественное число R.\n");    
        } else if (errCode == ERR_R_RANGE) {    
            fprintf(out, "R должно находиться в диапазоне от 0.1 до 99.0.\n");    
        } else if (errCode == ERR_READ_X) {    
            fprintf(out, "не удалось прочитать одну из абсцисс x_i.\n");    
        } else if (errCode == ERR_X_RANGE) {    
            fprintf(out, "абсцисса x_i выходит за диапазон от -99.0 до 99.0.\n");    
        } else if (errCode == ERR_READ_Y) {    
            fprintf(out, "не удалось прочитать одну из ординат y_i.\n");    
        } else if (errCode == ERR_Y_RANGE) {    
            fprintf(out, "ордината y_i выходит за диапазон от -99.0 до 99.0.\n");    
        } else if (errCode == ERR_WRITE) {    
            fprintf(out, "ошибка записи в выходной файл.\n");    
        } else {    
            fprintf(out, "причина не определена.\n");    
        }
        exit();    
    }    