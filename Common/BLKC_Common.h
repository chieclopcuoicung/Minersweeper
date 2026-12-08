#ifndef BLKC_COMMON_H
#define BLKC_COMMON_H

#include <vector>
#include <stdint.h>
#include <sys/types.h>
#include <string>
#include <inttypes.h>

#include "BLKC_Log.h"
#include "BLK_DefineCommon.h"

typedef struct 
{
    int x;
    int y;
	int adjacentValue;
}PointCellOpened;

#endif // BLKC_COMMON_H