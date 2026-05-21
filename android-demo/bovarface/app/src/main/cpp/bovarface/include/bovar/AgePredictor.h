#ifndef BOVAR_AGE_PREDICTOR_H
#define BOVAR_AGE_PREDICTOR_H

#include "Common/Struct.h"

#define BOVAR_AGE_PREDICTOR_MAJOR_VERSION 1
#define BOVAR_AGE_PREDICTOR_MINOR_VERSION 0
#define BOVAR_AGE_PREDICTOR_SINOR_VERSION 0

namespace bovar {
    namespace v1 {
        class AgePredictor {
        public:

        enum Property {
                 PROPERTY_NUMBER_THREADS = 4,
                 PROPERTY_ARM_CPU_MODE = 5
            };

            BOVAR_API explicit AgePredictor(const BovarModelSetting &setting);
            BOVAR_API ~AgePredictor();

            BOVAR_API  int GetCropFaceWidth() const;
            BOVAR_API  int GetCropFaceHeight() const;
            BOVAR_API  int GetCropFaceChannels() const;
            BOVAR_API  bool CropFace(const BovarImageData &image, const BovarPointF *points, BovarImageData &face) const;

            BOVAR_API bool PredictAge(const BovarImageData &image, int &age) const;

			BOVAR_API bool PredictAgeWithCrop(const BovarImageData &image, const BovarPointF *points, int &age) const;

            BOVAR_API void set(Property property, double value);

            BOVAR_API double get(Property property) const;

        private:
            AgePredictor(const AgePredictor &) = delete;
            const AgePredictor &operator=(const AgePredictor&) = delete;

        private:
            class Implement;
            Implement *m_impl;
        };
    }
    using namespace v1;
}

#endif //BOVAR_AGE_PREDICTOR_H
