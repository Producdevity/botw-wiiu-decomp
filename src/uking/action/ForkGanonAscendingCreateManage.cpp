#include "botw/uking/action/ForkGanonAscendingCreateManage.h"

extern "C" void fn_02b85c0c(void* region);

namespace uking {
namespace action {

bool ForkGanonAscendingCreateManage::updateForPreDelete() {
    fn_02b85c0c(mRegion_1c);
    return true;
}

} // namespace action
} // namespace uking
