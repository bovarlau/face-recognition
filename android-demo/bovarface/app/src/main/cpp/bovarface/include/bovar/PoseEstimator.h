#pragma once

#include "Common/Struct.h"
#include <string>
#include <vector>

#define BOVAR_POSE_ESTIMATOR_MAJOR_VERSION 1
#define BOVAR_POSE_ESTIMATOR_MINOR_VERSION 0
#define BOVAR_POSE_ESTIMATOR_SINOR_VERSION 0

namespace bovar
{
    namespace v1
    {
        class PoseEstimator {
        public:
            enum Axis
            {
                YAW     = 0,
                PITCH   = 1,
                ROLL    = 2,
            };

            enum Property {
                PROPERTY_NUMBER_THREADS = 4,
                PROPERTY_ARM_CPU_MODE = 5
            }; 

            /**
             * \brief initialize `PoseEstimator`
             * \param setting one specifc model, or zero model
             */
            BOVAR_API explicit PoseEstimator( const bovar::ModelSetting &setting = bovar::ModelSetting() );

            BOVAR_API ~PoseEstimator();


            /**
             * \brief Feed image to `PoseEstimator`
             * \param image The orginal image
             * \param face The face location
             */
            BOVAR_API void Feed( const BovarImageData &image, const BovarRect &face ) const;

            /**
             * \brief get angle on given axis
             * \param axis \sa `Axis`: YAW, PITCH, or ROLL
             * \return angle on given axis
             * \note Must `Feed` image and face first.
             */
            BOVAR_API float Get( Axis axis ) const;

            /**
             * \brief Get angle from given face on image
             * \param image The orginal image
             * \param face The face location
             * \param [out] yaw angle on axis yaw
             * \param [out] pitch angle on axis pitch
             * \param [out] roll angle on axis roll
             * \note yaw, pitch or roll can be nullptr
             */
            BOVAR_API void Estimate( const BovarImageData &image, const BovarRect &face, float *yaw, float *pitch, float *roll ) const;


            BOVAR_API void set(Property property, double value);

            BOVAR_API double get(Property property) const;


        private:
            PoseEstimator( const PoseEstimator &other ) = delete;
            const PoseEstimator &operator=( const PoseEstimator &other ) = delete;

        private:
            class Implement;
            Implement *m_impl;
        };
    }
    using namespace v1;
}

