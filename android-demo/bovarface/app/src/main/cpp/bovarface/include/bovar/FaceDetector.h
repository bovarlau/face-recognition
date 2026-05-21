#ifndef INC_BOVAR_FACEDETECTOR_H
#define INC_BOVAR_FACEDETECTOR_H

#include "bovar/Common/Struct.h"
#include "bovar/CFaceInfo.h"
#include "bovar/BovarFaceDetectorConfig.h"

namespace bovar {
    namespace BOVAR_FACE_DETECTOR_NAMESPACE_VERSION {
        class FaceDetector {
        public:
            using self = FaceDetector;

            enum Property {
                PROPERTY_MIN_FACE_SIZE,
                PROPERTY_THRESHOLD,
                PROPERTY_MAX_IMAGE_WIDTH,
                PROPERTY_MAX_IMAGE_HEIGHT,
                PROPERTY_NUMBER_THREADS,

                PROPERTY_ARM_CPU_MODE = 0x101,
            };

            BOVAR_API explicit FaceDetector(const BovarModelSetting &setting);

            BOVAR_API ~FaceDetector();

            BOVAR_API explicit FaceDetector(const self *other);

            BOVAR_API BovarFaceInfoArray detect(const BovarImageData &image) const;
            
            std::vector<BovarFaceInfo> detect_v2(const BovarImageData &image) const {
                auto faces = this->detect(image);
                return std::vector<BovarFaceInfo>(faces.data, faces.data + faces.size);
            }

            BOVAR_API void set(Property property, double value);

            BOVAR_API double get(Property property) const;

        private:
            FaceDetector(const FaceDetector &) = delete;

            const FaceDetector &operator=(const FaceDetector &) = delete;

        private:
            class Implement;

            Implement *m_impl;
        };
    }
    using namespace BOVAR_FACE_DETECTOR_NAMESPACE_VERSION;
}

#endif //INC_BOVAR_FACEDETECTOR_H
