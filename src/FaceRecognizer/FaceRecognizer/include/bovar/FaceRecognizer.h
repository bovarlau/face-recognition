//
// Created by bovar on 2022-7-18.
//

#ifndef BOVAR_FACERECOGNIZER_FACERECOGNIZER_H
#define BOVAR_FACERECOGNIZER_FACERECOGNIZER_H

#include "Common/Struct.h"
#include "bovar/BovarFaceRecognizerConfig.h"


namespace bovar {
    namespace BOVAR_FACE_RECOGNIZE_NAMESPACE_VERSION {
        class FaceRecognizer {
        public:
            using self = FaceRecognizer;
            enum Property {
                 PROPERTY_NUMBER_THREADS = 4,
                 PROPERTY_ARM_CPU_MODE = 5
            };

            BOVAR_API explicit FaceRecognizer(const BovarModelSetting &setting);
            BOVAR_API ~FaceRecognizer();

            BOVAR_API FaceRecognizer(const self *other);

            BOVAR_API static int GetCropFaceWidth();
            BOVAR_API static int GetCropFaceHeight();
            BOVAR_API static int GetCropFaceChannels();

            BOVAR_API static bool CropFace(const BovarImageData &image, const BovarPointF *points, BovarImageData &face);

            BOVAR_API int GetExtractFeatureSize() const;

            BOVAR_API bool ExtractCroppedFace(const BovarImageData &image, float *features) const;

            BOVAR_API bool Extract(const BovarImageData &image, const BovarPointF *points, float *features) const;

            BOVAR_API float CalculateSimilarity(const float *features1, const float *features2) const;

            static bovar::ImageData CropFace(const BovarImageData &image, const BovarPointF *points) {
                bovar::ImageData face(GetCropFaceWidth(), GetCropFaceHeight(), GetCropFaceChannels());
                CropFace(image, points, face);
                return face;
            }

            BOVAR_API int GetCropFaceWidthV2() const;

            BOVAR_API int GetCropFaceHeightV2() const;

            BOVAR_API int GetCropFaceChannelsV2() const;

            BOVAR_API bool CropFaceV2(const BovarImageData &image, const BovarPointF *points, BovarImageData &face);

            bovar::ImageData CropFaceV2(const BovarImageData &image, const BovarPointF *points) {
                bovar::ImageData face(GetCropFaceWidthV2(), GetCropFaceHeightV2(), GetCropFaceChannelsV2());
                CropFaceV2(image, points, face);
                return face;
            }

            BOVAR_API void set(Property property, double value);

            BOVAR_API double get(Property property) const;


        private:
            FaceRecognizer(const FaceRecognizer &) = delete;
            const FaceRecognizer &operator=(const FaceRecognizer&) = delete;

        private:
            class Implement;
            Implement *m_impl;
        };
    }
    using namespace BOVAR_FACE_RECOGNIZE_NAMESPACE_VERSION;
}

#endif //BOVAR_FACERECOGNIZER_FACERECOGNIZER_H
