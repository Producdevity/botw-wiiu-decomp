#include "botw/uking/ai/StoneBall_BRoot.h"

extern "C" const float data_1015f4a0;
extern "C" const float data_1015f4a4;

namespace uking {
namespace ai {

void StoneBall_BRoot::calc_() {
    float value = mValue_3c;
    if (value > data_1015f4a0)
        mValue_3c = value - data_1015f4a4;
}

} // namespace ai
} // namespace uking
