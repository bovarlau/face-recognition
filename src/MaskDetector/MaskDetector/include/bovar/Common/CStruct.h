#ifndef INC_BOVAR_C_STRUCT_H
#define INC_BOVAR_C_STRUCT_H

#ifdef _MSC_VER
#ifdef BOVAR_EXPORTS
#define BOVAR_API __declspec(dllexport)
#else
#define BOVAR_API __declspec(dllimport)
#endif
#else
#define BOVAR_API __attribute__ ((visibility("default")))
#endif

#define BOVAR_C_API extern "C" BOVAR_API

#define INCLUDED_BOVAR_CSTRUCT

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

struct BovarImageData
{
    int width;
    int height;
    int channels;
    unsigned char *data;
};

struct BovarPoint
{
    int x;
    int y;
};

struct BovarPointF
{
    double x;
    double y;
};

struct BovarSize
{
    int width;
    int height;
};

struct BovarRect
{
    int x;
    int y;
    int width;
    int height;
};

struct BovarRegion
{
    int top;
    int bottom;
    int left;
    int right;
};

enum BovarDevice
{
    BOVAR_DEVICE_AUTO = 0,
    BOVAR_DEVICE_CPU  = 1,
    BOVAR_DEVICE_GPU  = 2,
};

struct BovarModelSetting
{
    enum BovarDevice device;
    int id;	// when device is GPU, id means GPU id
    const char **model;	// model string terminate with nullptr
};

struct BovarBuffer
{
    void *buffer;
    int64_t size;
};

struct BovarModelBuffer
{
    enum BovarDevice device;
    int id; // when device is GPU, id means GPU id
    const BovarBuffer *buffer; // input buffers, terminate with empty buffer(buffer=nullptr, size=0)
};

#ifdef __cplusplus
}
#endif

#endif // INC_BOVAR_C_STRUCT_H
