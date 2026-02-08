//
// Created by EmTVt on 2026/2/7.
//

#include "errorCache.h"
#include <cstdio>
#include <cstdlib>

void errif(bool condition, const char *errMes) {
    if (condition) {
        perror(errMes);
        exit(EXIT_FAILURE);
    }
}
