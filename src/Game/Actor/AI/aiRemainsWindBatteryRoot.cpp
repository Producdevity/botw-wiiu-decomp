#include "Game/Actor/AI/aiRemainsWindBatteryRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace {

struct BatterySub4fcView {
    be<u32> mFlags{};
};

struct BatteryActorView {
    BOTW_PAD(0x00, 0xfc);
    be<u32> mFieldFc{};
    BOTW_PAD(0x100, 0x394 - 0x100);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x4fc - 0x398);
    gptr<BatterySub4fcView> mSub4fc{};
};
BOTW_CHECK_OFFSET(BatteryActorView, mFieldFc, 0xfc);
BOTW_CHECK_OFFSET(BatteryActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(BatteryActorView, mSub4fc, 0x4fc);

template <u32 Addr> bool isCurrentChildAddr(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<sead::SafeString> key(rodataStr<Addr>(""));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

} // namespace

void RemainsWindBatteryRoot::calc_() {
    botw::abi::call<void>(0x0286ea24u, this);
    botw::abi::call<void>(0x0286f004u, this);

    auto* actor = reinterpret_cast<BatteryActorView*>(rawPtr(mActor));
    bool needs_halt = false;
    if (static_cast<u32>(actor->mFieldFc) != 0u) {
        needs_halt = true;
    } else if (auto* sub4fc = rawPtr(actor->mSub4fc);
               sub4fc != nullptr && (static_cast<u32>(sub4fc->mFlags) & 0x00020000u) != 0u) {
        needs_halt = true;
    }
    if (needs_halt) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1014a2a0u>(""));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u) {
            botw::GuestLocal<sead::SafeString> as_name(rodataStr<0x1014a2b0u>(""));
            const f32 blend = uking::action::detail::readGlobal<f32>(0x1014a200u);
            botw::abi::call<void>(0x0370dcf8u, rawPtr(actor->mSub394), as_name.ptr(), 0u, 1u, 1u,
                                  blend, blend);
            botw::abi::call<void>(0x0286e3c4u, this);
        }
        return;
    }

    void* sub = botw::abi::call<void*>(0x02b62bc8u, actor);
    ksys::act::ai::ActionBase* child = nullptr;
    if (sub == nullptr) {
        child = vcallGetCurrentChild();
    } else {
        const u32 val = uking::action::detail::vcallAt<u32>(sub, 0x1c, 0x24);
        botw::abi::call<void>(0x0286fad4u, this, val);

        bool neither_300_2c0 = false;
        if (!isCurrentChildAddr<0x1014a300u>(this)) {
            if (!isCurrentChildAddr<0x1014a2c0u>(this))
                neither_300_2c0 = true;
        }
        if (neither_300_2c0 && botw::abi::call<u32>(0x0294bb94u, rawPtr(mActor)) != 0u) {
            bool reset_child = true;
            if (!isCurrentChildAddr<0x1014a2a0u>(this)) {
                if (!isCurrentChildAddr<0x1014a2d0u>(this)) {
                    if (!isCurrentChildAddr<0x1014a2dcu>(this))
                        reset_child = false;
                }
            }
            if (!reset_child) {
                const auto* count_ptr =
                    uking::action::detail::vcallAt<const be<s32>*>(actor, 0xe8, 0x2bc);
                if (count_ptr != nullptr && static_cast<s32>(*count_ptr) < 1) {
                    reset_child = true;
                } else {
                    const u32 st = uking::action::detail::vcallAt<u32>(sub, 0x1c, 0x44);
                    if (botw::abi::call<u32>(0x02b72674u, st) != 0u &&
                        uking::action::detail::vcallAt<u32>(sub, 0x1c, 0x44) != 0x14u) {
                        reset_child = true;
                    }
                }
            }
            if (reset_child) {
                mFlag28 = 0u;
                botw::abi::call<void>(kAiChangeChildByName, this, rodataStr<0x1014a300u>(""),
                                      nullptr);
                return;
            }
        }
        child = vcallGetCurrentChild();
    }

    if (child != nullptr) {
        ksys::act::ai::ActionBase* cur = vcallGetCurrentChild();
        if (aiIsChildFinished(cur) || aiIsChildFailed(cur)) {
            if (!isCurrentChildAddr<0x1014a2c0u>(this)) {
                if (isCurrentChildAddr<0x1014a300u>(this)) {
                    botw::abi::call<void>(0x0286fc2cu, this);
                    return;
                }
                bool is_chase = true;
                if (!isCurrentChildAddr<0x1014a2a8u>(this)) {
                    if (!isCurrentChildAddr<0x1014a314u>(this))
                        is_chase = false;
                }
                if (is_chase) {
                    if (mFlag29 != 0u) {
                        botw::abi::call<void>(0x0286fc74u, this);
                        return;
                    }
                } else if (isCurrentChildAddr<0x1014a2a0u>(this)) {
                    botw::abi::call<void>(0x0286fd30u, this);
                    return;
                }
            }
            botw::abi::call<void>(0x0286e3c4u, this);
            return;
        }
    }

    if (!isCurrentChildAddr<0x1014a2a8u>(this)) {
        bool is_watch = true;
        if (!isCurrentChildAddr<0x1014a2a0u>(this)) {
            if (!isCurrentChildAddr<0x1014a2dcu>(this))
                is_watch = false;
        }
        if (!is_watch) {
            if (!isCurrentChildAddr<0x1014a2f4u>(this))
                return;
        }
        if (mFlag29 != 0u)
            botw::abi::call<void>(0x0286fd84u, this);
        return;
    }

    if (mFlag29 == 0u) {
        botw::abi::call<void>(0x0286e3c4u, this);
        return;
    }

    ksys::act::ai::ActionBase* target = vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> target_pos_key(rodataStr<0x1014a2e8u>(""));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf{};
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = 0x02870468u;
    while (true) {
        if (target->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 num_children = target->vcallGetNumChildren();
            for (s32 i = 0; i < num_children; ++i) {
                ksys::act::ai::ActionBase* child_i = target->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(*pmf);
                botw::abi::call<void>(0x02870628u, child_i, &mTargetPos, target_pos_key.ptr(),
                                      pmf_copy.ptr());
            }
            return;
        }
        botw::abi::call<void>(0x02870468u, &target->mParams, &mTargetPos, target_pos_key.ptr());
        if (target->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
            return;
        target = target->vcallGetCurrentChild();
        if (target == nullptr)
            return;
    }
}

bool RemainsWindBatteryRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7a4u, 0x1048d7a0u, 0x1014a198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014a188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014a178u>>(type);
}

BOTW_EXPORT(0x0286fdcc, &RemainsWindBatteryRoot::calc_);
BOTW_EXPORT(0x02870774, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028707b0, &aiPostLeave);
BOTW_EXPORT(0x02870834, &RemainsWindBatteryRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
