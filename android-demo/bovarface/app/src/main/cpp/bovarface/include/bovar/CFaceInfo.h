#pragma once

#include "Common/CStruct.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BovarFaceInfo
{
    BovarRect pos;
    float score;
};

struct BovarFaceInfoArray
{
    struct BovarFaceInfo *data;
    int size;
};

#ifdef __cplusplus
}
#endif
