#include "botw/uking/action/TeachPlayerInAreaForRefActor.h"

extern "C" int fn_0339a0d0(void* actor);

extern "C" void fn_02420878(uking::action::TeachPlayerInAreaForRefActor* action, int value);

namespace uking {
namespace action {

void TeachPlayerInAreaForRefActor::enter_(ksys::act::ai::InlineParamPack*) {
    int value = fn_0339a0d0(mActor);
    mFlag_14 = value;
    if (value != 0)
        fn_02420878(this, 1);
}

} // namespace action
} // namespace uking
