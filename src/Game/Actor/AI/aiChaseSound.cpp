// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChaseSound.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool ChaseSound::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b774u, 0x1048b770u, 0x100d8e30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d8e20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d8e10u>>(type);
}

void ChaseSound::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    botw::abi::call<void>(0x02959de8u, detail::ptrOf(mActor));
    if (void* ray = detail::readPtr(this, 0x48)) {
        botw::abi::call<void>(0x034cc350u, ray);
        detail::writeField<u32>(this, 0x48, 0u);
    }

    void* actor = detail::ptrOf(mActor);
    const u32 pos_x = detail::readField<u32>(actor, 0x204);
    const u32 timer_init = detail::readGlobal<u32>(0x100d8eecu);
    const u32 pos_y = detail::readField<u32>(actor, 0x214);
    const u32 pos_z = detail::readField<u32>(actor, 0x224);
    detail::writeField<u32>(this, 0x4c, pos_x);
    detail::writeField<u32>(this, 0x50, pos_y);
    detail::writeField<u32>(this, 0x44, timer_init);
    detail::writeField<u32>(this, 0x54, pos_z);

    if (botw::abi::call<u32>(0x025395e8u, this) == 0u) {
        botw::abi::call<void>(0x02539e8cu, this);
    } else if (botw::abi::call<u32>(0x02539d50u, this) == 0u) {
        setFailed();
    }
}

void ChaseSound::loadParams_() {
    getStaticParam(&mTargetUpdateIntervalMin_s, "TargetUpdateIntervalMin");
    getStaticParam(&mTargetUpdateIntervalMax_s, "TargetUpdateIntervalMax");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mTurnDir_s, "TurnDir");
    getStaticParam(&mUseViewPointSimpleOffset_s, "UseViewPointSimpleOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0253aed0, &ChaseSound::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0253af8c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02539f34, &ChaseSound::enter_);
BOTW_EXPORT(0x0253a748, &ChaseSound::loadParams_);

} // namespace uking::ai
