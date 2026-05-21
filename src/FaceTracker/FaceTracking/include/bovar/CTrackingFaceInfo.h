#pragma once

#include "Common/Struct.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BovarTrackingFaceInfo
{
    BovarRect pos;
    float score;

    int frame_no;
    int PID;
    int step;
};

struct BovarTrackingFaceInfoArray
{
    struct BovarTrackingFaceInfo *data;
    int size;
};

#ifdef __cplusplus
}
#endif
