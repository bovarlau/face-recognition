#pragma once

#include "Common/Struct.h"
#include <string>
#include <vector>

namespace bovar
{
    namespace v2
    {
        class MaskDetector {
        public:
            /**
             * \brief initialize `MaskDetector`
             * \param setting one specifc model, or zero model
             */
            BOVAR_API explicit MaskDetector(const bovar::ModelSetting &setting = bovar::ModelSetting() );

            BOVAR_API ~MaskDetector();

            /**
             * detect if face with mask
             * @param image original image
             * @param face position of face
             * @param score mask confidence
             * @return true for with mask (score >= 0.5)
             */
            BOVAR_API bool detect(const BovarImageData &image, const BovarRect &face, float *score = nullptr);

        private:
            MaskDetector(const MaskDetector &other ) = delete;
            const MaskDetector &operator=(const MaskDetector &other ) = delete;

        private:
            class Implement;
            Implement *m_impl;
        };
    }
    using namespace v2;
}

