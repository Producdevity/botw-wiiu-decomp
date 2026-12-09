// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerSwim.h"

namespace uking::ai {

bool PlayerSwim::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490234u, 0x1049127cu, 0x101e1e28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101e1e18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101e1e08u>>(type);
}

bool PlayerSwim::init_(sead::Heap* heap) { return true; }

void PlayerSwim::loadParams_() {
    getStaticParam(&mCatchHeightL_s, "CatchHeightL");
    getStaticParam(&mCatchHeightH_s, "CatchHeightH");
    getStaticParam(&mEnableHeight_s, "EnableHeight");
}

BOTW_EXPORT(0x02d2f7d8, &PlayerSwim::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d2f894, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d2f8e8, &PlayerSwim::init_);
BOTW_EXPORT(0x02d2ecb0, &PlayerSwim::loadParams_);

} // namespace uking::ai
