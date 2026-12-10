// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpTackle.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void JumpTackle::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mMinSpeed_s, "MinSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpHeightMaxOffset_s, "JumpHeightMaxOffset");
    getStaticParam(&mIsFinishedAtPreLandFrame_s, "IsFinishedAtPreLandFrame");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool JumpTackle::init_(sead::Heap* heap) { return true; }

bool JumpTackle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489024u, 0x10489028u, 0x10074374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007433cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007432cu>>(type);
}

void JumpTackle::leave_() {
    detail::vcallAt<void>(this, 0xc, 0x10c);
    botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x28));
}

bool JumpTackle::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u8 val_2 = detail::readField<u8>(this, 0x58);
    if (val_2 == 0) {
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mIsFinishedAtPreLandFrame_s), 0x0);
        if (val_3 == 0) {
            return ((0u & 0xffu)) != 0;
        } else {
            u32 res_4 = botw::abi::call<u32>(0x029586f0u, detail::ptrOf(mActor));
            if (res_4 != 0) {
                return ((1u & 0xffu)) != 0;
            }
            return ((0u & 0xffu)) != 0;
        }
    } else {
        u32 res_5 = detail::vcallAt<u32>(this, 0xc, 0x114);
        if (res_5 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        u8 val_6 = detail::readField<u8>(detail::ptrOf(mIsFinishedAtPreLandFrame_s), 0x0);
        if (val_6 == 0) {
            return ((0u & 0xffu)) != 0;
        } else {
            u32 res_7 = botw::abi::call<u32>(0x029586f0u, detail::ptrOf(mActor));
            if (res_7 != 0) {
                return ((1u & 0xffu)) != 0;
            }
            return ((0u & 0xffu)) != 0;
        }
    }
}

BOTW_EXPORT(0x022bf694, &JumpTackle::leave_);
BOTW_EXPORT(0x022bf8dc, &JumpTackle::isFinished);
BOTW_EXPORT(0x022bf6d8, &JumpTackle::loadParams_);

BOTW_EXPORT(0x022bf118, &JumpTackle::init_);
BOTW_EXPORT(0x022bfe18, &JumpTackle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
