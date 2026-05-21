#ifndef BOVAR_QUALITYEVALUATOR_QUALITYOFCLARITY_H
#define BOVAR_QUALITYEVALUATOR_QUALITYOFCLARITY_H
#include "QualityStructure.h"

namespace bovar {
	namespace v1 {
		class QualityOfClarity : public QualityRule {
		public:
			using self = QualityOfClarity;
			using supper = QualityRule;

			/**
			 * Construct with recommanded parameters
			 */
			BOVAR_API QualityOfClarity();

			/*
			 *@param low
			 *@param high
			 *[0, low)=> LOW
			 *[low, high)=> MEDIUM
			 *[high, ~)=> HIGH
			 */
			BOVAR_API QualityOfClarity(float low, float high);

			BOVAR_API ~QualityOfClarity() override;

			BOVAR_API QualityResult check(
				const BovarImageData &image,
				const BovarRect &face,
				const BovarPointF* points,
				const int32_t num) override;

		private:
			QualityOfClarity(const QualityOfClarity &) = delete;
			QualityOfClarity &operator=(const QualityOfClarity &) = delete;
		private:
			void* m_data;

		};
	}
	using namespace v1;
}
#endif