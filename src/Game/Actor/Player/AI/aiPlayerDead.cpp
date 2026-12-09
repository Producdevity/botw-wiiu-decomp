// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerDead.h"

namespace uking::ai {

bool PlayerDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901fcu, 0x104911a4u, 0x101dee98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101dee88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dee78u>>(type);
}

bool PlayerDead::init_(sead::Heap* heap) { return true; }

void PlayerDead::loadParams_() {
    getStaticParam(&mRumbleType_s, "RumbleType");
    getStaticParam(&mRumblePower_s, "RumblePower");
}

BOTW_EXPORT(0x02d054e0, &PlayerDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d0559c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d055f0, &PlayerDead::init_);
BOTW_EXPORT(0x02d048ec, &PlayerDead::loadParams_);

} // namespace uking::ai
