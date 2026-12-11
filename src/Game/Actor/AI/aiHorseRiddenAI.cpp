#include "Game/Actor/AI/aiHorseRiddenAI.h"

namespace uking::ai {

namespace {

struct HorseActorView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
    BOTW_PAD(0xec, 0x2b4);
    gptr<void> mSubObj;
};
BOTW_CHECK_OFFSET(HorseActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(HorseActorView, mSubObj, 0x3a0);

struct HorseCtrlView {
    BOTW_PAD(0x0, 0xbc);
    be<s32> mFieldBC;
    BOTW_PAD(0xc0, 0x3c);
    be<u32> mVtableFC;
    u8 mSub100[0x4];
    be<s32> mState104;
    BOTW_PAD(0x108, 0x1c);
    be<u32> mVtable124;
};
BOTW_CHECK_OFFSET(HorseCtrlView, mFieldBC, 0xbc);
BOTW_CHECK_OFFSET(HorseCtrlView, mVtableFC, 0xfc);
BOTW_CHECK_OFFSET(HorseCtrlView, mSub100, 0x100);
BOTW_CHECK_OFFSET(HorseCtrlView, mState104, 0x104);
BOTW_CHECK_OFFSET(HorseCtrlView, mVtable124, 0x124);

struct HorseMgrView {
    BOTW_PAD(0x0, 0x13c);
    u8 mField13C;
    BOTW_PAD(0x13d, 0x3);
    be<s32> mField140;
};
BOTW_CHECK_OFFSET(HorseMgrView, mField13C, 0x13c);
BOTW_CHECK_OFFSET(HorseMgrView, mField140, 0x140);

} // namespace

void HorseRiddenAI::leave_() {
    auto* actor = reinterpret_cast<HorseActorView*>(static_cast<ksys::act::Actor*>(mActor));
    if (void* sub = actor->mSubObj; sub != nullptr) {
        botw::GuestLocal<be<s32>> v1;
        *v1 = 39;
        botw::abi::call<void>(0x034c0df0u, sub, v1.ptr());
        botw::GuestLocal<be<s32>> v2;
        *v2 = 40;
        botw::abi::call<void>(0x034c0df0u, sub, v2.ptr());
    }
#if BOTW_GUEST_LAYOUT
    actor = reinterpret_cast<HorseActorView*>(static_cast<ksys::act::Actor*>(mActor));
    const u32 getCtrlFn = *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0x41cu);
    auto* ctrl = botw::abi::call<HorseCtrlView*>(getCtrlFn, actor);
    if (ctrl == nullptr)
        return;

    if ((mFlags & 0x2u) == 0u) {
        const u32 subFn = *botw::guest_to_host<be<u32>>(static_cast<u32>(ctrl->mVtable124) + 0x84u);
        botw::abi::call<void>(subFn, ctrl->mSub100);
        ctrl->mState104 = 0;
    }

    if (static_cast<s32>(ctrl->mState104) == 1) {
        if (auto* mgr = botw::abi::call<HorseMgrView*>(0x03519aa8u); mgr != nullptr) {
            mgr->mField140 = 0;
            mgr->mField13C = 0u;
        }
    }

    botw::GuestLocal<be<s32>> zero;
    *zero = 0;
    const u32 fnB4 = *botw::guest_to_host<be<u32>>(static_cast<u32>(ctrl->mVtableFC) + 0xb4u);
    botw::abi::call<void>(fnB4, ctrl, zero.ptr());
    botw::abi::call<void>(0x0331e264u, ctrl->mSub100);
    ctrl->mFieldBC = 0;
#endif
}

bool HorseRiddenAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901ccu, 0x10492d78u, 0x102aa4f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aa4e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aa4d0u>>(type);
}

BOTW_EXPORT(0x032da18c, &HorseRiddenAI::leave_);
BOTW_EXPORT(0x032da434, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032da470, &aiPostLeave);
BOTW_EXPORT(0x032da47c, &HorseRiddenAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032da538, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
