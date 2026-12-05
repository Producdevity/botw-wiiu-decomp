#include "botw/uking/action/ForkWeaponShockWave.h"

namespace uking {
namespace action {

void ForkWeaponShockWave::enter_(ksys::act::ai::InlineParamPack*) {
    mFlags |= Flag_Changeable;
    mFlag_24 = false;
}

} // namespace action
} // namespace uking
