#pragma once

#include "Common/Struct.h"
#include "Stream.h"
#include "BovarFaceRecognizerConfig.h"

#include <string>
#include <vector>

namespace bovar
{
	namespace BOVAR_FACE_RECOGNIZE_NAMESPACE_VERSION
    {
        class FaceRecognizer;
        /**
         * \brief Only support single thread running
         */
		class FaceDatabase
		{
		public:
			BOVAR_API explicit FaceDatabase(const BovarModelSetting &setting);
			BOVAR_API explicit FaceDatabase(const BovarModelSetting &setting, int extraction_core_number, int comparation_core_number);
			BOVAR_API ~FaceDatabase();

			/**
			 * \brief 
			 * \param level 
			 * \return older level setting
			 * \note level:
			 *  DEBUG = 1,
			 *  STATUS = 2,
			 *  INFO = 3,
			 *  FATAL = 4,
			 */
            BOVAR_API static int SetLogLevel(int level);

            BOVAR_API  int GetCropFaceWidthV2();
            BOVAR_API  int GetCropFaceHeightV2();
            BOVAR_API  int GetCropFaceChannelsV2();

            BOVAR_API  bool CropFaceV2(const BovarImageData &image, const BovarPointF *points, BovarImageData &face);

            BOVAR_API float Compare(
                const BovarImageData &image1, const BovarPointF *points1,
                const BovarImageData &image2, const BovarPointF *points2) const;

            BOVAR_API float CompareByCroppedFace(
                const BovarImageData &cropped_face_image1,
                const BovarImageData &cropped_face_image2) const;

            BOVAR_API int64_t Register(const BovarImageData &image, const BovarPointF *points);
            BOVAR_API int64_t RegisterByCroppedFace(const BovarImageData &cropped_face_image);
            BOVAR_API int Delete(int64_t index);    // return effected lines, 1 for succeed, 0 for nothing
            BOVAR_API void Clear(); // clear all faces

            BOVAR_API size_t Count() const;
            BOVAR_API int64_t Query(const BovarImageData &image, const BovarPointF *points, float *similarity = nullptr) const;    // return max index
            BOVAR_API int64_t QueryByCroppedFace(const BovarImageData &cropped_face_image, float *similarity = nullptr) const;    // return max index
 
            BOVAR_API size_t QueryTop(const BovarImageData &image, const BovarPointF *points, size_t N, int64_t *index, float *similarity) const;    // return top N faces
            BOVAR_API size_t QueryTopByCroppedFace(const BovarImageData &cropped_face_image, size_t N, int64_t *index, float *similarity) const;    // return top N faces


            BOVAR_API size_t QueryAbove(const BovarImageData &image, const BovarPointF *points, float threshold, size_t N, int64_t *index, float *similarity) const;
            BOVAR_API size_t QueryAboveByCroppedFace(const BovarImageData &cropped_face_image, float threshold, size_t N, int64_t *index, float *similarity) const;

            BOVAR_API void RegisterParallel(const BovarImageData &image, const BovarPointF *points, int64_t *index);
            BOVAR_API void RegisterByCroppedFaceParallel(const BovarImageData &cropped_face_image, int64_t *index);
            BOVAR_API void Join() const;

            BOVAR_API bool Save(const char *path) const;
            BOVAR_API bool Load(const char *path);

            BOVAR_API bool Save(StreamWriter &writer) const;
            BOVAR_API bool Load(StreamReader &reader);

            BOVAR_API FaceRecognizer *ExtractionCore(int i = 0);

		private:
			FaceDatabase(const FaceDatabase &other) = delete;
			const FaceDatabase &operator=(const FaceDatabase &other) = delete;

		private:
            class Implement;
            Implement *m_impl;
		};
	}
	using namespace BOVAR_FACE_RECOGNIZE_NAMESPACE_VERSION;
}

