#include "botw/uking/action/AirOctaMoveBase.h"

extern "C" void fn_037988ac(void* actor, void* region);
extern "C" const float data_10015a7c;

extern "C" void fn_020ba900(uking::action::AirOctaMoveBase* action) {
    action->mFlags_134 &= ~1;
    action->mValue_24 = data_10015a7c;
}

namespace uking {
namespace action {

void AirOctaMoveBase::leave_() {
    fn_037988ac(mActor, mRegionA_4c);
    fn_037988ac(mActor, mRegionB_c0);
}

} // namespace action
} // namespace uking
