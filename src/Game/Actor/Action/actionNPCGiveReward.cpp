// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCGiveReward.h"

#include "Game/Actor/Action/actionCommon.h"
#include <math/seadVector.h>

namespace uking::action {

void NPCGiveReward::calc_() {
    const auto* baseDir = reinterpret_cast<const sead::Vector3f*>(detail::globalPtr(0x10549de8u));
    botw::GuestLocal<sead::Vector3f> dir;
    dir->x = -static_cast<f32>(baseDir->x);
    dir->y = -static_cast<f32>(baseDir->y);
    dir->z = -static_cast<f32>(baseDir->z);
    botw::abi::call<void>(0x02b74230u, detail::ptrOf(mActor), dir.ptr(), 0.0f);
    botw::abi::call<void>(0x02b746c0u, detail::ptrOf(mActor), 0.0f);
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0) {
        return;
    }
    auto* uiMgr =
        detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1047b054u)));
    if (!uiMgr || botw::abi::call<u32>(0x035fda08u, uiMgr) != 0) {
        return;
    }
    const s32 amt = static_cast<s32>(mRupeeAmount10);
    auto* gdm = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046d5b0u)));
    if (amt > 0 && gdm) {
        botw::GuestLocal<sead::SafeString> key(
            reinterpret_cast<const char*>(detail::globalPtr(0x100834c8u)));
        botw::abi::call<void>(0x03204a14u, gdm, amt, key.ptr());
        botw::abi::call<void>(0x03392248u);
    }
    detail::setFinished(this);
}

bool NPCGiveReward::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d00u, 0x10489d04u, 0x10083450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10083440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10083430u>>(type);
}

BOTW_EXPORT(0x0231516c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02315500, &NPCGiveReward::calc_);
BOTW_EXPORT(0x023158f4, &NPCGiveReward::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
