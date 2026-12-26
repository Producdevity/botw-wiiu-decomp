// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPlayerToAnchorGimmickReset.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void WarpPlayerToAnchorGimmickReset::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    const f32 timer = detail::readField<f32>(this, 0x34);
    const f32 step = detail::readGlobal<f32>(0x100b9460u);
    if (timer > detail::readGlobal<f32>(0x100b945cu)) {
        if (timer > static_cast<f32>(*detail::ptrOf(mWaitFrameAfterReset_s))) {
            detail::setFinished(this);
        }
        detail::writeField<f32>(this, 0x34, detail::readField<f32>(this, 0x34) + step);
        return;
    }

    if (detail::readField<u8>(this, 0x30) == 0u) {
        void* mgr = detail::readGlobalPtr(0x10463ee8u);
        if (mgr == nullptr) {
            detail::setFailed(this);
            return;
        }
        if (botw::abi::call<u32>(0x02c581dcu, mgr) != 0u) {
            detail::writeField<u8>(this, 0x30, 1u);
        }
        return;
    }

    const void* pause_mgr = detail::readGlobalPtr(0x1047be88u);
    const void* fade_entry = nullptr;
    if (detail::readField<u32>(pause_mgr, 0x45c) > 3u) {
        fade_entry = detail::readPtr(detail::readPtr(pause_mgr, 0x464), 0x0c);
    }
    if (!(detail::readField<f32>(fade_entry, 0x14) < step)) {
        detail::writeField<f32>(this, 0x34, timer + step);
    }
}

bool WarpPlayerToAnchorGimmickReset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aebcu, 0x1048aec0u, 0x100b943cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b942cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b941cu>>(type);
}

void WarpPlayerToAnchorGimmickReset::leave_() {}

void WarpPlayerToAnchorGimmickReset::loadParams_() {
    getStaticParam(&mWaitFrameAfterReset_s, "WaitFrameAfterReset");
    getMapUnitParam(&mAnchorName_m, "AnchorName");
    getMapUnitParam(&mAnchorUniqueName_m, "AnchorUniqueName");
}

bool WarpPlayerToAnchorGimmickReset::init_(sead::Heap* heap) {
    constexpr u32 kGetPlayer = 0x02d41c94u;
    constexpr u32 kGetScale = 0x030e85ccu;
    (void)heap;
    actor::ActorAccess player;
    botw::abi::call<void>(kGetPlayer, player.ptr());
    if (player.hasProc())
        mPlayerScale = *botw::abi::call<const sead::Vector3f*>(kGetScale, player.ptr());
    else
        mPlayerScale = {1.0f, 1.0f, 1.0f};
    mIsReset = 0;
    mWaitTime = 0.0f;
    return true;
}

BOTW_EXPORT(0x02451ffc, &WarpPlayerToAnchorGimmickReset::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024515f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02451b1c, &WarpPlayerToAnchorGimmickReset::calc_);
BOTW_EXPORT(0x02451c9c, &WarpPlayerToAnchorGimmickReset::leave_);
BOTW_EXPORT(0x02451ca0, &WarpPlayerToAnchorGimmickReset::loadParams_);
BOTW_EXPORT(0x0245164c, &WarpPlayerToAnchorGimmickReset::init_);

} // namespace uking::action
