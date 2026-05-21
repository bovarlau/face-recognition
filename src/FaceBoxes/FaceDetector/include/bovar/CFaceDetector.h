#ifndef INC_BOVAR_C_FACEDETECTOR_H
#define INC_BOVAR_C_FACEDETECTOR_H

#include "Common/CStruct.h"
#include "CFaceInfo.h"

struct BovarFaceDetector;

enum bovar_v6_FaceDetector_Property {
    BOVAR_PROPERTY_MIN_FACE_SIZE = 0,
    BOVAR_PROPERTY_THRESHOLD = 1,
    BOVAR_PROPERTY_MAX_IMAGE_WIDTH = 2,
    BOVAR_PROPERTY_MAX_IMAGE_HEIGHT = 3,
    BOVAR_PROPERTY_NUMBER_THREADS = 4,

    /*
     * -1 for default, 0 for big core, 1 for little core, 2 for all cores
     * @note **ONLY** work in ARM arch.
     */
    BOVAR_PROPERTY_ARM_CPU_MODE = 0x101,
};

BOVAR_C_API const char *bovar_v6_FaceDetector_error();

BOVAR_C_API BovarFaceDetector *bovar_v6_FaceDetector_new(const BovarModelSetting *setting);

BOVAR_C_API void bovar_v6_FaceDetector_delete(const BovarFaceDetector *object);

BOVAR_C_API BovarFaceDetector *bovar_v6_FaceDetector_clone(const BovarFaceDetector *object);

BOVAR_C_API BovarFaceInfoArray bovar_v6_FaceDetector_detect(const BovarFaceDetector *object,
                                                const BovarImageData *image);

BOVAR_C_API void bovar_v6_FaceDetector_set(BovarFaceDetector *object,
                               bovar_v6_FaceDetector_Property property,
                               double value);

BOVAR_C_API double bovar_v6_FaceDetector_get(const BovarFaceDetector *object,
                                 bovar_v6_FaceDetector_Property property);

#endif //INC_BOVAR_C_FACEDETECTOR_H
