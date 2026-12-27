#include "Game/Actor/AI/aiEnemyRangeKeepSwimMove.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"
#include "botw/globals.h"

namespace uking::ai {

namespace {

bool isCurrentChildGuest(const ksys::act::ai::Ai* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

template <u32 SetDynAddr, u32 SetterEntryAddr>
void setChildDynamicParam(const ksys::act::ai::ActionBase* child, void* value, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = SetterEntryAddr;
    child->setDynamicParamImpl<SetDynAddr>(value, key.ptr(), pmf.ptr());
}

} // namespace

void EnemyRangeKeepSwimMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u32 randVal =
        botw::abi::call<u32>(0x030c499cu, rawPtr(botw::global_at<gptr<void>, 0x1046c948u>()));
    const f32 baseTimer =
        static_cast<f32>(static_cast<s32>(((static_cast<u64>(randVal) * 12u) >> 32) + 8u));
    mTimer4C = baseTimer;
    mTimerMax50 = baseTimer;
    mTimerStep54 = -1.0f;

    if (botw::abi::call<s32>(0x025dc62cu, this) != 0) {
        botw::abi::call<void>(0x025dc758u, this);
    } else if (botw::abi::call<s32>(0x025dc808u, this) != 0 &&
               botw::abi::call<s32>(0x025dc934u, this) == 0) {
        botw::abi::call<void>(0x025dcbd8u, this);
    } else if (const u32 dir = botw::abi::call<u32>(0x025dbfc4u, this); dir != 0u) {
        botw::abi::call<void>(0x025dcc88u, this, dir);
    } else {
        botw::abi::call<void>(0x025dcd70u, this);
    }

    const f32 subTimer = static_cast<f32>(static_cast<s32>(*mInterval_s));
    mSubTimer58 = subTimer;
    mSubTimerMax5C = subTimer;
    mSubTimerStep60 = -1.0f;
}

void EnemyRangeKeepSwimMove::calc_() {
    botw::abi::call<void>(0x037924b4u, &mSubTimer58);
    botw::abi::call<void>(0x025dd120u, this);

    const f32 min_time = uking::action::detail::readGlobal<f32>(0x100f0134u);
    if (!(static_cast<f32>(mTimer4C) > min_time)) {
        aiSetFailed(this);
        return;
    }

    auto* target_child = vcallGetCurrentChild();
    void* target_pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
    setChildDynamicParam<0x025ddde8u, 0x025ddadcu>(target_child, target_pos, 0x100f01d0u);

    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (isCurrentChildGuest(this, 0x100f01e8u)) {
            if (aiIsChildFailed(vcallGetCurrentChild())) {
                aiSetFailed(this);
                return;
            }
            botw::abi::call<void>(0x025dd1d4u, this);
            if (!(static_cast<f32>(mSwimTimer40) > min_time)) {
                botw::abi::call<void>(0x025dcbd8u, this);
                return;
            }
            if (const u32 dir = botw::abi::call<u32>(0x025dbfc4u, this); dir != 0u) {
                botw::abi::call<void>(0x025dcc88u, this, dir);
                return;
            }
            botw::abi::call<void>(0x025dcd70u, this);
            return;
        }
        if (isCurrentChildGuest(this, 0x100f01f8u) &&
            botw::abi::call<s32>(0x025dc62cu, this) != 0) {
            botw::abi::call<void>(0x025dc758u, this);
            return;
        }
        botw::abi::call<void>(0x025dcd70u, this);
        return;
    }

    bool changeable = false;
    if (isCurrentChildGuest(this, 0x100f020cu)) {
        botw::abi::call<void>(0x025dd1d4u, this);
        changeable = aiIsChildChangeable(vcallGetCurrentChild());
    } else if (isCurrentChildGuest(this, 0x100f01e8u)) {
        botw::abi::call<void>(0x025dd120u, this);
        botw::abi::call<void>(0x025dd1d4u, this);
        changeable = aiIsChildChangeable(vcallGetCurrentChild());
    } else {
        if (isCurrentChildGuest(this, 0x100f01dcu)) {
            auto* dir_child = vcallGetCurrentChild();
            botw::GuestLocal<be<u32>> dir_val(botw::abi::call<u32>(0x025dbfc4u, this));
            setChildDynamicParam<0x025ddc9cu, 0x025dda88u>(dir_child, dir_val.ptr(), 0x100f01c8u);
        }
        changeable = aiIsChildChangeable(vcallGetCurrentChild());
    }

    if (!changeable)
        return;

    if (static_cast<s32>(*mInterval_s) >= 0 && !(static_cast<f32>(mSubTimer58) > min_time))
        aiSetFinished(this);

    if (isCurrentChildGuest(this, 0x100f020cu)) {
        if (botw::abi::call<s32>(0x025dc62cu, this) != 0) {
            botw::abi::call<void>(0x025dc758u, this);
            return;
        }
        if (!(static_cast<f32>(mSwimTimer40) > min_time)) {
            botw::abi::call<void>(0x025dcbd8u, this);
            return;
        }
        if (const u32 dir = botw::abi::call<u32>(0x025dbfc4u, this); dir != 0u) {
            botw::abi::call<void>(0x025dcc88u, this, dir);
            return;
        }
        return;
    }

    if (isCurrentChildGuest(this, 0x100f01e8u)) {
        if (!(static_cast<f32>(mTimer4C) > min_time))
            aiSetFailed(this);
        return;
    }

    if (isCurrentChildGuest(this, 0x100f01dcu)) {
        if (botw::abi::call<u32>(0x025dbfc4u, this) == 0u)
            botw::abi::call<void>(0x025dcd70u, this);
    }
}

bool EnemyRangeKeepSwimMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bdf0u, 0x1048bdecu, 0x100f0114u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f0104u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f00f4u>>(type);
}

BOTW_EXPORT(0x025dce20, &EnemyRangeKeepSwimMove::enter_);
BOTW_EXPORT(0x025dd298, &EnemyRangeKeepSwimMove::calc_);
BOTW_EXPORT(0x025ddf34, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025ddf70, &aiPostLeave);
BOTW_EXPORT(0x025ddf7c, &EnemyRangeKeepSwimMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025de038, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
