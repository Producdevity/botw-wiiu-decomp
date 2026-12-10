// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRandomJump.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool RandomJump::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a1c4u, 0x1048a1c0u, 0x10091580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10091570u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10091560u>>(type);
}

bool RandomJump::init_(sead::Heap* heap) { return true; }

void RandomJump::loadParams_() {
    getStaticParam(&mAngleLimit_s, "AngleLimit");
    getStaticParam(&mHeightMin_s, "HeightMin");
    getStaticParam(&mHeightMaxOffset_s, "HeightMaxOffset");
    getStaticParam(&mDistanceMin_s, "DistanceMin");
    getStaticParam(&mDistanceMaxOffset_s, "DistanceMaxOffset");
    getStaticParam(&mIsReturnByHitWall_s, "IsReturnByHitWall");
    getStaticParam(&mASName_s, "ASName");
}

void RandomJump::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x02c1b6c0u, detail::ptrOf(mActor), 0u);
    if (res_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_2 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344ae90u, res_2, detail::globalPtr(0x10549dd0u));
}

bool RandomJump::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0x48);
    if (static_cast<s32>(val_1) == 2) {
        return ((1u & 0xffu)) != 0;
    }
    u8 val_2 = detail::readField<u8>(this, 0xb);
    if ((val_2 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    if (static_cast<s32>(val_1) != 1) {
        return ((0u & 0xffu)) != 0;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x02c1b6c0u, detail::ptrOf(mActor), 0u);
        if (res_3 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        return ((0u & 0xffu)) != 0;
    }
}

BOTW_EXPORT(0x0236eacc, &RandomJump::leave_);
BOTW_EXPORT(0x0236ec38, &RandomJump::isFinished);
BOTW_EXPORT(0x0236ed84, &RandomJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0236ee40, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0236e178, &RandomJump::init_);
BOTW_EXPORT(0x0236eb24, &RandomJump::loadParams_);

} // namespace uking::action
