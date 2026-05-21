//
// Created by bovar on 2022-07-17.
//

#ifndef BOVAR_QUALITYEVALUATOR_QUALITYOFPOSE_H
#define BOVAR_QUALITYEVALUATOR_QUALITYOFPOSE_H

#include "QualityStructure.h"

namespace bovar {
    namespace v1 {
        class QualityOfPose : public QualityRule {
        public:
            using self = QualityOfPose;
            using supper = QualityRule;

            /**
             * Construct with recommend parameters
             */
            BOVAR_API QualityOfPose();

            BOVAR_API ~QualityOfPose() override;

            BOVAR_API QualityResult check(
                    const BovarImageData &image,
                    const BovarRect &face,
                    const BovarPointF *points,
                    const int32_t N) override;

        private:
            QualityOfPose(const QualityOfPose &) = delete;
            QualityOfPose &operator=(const QualityOfPose &) = delete;

        private:
            void *m_data;
        };
    }
    using namespace v1;
}

#endif //BOVAR_QUALITYEVALUATOR_QUALITYOFPOSE_H
