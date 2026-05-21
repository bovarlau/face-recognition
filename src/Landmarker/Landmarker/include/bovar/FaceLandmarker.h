//
// Created by bovar on 2022-7-16.
//

#ifndef BOVAR_FACELANDMARKER_FACELANDMARKER_H
#define BOVAR_FACELANDMARKER_FACELANDMARKER_H

#include "Common/Struct.h"
#include "bovar/BovarFaceLandmarkerConfig.h"

namespace bovar {
    namespace BOVAR_FACE_LANDMARKER_NAMESPACE_VERSION {
        class FaceLandmarker {
        public:
            using self = FaceLandmarker;

            BOVAR_API explicit FaceLandmarker(const BovarModelSetting &setting);
            BOVAR_API ~FaceLandmarker();

            BOVAR_API FaceLandmarker(const self *other);

            BOVAR_API int number() const;

            BOVAR_API void mark(const BovarImageData &image, const BovarRect &face, BovarPointF *points) const;

            BOVAR_API void mark(const BovarImageData &image, const BovarRect &face, BovarPointF *points, int32_t *mask) const;

            std::vector<BovarPointF> mark(const BovarImageData &image, const BovarRect &face) const {
                std::vector<BovarPointF> points(this->number());
                mark(image, face, points.data());
                return points;
            }

            class PointWithMask {
            public:
                BovarPointF point;
                bool mask;
            };

            std::vector<PointWithMask> mark_v2(const BovarImageData &image, const BovarRect &face) const {
                std::vector<BovarPointF> points(this->number());
                std::vector<int32_t> masks(this->number());
                mark(image, face, points.data(), masks.data());
                std::vector<PointWithMask> point_with_masks(this->number());
                for (int i = 0; i < this->number(); ++i) {
                    point_with_masks[i].point = points[i];
                    point_with_masks[i].mask = masks[i];
                }
                return point_with_masks;
            }

        private:
            FaceLandmarker(const FaceLandmarker &) = delete;
            const FaceLandmarker &operator=(const FaceLandmarker&) = delete;

        private:
            class Implement;
            Implement *m_impl;
        };
    }
    using namespace BOVAR_FACE_LANDMARKER_NAMESPACE_VERSION;
}

#endif //BOVAR_FACELANDMARKER_FACELANDMARKER_H
