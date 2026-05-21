#ifndef INC_BOVAR_FACETRACKING_H
#define INC_BOVAR_FACETRACKING_H

#include "Common/Struct.h"
#include "CTrackingFaceInfo.h"
#include <string>
#include <vector>


namespace bovar
{
    namespace v1
    {
        class FaceTracker {
        public:
            /**
             * \brief initialize FaceTracker with face detector model
             * \param setting model used by FaceDetector
             * \param video_width input video frame width
             * \param video_height input video frame height
             */
            BOVAR_API explicit FaceTracker( const bovar::ModelSetting &setting, int video_width, int video_height );
            BOVAR_API ~FaceTracker();

            BOVAR_API void SetSingleCalculationThreads( int num );
            
            /**
             * Set tracking frame interval
             */
            BOVAR_API void SetInterval(int interval); 

            /**
             * \brief 检测人脸
             * \param [in] image 输入图像，需要 RGB 彩色通道
             * \return 检测到的人脸（BovarTrackingFaceInfo）数组
             * \note 此函数不支持多线程调用，在多线程环境下需要建立对应的 FaceTracker 的对象分别调用检测函数
             * \see BovarTrackingFaceInfo, BovarImageData
             */
            BOVAR_API BovarTrackingFaceInfoArray Track( const BovarImageData &image ) const;

            /**
             * \brief 检测人脸
             * \param [in] image 输入图像，需要 RGB 彩色通道
             * \param [in] frame_no 输入帧号，跟输出帧号有关
             * \return 检测到的人脸（BovarTrackingFaceInfo）数组
             * \note 此函数不支持多线程调用，在多线程环境下需要建立对应的 FaceTracker 的对象分别调用检测函数
             * \see BovarTrackingFaceInfo, BovarImageData
             * \note frame_no 小于0 则自动化 frame_no
             */
            BOVAR_API BovarTrackingFaceInfoArray Track( const BovarImageData &image, int frame_no ) const;

            /**
             * \brief 设置最小人脸
             * \param [in] size 最小可检测的人脸大小，为人脸宽和高乘积的二次根值
             * \note 最小人脸为 20，小于 20 的值会被忽略
             */
            BOVAR_API void SetMinFaceSize( int32_t size );

            /**
             * \brief 获取最小人脸
             * \return 最小可检测的人脸大小，为人脸宽和高乘积的二次根值
             */
            BOVAR_API int32_t GetMinFaceSize() const;


            BOVAR_API void SetThreshold( float thresh );

            BOVAR_API float GetThreshold() const;
  
            BOVAR_API void SetVideoStable(bool stable = true);

            BOVAR_API bool GetVideoStable() const;

            BOVAR_API void SetVideoSize(int vidwidth, int vidheight);

            BOVAR_API void Reset();           
        private:
            FaceTracker( const FaceTracker &other ) = delete;
            const FaceTracker &operator=( const FaceTracker &other ) = delete;

        private:
            class Implement;
            Implement *m_impl;
        };
    }
    using namespace v1;
}

#endif
