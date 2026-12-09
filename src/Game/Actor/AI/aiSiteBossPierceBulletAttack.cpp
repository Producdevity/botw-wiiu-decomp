#include "Game/Actor/AI/aiSiteBossPierceBulletAttack.h"

namespace uking::ai {

bool SiteBossPierceBulletAttack::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028cae1cu, this, heap);
}

BOTW_EXPORT(0x028be9c0, &SiteBossPierceBulletAttack::init_);
BOTW_EXPORT(0x028bf540, &aiHandlePendingChildChange);

} // namespace uking::ai
