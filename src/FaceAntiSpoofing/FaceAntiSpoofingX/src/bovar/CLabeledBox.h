#pragma once

#include "bovar/Common/CStruct.h"

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

struct BovarLabeledBox
{
    BovarRect pos;
    int label;
    float score;
};

struct BovarLabeledBoxArray
{
    struct BovarLabeledBox *data;
    size_t size;
};

#ifdef __cplusplus
}
#endif
