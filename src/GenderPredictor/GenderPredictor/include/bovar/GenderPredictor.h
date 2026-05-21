#ifndef BOVAR_GENDER_PREDICTOR_H
#define BOVAR_GENDER_PREDICTOR_H

#include "Common/Struct.h"

#define BOVAR_AGE_PREDICTOR_MAJOR_VERSION 1
#define BOVAR_AGE_PREDICTOR_MINOR_VERSION 0
#define BOVAR_AGE_PREDICTOR_SINOR_VERSION 0

namespace bovar {
    namespace v1 {
        class GenderPredictor {
        public:

			enum Property {
                 PROPERTY_NUMBER_THREADS = 4,
                 PROPERTY_ARM_CPU_MODE = 5
            };

			enum GENDER
			{
				MALE,
				FEMALE
			};

            BOVAR_API explicit GenderPredictor(const BovarModelSetting &setting);
            BOVAR_API ~GenderPredictor();

            BOVAR_API  int GetCropFaceWidth() const;
            BOVAR_API  int GetCropFaceHeight() const;
            BOVAR_API  int GetCropFaceChannels() const;
            BOVAR_API  bool CropFace(const BovarImageData &image, const BovarPointF *points, BovarImageData &face) const;

            BOVAR_API bool PredictGender(const BovarImageData &image, GENDER &gender) const;

			BOVAR_API bool PredictGenderWithCrop(const BovarImageData &image, const BovarPointF *points, GENDER &gender) const;

            BOVAR_API void set(Property property, double value);

            BOVAR_API double get(Property property) const;

        private:
            GenderPredictor(const GenderPredictor &) = delete;
            const GenderPredictor &operator=(const GenderPredictor&) = delete;

        private:
            class Implement;
            Implement *m_impl;
        };
    }
    using namespace v1;
}

#endif //BOVAR_GENDER_PREDICTOR_H
