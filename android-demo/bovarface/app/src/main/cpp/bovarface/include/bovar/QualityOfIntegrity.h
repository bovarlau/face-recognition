#ifndef BOVAR_QUALITYEVALUATOR_QUALITYOFINTEGRITY_H
#define BOVAR_QUALITYEVALUATOR_QUALITYOFINTEGRITY_H
#include "QualityStructure.h"

namespace bovar {
	namespace v1 {
		class QualityOfIntegrity : public QualityRule {
		public:
			using self = QualityOfIntegrity;
			using supper = QualityRule;

			BOVAR_API QualityOfIntegrity();

			/*
			* shift_thresh image outside to inner's ratio
			* face inner high => HIGH
			* face between low and high => MEDIUM
			* face beyond low => LOW
			*/
			BOVAR_API QualityOfIntegrity(float low, float high);

			BOVAR_API ~QualityOfIntegrity() override;

			BOVAR_API QualityResult check(
				const BovarImageData &image,
				const BovarRect &face,
				const BovarPointF* points,
				const int32_t num) override;

		private:
			QualityOfIntegrity(const QualityOfIntegrity &) = delete;
			QualityOfIntegrity &operator=(const QualityOfIntegrity &) = delete;
		private:
			void* m_data;

		};
	}
	using namespace v1;
}
#endif