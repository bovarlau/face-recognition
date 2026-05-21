//
// Created by bovar on 2022-07-17.
//

#ifndef BOVAR_QUALITYEVALUATOR_QUALITYOFRESOLUTION_H
#define BOVAR_QUALITYEVALUATOR_QUALITYOFRESOLUTION_H

#include "QualityStructure.h"

namespace bovar {
    namespace v1 {
        class QualityOfResolution : public QualityRule {
        public:
            using self = QualityOfResolution;
            using supper = QualityRule;

            /**
             * Construct with recommend parameters
             */
            BOVAR_API QualityOfResolution();

            /**
             *
             * @param low
             * @param high
             * [0, low) and [v3, ~) => LOW
             * [low, high) and [v2, v3) => MEDIUM
             * [high, ~) => HIGH
             */
            BOVAR_API QualityOfResolution(float low, float high);

            BOVAR_API ~QualityOfResolution() override;

            BOVAR_API QualityResult check(
                    const BovarImageData &image,
                    const BovarRect &face,
                    const BovarPointF *points,
                    const int32_t N) override;

        private:
            QualityOfResolution(const QualityOfResolution &) = delete;
            QualityOfResolution &operator=(const QualityOfResolution &) = delete;

        private:
            void *m_data;
        };
    }
    using namespace v1;
}

#endif //BOVAR_QUALITYEVALUATOR_QUALITYOFRESOLUTION_H
