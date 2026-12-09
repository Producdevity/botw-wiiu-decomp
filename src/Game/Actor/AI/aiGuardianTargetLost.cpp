// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <cmath>
#include <cstring>

#include "Game/Actor/AI/aiGuardianTargetLost.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct NavPosStorage {
    u8 raw[16];
};

struct InlineParamPackStorage {
    u8 raw[0x684];
};

} // namespace

bool GuardianTargetLost::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c534u, 0x1048c538u, 0x1010cd40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c33cu, 0x1048c340u, 0x1010cd30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010cd20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010cd10u>>(type);
}

bool GuardianTargetLost::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02674a78u, this, heap);
}

void GuardianTargetLost::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02674a80u, this, params);
    const void* actor = mActor;
    fieldAt<be<f32>>(this, 0x2C) = fieldAt<be<f32>>(actor, 0x204);
    fieldAt<be<f32>>(this, 0x30) = fieldAt<be<f32>>(actor, 0x214);
    fieldAt<be<f32>>(this, 0x34) = fieldAt<be<f32>>(actor, 0x224);
    botw::abi::call<void>(0x02674ee8u, this, &fieldAt<u8>(this, 0x20));

    if (auto* nav = virtualCall<void*>(static_cast<void*>(mActor), 0xE8u, 44)) {
        botw::GuestLocal<NavPosStorage> nav_pos;
        botw::GuestLocal<sead::Vector3f> out_pos;
        botw::abi::call<void>(0x034677b0u, nav, nav_pos.ptr(), out_pos.ptr(),
                              &fieldAt<u8>(this, 0x20), 3.0f);
        if (botw::abi::call<bool>(0x03473414u, nav_pos.ptr())) {
            fieldAt<be<f32>>(this, 0x28) = out_pos->z;
            fieldAt<be<f32>>(this, 0x24) = out_pos->y;
            fieldAt<be<f32>>(this, 0x20) = out_pos->x;
        }
        botw::abi::call<void>(0x0347339cu, nav_pos.ptr(), 2u);
    }

    fieldAt<be<s32>>(this, 0x38) = 0;
    fieldAt<be<f32>>(this, 0x3C) = 0.0f;
    botw::abi::call<void>(0x026a3400u, this);
}

void GuardianTargetLost::leave_() { botw::abi::tail_call<void>(0x02674a88u, this); }

void GuardianTargetLost::loadParams_() {
    botw::abi::call<void>(0x02674a8cu, this); // base::loadParams_
    getStaticParam(&mLostCountMax_s, "LostCountMax");
    getStaticParam(&mMoveRange_s, "MoveRange");
    getStaticParam(&mBackOffset_s, "BackOffset");
    getStaticParam(&mAirThreshold_s, "AirThreshold");
}

BOTW_EXPORT(0x026a40ac, &GuardianTargetLost::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026a41a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02674a24u>);
BOTW_EXPORT(0x026a33fc, &GuardianTargetLost::init_);
BOTW_EXPORT(0x026a3684, &GuardianTargetLost::enter_);
BOTW_EXPORT(0x026a3c24, &GuardianTargetLost::leave_);
BOTW_EXPORT(0x026a3c28, &GuardianTargetLost::loadParams_);
} // namespace uking::ai
