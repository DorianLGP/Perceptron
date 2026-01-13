#include <stdlib.h>
#include <string.h>
#include "dataset.h"

Dataset_Split shuffle(int *indices, int n) {
    for(int i = n-1; i > 0; i--) {
        int j = rand() %(i+1);
        int tmp = indices[i];
        
    }
}