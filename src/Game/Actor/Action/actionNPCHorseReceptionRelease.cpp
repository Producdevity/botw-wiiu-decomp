// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCHorseReceptionRelease.h"

#include "Game/Actor/Action/actionCommon.h"
#include <math/seadVector.h>

namespace uking::action {

namespace {

struct HorseReceptionGameDataMgrView {
    BOTW_PAD(0x00, 0x700);
    gptr<gptr<void>> mBoolFlagMgr{};
    be<u8> mFlag704{};
};
BOTW_CHECK_OFFSET(HorseReceptionGameDataMgrView, mBoolFlagMgr, 0x700);
BOTW_CHECK_OFFSET(HorseReceptionGameDataMgrView, mFlag704, 0x704);

} // namespace

bool NPCHorseReceptionRelease::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d18u, 0x10489d1cu, 0x100838ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100838dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100838ccu>>(type);
}

void NPCHorseReceptionRelease::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mOpened = 0;
}

void NPCHorseReceptionRelease::calc_() {
    const auto* baseDir = reinterpret_cast<const sead::Vector3f*>(detail::globalPtr(0x10549de8u));
    botw::GuestLocal<sead::Vector3f> dir;
    dir->x = -static_cast<f32>(baseDir->x);
    dir->y = -static_cast<f32>(baseDir->y);
    dir->z = -static_cast<f32>(baseDir->z);
    botw::abi::call<void>(0x02b74230u, detail::ptrOf(mActor), dir.ptr(), 0.0f);
    botw::abi::call<void>(0x02b746c0u, detail::ptrOf(mActor), 0.0f);
    if (mOpened == 0) {
        botw::abi::call<void>(0x030768c4u);
        mOpened = 1;
        return;
    }
    auto* gdm = detail::ptrOf(*reinterpret_cast<const gptr<HorseReceptionGameDataMgrView>*>(
        detail::globalPtr(0x1046d5b0u)));
    botw::GuestLocal<be<u8>> outFlag;
    *outFlag = 0;
    botw::GuestLocal<sead::SafeString> key(
        reinterpret_cast<const char*>(detail::globalPtr(0x10083900u)));
    auto* boolMgr = detail::ptrOf(*detail::ptrOf(gdm->mBoolFlagMgr));
    if (botw::abi::call<u32>(0x0320fa14u, boolMgr, outFlag.ptr(), key.ptr(),
                             static_cast<u32>(gdm->mFlag704), 1u) != 0 &&
        static_cast<u8>(*outFlag) != 0) {
        detail::setFinished(this);
    }
    if (botw::abi::call<u32>(0x03076b58u) == 0) {
        detail::setFinished(this);
    }
}

BOTW_EXPORT(0x02316ac0, &NPCHorseReceptionRelease::enter_);
BOTW_EXPORT(0x02316acc, &NPCHorseReceptionRelease::calc_);
BOTW_EXPORT(0x02316a6c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02316ef4, &NPCHorseReceptionRelease::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
