//
// Created by bovar on 2022-07-17.
//

#ifndef BOVAR_QUALITYEVALUATOR_QUALITYOFPOSEEX_H
#define BOVAR_QUALITYEVALUATOR_QUALITYOFPOSEEX_H

#include "QualityStructure.h"

namespace bovar {
    namespace v1 {

        class QualityOfPoseEx : public QualityRule {
        public:

            enum PROPERTY
            {
                YAW_LOW_THRESHOLD = 0,
                YAW_HIGH_THRESHOLD = 1,
                PITCH_LOW_THRESHOLD = 2,
                PITCH_HIGH_THRESHOLD = 3,
                ROLL_LOW_THRESHOLD = 4, 
                ROLL_HIGH_THRESHOLD = 5
            };

            using self = QualityOfPoseEx;
            using supper = QualityRule;

            /**
             * Construct with recommend parameters
             */
            BOVAR_API QualityOfPoseEx(const BovarModelSetting &setting);

            BOVAR_API ~QualityOfPoseEx() override;

            BOVAR_API QualityResult check(
                    const BovarImageData &image,
                    const BovarRect &face,
                    const BovarPointF *points,
                    const int32_t N) override;
					
			BOVAR_API bool check(
                    const BovarImageData &image,
                    const BovarRect &face,
                    const BovarPointF *points,
                    const int32_t N,
					float &yaw,
					float &pitch,
					float &roll);


            BOVAR_API float get(PROPERTY property);
 
            BOVAR_API void set(PROPERTY property, float value);
        private:
            QualityOfPoseEx(const QualityOfPoseEx &) = delete;
            QualityOfPoseEx &operator=(const QualityOfPoseEx &) = delete;

        private:
            void *m_data;
            float m_yaw_low;
            float m_pitch_low;
            float m_roll_low;

            float m_yaw_high;
            float m_pitch_high;
            float m_roll_high;
        };
    }
    using namespace v1;
}

#endif //BOVAR_QUALITYEVALUATOR_QUALITYOFPOSEEX_H
