#include "Game/Actor/AI/aiSiteBossPierceBulletAttack.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool SiteBossPierceBulletAttack::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028cae1cu, this, heap);
}

void SiteBossPierceBulletAttack::calc_() {
    botw::abi::call<void>(0x028cb23cu, this);
    if (aiIsCurrentChildRaw(this, rodataStr<0x1015729cu>("弾発射")))
        botw::abi::call<void>(0x0294c588u, rawPtr(mActor));
}

BOTW_EXPORT(0x028be9c0, &SiteBossPierceBulletAttack::init_);
BOTW_EXPORT(0x028be9f8, &SiteBossPierceBulletAttack::calc_);
BOTW_EXPORT(0x028bf540, &aiHandlePendingChildChange);

} // namespace uking::ai
