//
// Created by bovar on 2022-07-17.
//

#ifndef BOVAR_QUALITYEVALUATOR_QUALITYOFBRIGHTNESS_H
#define BOVAR_QUALITYEVALUATOR_QUALITYOFBRIGHTNESS_H

#include "QualityStructure.h"

namespace bovar {
    namespace v1 {
        class QualityOfBrightness : public QualityRule {
        public:
            using self = QualityOfBrightness;
            using supper = QualityRule;

            /**
             * Construct with recommend parameters
             */
            BOVAR_API QualityOfBrightness();
            /**
             *
             * @param v0
             * @param v1
             * @param v2
             * @param v3
             * [0, v0) and [v3, ~) => LOW
             * [v0, v1) and [v2, v3) => MEDIUM
             * [v1, v2) => HIGH
             */
            BOVAR_API QualityOfBrightness(float v0, float v1, float v2, float v3);

            BOVAR_API ~QualityOfBrightness() override;

            BOVAR_API QualityResult check(
                    const BovarImageData &image,
                    const BovarRect &face,
                    const BovarPointF *points,
                    const int32_t N) override;

        private:
            QualityOfBrightness(const QualityOfBrightness &) = delete;
            QualityOfBrightness &operator=(const QualityOfBrightness &) = delete;

        private:
            void *m_data;
        };
    }
    using namespace v1;
}

#endif //SEETA_QUALITYEVALUATOR_QUALITYOFBRIGHTNESS_H
