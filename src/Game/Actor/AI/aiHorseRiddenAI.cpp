#include "Game/Actor/AI/aiHorseRiddenAI.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct HorseActorView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
    BOTW_PAD(0xec, 0x10);
    be<u32> mFieldFC;
    BOTW_PAD(0x100, 0x2a0);
    gptr<void> mSubObj;
    BOTW_PAD(0x3a4, 0x158);
    gptr<be<u32>> mPtr4FC;
};
BOTW_CHECK_OFFSET(HorseActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(HorseActorView, mFieldFC, 0xfc);
BOTW_CHECK_OFFSET(HorseActorView, mSubObj, 0x3a0);
BOTW_CHECK_OFFSET(HorseActorView, mPtr4FC, 0x4fc);

struct HorseCtrlView {
    be<u32> mFlags00;
    BOTW_PAD(0x4, 0x9);
    u8 mField0D;
    u8 mField0E;
    u8 mField0F;
    BOTW_PAD(0x10, 0xac);
    be<s32> mFieldBC;
    BOTW_PAD(0xc0, 0x3c);
    be<u32> mVtableFC;
    be<u32> mSub100;
    be<s32> mState104;
    be<u32> mFlags108;
    BOTW_PAD(0x10c, 0x18);
    be<u32> mVtable124;
};
BOTW_CHECK_OFFSET(HorseCtrlView, mFlags00, 0x00);
BOTW_CHECK_OFFSET(HorseCtrlView, mField0D, 0x0d);
BOTW_CHECK_OFFSET(HorseCtrlView, mField0F, 0x0f);
BOTW_CHECK_OFFSET(HorseCtrlView, mFieldBC, 0xbc);
BOTW_CHECK_OFFSET(HorseCtrlView, mVtableFC, 0xfc);
BOTW_CHECK_OFFSET(HorseCtrlView, mSub100, 0x100);
BOTW_CHECK_OFFSET(HorseCtrlView, mState104, 0x104);
BOTW_CHECK_OFFSET(HorseCtrlView, mFlags108, 0x108);
BOTW_CHECK_OFFSET(HorseCtrlView, mVtable124, 0x124);

struct HorseMgrView {
    BOTW_PAD(0x0, 0x13c);
    u8 mField13C;
    BOTW_PAD(0x13d, 0x3);
    be<u32> mField140;
};
BOTW_CHECK_OFFSET(HorseMgrView, mField13C, 0x13c);
BOTW_CHECK_OFFSET(HorseMgrView, mField140, 0x140);

struct HorseInlineParamPackStorage {
    u8 params[32 * 52]{};
    be<s32> count{};
};
BOTW_CHECK_SIZE(HorseInlineParamPackStorage, 0x684);

bool isSafeStringEqual(const sead::SafeString& child_name, const char* guest_name) {
    botw::GuestLocal<sead::SafeString> target_name(guest_name);
    return child_name.isEqual(*target_name);
}

void finishHorseSubState(HorseCtrlView* ctrl) {
    virtualCallThis<void>(ctrl, 0x124u, 15u, &ctrl->mSub100);
    ctrl->mState104 = 0;
}

} // namespace

void HorseRiddenAI::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags = 0u;
    auto* const actor = reinterpret_cast<HorseActorView*>(rawPtr(mActor));
    auto* const ctrl = virtualCall<HorseCtrlView*>(actor, 0xe8u, 130u);
    if (ctrl == nullptr) {
        setFailed();
        return;
    }

    if (virtualCall<s32>(ctrl, 0xfcu, 43u) == 0) {
        ctrl->mFlags00 = static_cast<u32>(ctrl->mFlags00) & ~0x200u;
    } else {
        ctrl->mFlags00 = static_cast<u32>(ctrl->mFlags00) | 0x200u;
    }

    if (void* const sub = rawPtr(actor->mSubObj); sub != nullptr) {
        const u32 state = static_cast<u32>(ctrl->mSub100) & 0xffu;
        if (state == 1u) {
            botw::GuestLocal<be<s32>> v(39);
            botw::abi::call<void>(0x034c0d48u, sub, v.ptr());
        } else if (state == 2u) {
            botw::GuestLocal<be<s32>> v(40);
            botw::abi::call<void>(0x034c0d48u, sub, v.ptr());
        }
    }
    botw::abi::call<void>(0x0331e314u, &ctrl->mSub100);

    const u32 state = static_cast<u32>(ctrl->mSub100) & 0xffu;
    if (state == 0u) {
        setFailed();
    } else if (state == 1u) {
        if ((static_cast<u32>(ctrl->mFlags108) & 1u) != 0u) {
            if ((static_cast<u32>(ctrl->mSub100) & 0x400u) != 0u)
                finishHorseSubState(ctrl);
            aiChangeChildRaw(this, rodataStr<0x102aa508u>(""));
        } else if ((static_cast<u32>(ctrl->mSub100) & 0x400u) == 0u) {
            if (void* const reg = botw::global_at<gptr<void>, 0x1046d780u>(); reg != nullptr)
                botw::abi::call<void>(0x03317400u, reg, rawPtr(mActor));
            mFlags = static_cast<u8>(mFlags | 2u);
            aiChangeChildRaw(this, rodataStr<0x102aa500u>(""));
        } else {
            if ((static_cast<u32>(ctrl->mFlags00) & 0x800u) == 0u) {
                if (void* const reg = botw::global_at<gptr<void>, 0x1046d780u>(); reg != nullptr)
                    botw::abi::call<void>(0x03317400u, reg, rawPtr(mActor));
            }
            aiChangeChildRaw(this, rodataStr<0x102aa518u>(""));
        }
    } else if (state == 2u) {
        botw::GuestLocal<HorseInlineParamPackStorage> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x032da2dcu);
        pack->count = 0;
        botw::GuestLocal<sead::SafeString> param_key(rodataStr<0x102aa524u>(""));
        botw::abi::call<void>(0x030ec860u, pack.ptr(), 0u, param_key.ptr(), -1);
        aiChangeChildRaw(this, rodataStr<0x102aa530u>(""),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        mFlags = static_cast<u8>(mFlags | 2u);
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x032da378u, 0u, 0u);
    } else if (state == 3u) {
        aiChangeChildRaw(this, rodataStr<0x102aa540u>(""));
        mFlags = static_cast<u8>(mFlags | 2u);
    }

    if ((static_cast<u32>(ctrl->mSub100) & 0xffu) == 1u) {
        if (auto* const mgr = botw::abi::call<HorseMgrView*>(0x03519aa8u); mgr != nullptr)
            mgr->mField13C = 1u;
    }
}

void HorseRiddenAI::calc_() {
    auto* const actor = reinterpret_cast<HorseActorView*>(rawPtr(mActor));
    auto* const ctrl = virtualCall<HorseCtrlView*>(actor, 0xe8u, 130u);
    if (ctrl == nullptr || (static_cast<u32>(ctrl->mSub100) & 0xffu) == 0u) {
        aiSetFailed(this);
        return;
    }

    if ((static_cast<u32>(ctrl->mSub100) & 0xffu) == 1u) {
        if (auto* const mgr = botw::abi::call<HorseMgrView*>(0x03519aa8u); mgr != nullptr) {
            u32 val = static_cast<u32>(ctrl->mField0F);
            if (val == 0u)
                val = static_cast<u32>(ctrl->mField0D);
            mgr->mField140 = val;
        }
    }

    if (aiIsCurrentChildRaw(this,
                            rodataStr<0x102aa55cu>(
                                "\xe8\x90\xbd\xe9\xa6\xac\xe3\x81\x95\xe3\x81\x9b\xe3\x82\x8b"))) {
        auto* const cur_actor = reinterpret_cast<HorseActorView*>(rawPtr(mActor));
        const bool bit3 = (static_cast<u32>(ctrl->mFlags108) & 0x8u) != 0u;
        const bool bit3_or_5 = (static_cast<u32>(ctrl->mFlags108) & 0x28u) != 0u;
        const auto flag4fc = [&]() {
            const auto* const p4fc = rawPtr(cur_actor->mPtr4FC);
            return p4fc != nullptr && ((static_cast<u32>(*p4fc) >> 17) & 1u) != 0u;
        };
        if (static_cast<u32>(cur_actor->mFieldFC) != 0u || flag4fc() || bit3 || bit3_or_5) {
            botw::abi::call<void>(0x0330beacu, cur_actor, (mFlags & 1u) == 0u ? 1u : 0u,
                                  bit3 ? 1u : 0u, bit3_or_5 ? 1u : 0u);
            mFlags = static_cast<u8>(mFlags | 1u);
            return;
        }
        if ((mFlags & 1u) != 0u)
            aiChangeChildRaw(this,
                             rodataStr<0x102aa55cu>(
                                 "\xe8\x90\xbd\xe9\xa6\xac\xe3\x81\x95\xe3\x81\x9b\xe3\x82\x8b"));
        mFlags = static_cast<u8>(mFlags & ~1u);
    }

    const auto* const child = vcallGetCurrentChild();
    if (aiIsChildFinished(child)) {
        botw::GuestLocal<sead::SafeString> child_name(
            botw::abi::call<const char*>(0x030ea5e4u, child));
        if (isSafeStringEqual(*child_name,
                              rodataStr<0x102aa56cu>("\xe6\x9a\xb4\xe3\x82\x8c\xe3\x82\x8b"))) {
            virtualCall<void>(ctrl, 0xfcu, 23u);
            ctrl->mSub100 = static_cast<u32>(ctrl->mSub100) & ~0x400u;
            if ((static_cast<u32>(ctrl->mFlags00) & 0x800u) != 0u)
                botw::abi::call<void>(0x03308924u, ctrl);
            if (botw::abi::call<s32>(0x0331e3d0u, &ctrl->mSub100) == 9)
                virtualCall<void>(ctrl, 0xfcu, 28u,
                                  static_cast<f32>(botw::global_at<be<f32>, 0x102aa550u>()));
            if (void* const reg = botw::global_at<gptr<void>, 0x1046d780u>(); reg != nullptr)
                botw::abi::call<void>(0x03317400u, reg, rawPtr(mActor));
            mFlags = static_cast<u8>(mFlags | 2u);
            aiChangeChildRaw(this, rodataStr<0x102aa554u>("\xe5\xbe\x93\xe3\x81\x86"));
        } else if (isSafeStringEqual(
                       *child_name,
                       rodataStr<0x102aa55cu>(
                           "\xe8\x90\xbd\xe9\xa6\xac\xe3\x81\x95\xe3\x81\x9b\xe3\x82\x8b"))) {
            botw::GuestLocal<be<u32>> zero(0u);
            virtualCall<void>(ctrl, 0xfcu, 21u, zero.ptr());
            aiSetFinished(this);
        } else {
            botw::abi::call<void>(kAiChangeChildByName, this,
                                  botw::abi::call<const char*>(0x030ea5e4u, child), nullptr);
        }
        return;
    }

    if (aiIsChildFailed(child)) {
        botw::GuestLocal<sead::SafeString> child_name(
            botw::abi::call<const char*>(0x030ea5e4u, child));
        if (isSafeStringEqual(*child_name,
                              rodataStr<0x102aa56cu>("\xe6\x9a\xb4\xe3\x82\x8c\xe3\x82\x8b"))) {
            if ((mFlags & 2u) == 0u)
                finishHorseSubState(ctrl);
        } else if (isSafeStringEqual(*child_name,
                                     rodataStr<0x102aa554u>("\xe5\xbe\x93\xe3\x81\x86"))) {
            if ((static_cast<u32>(ctrl->mSub100) & 0x400u) != 0u) {
                aiChangeChildRaw(this,
                                 rodataStr<0x102aa56cu>("\xe6\x9a\xb4\xe3\x82\x8c\xe3\x82\x8b"));
                return;
            }
        } else {
            botw::GuestLocal<be<u32>> zero(0u);
            virtualCall<void>(ctrl, 0xfcu, 21u, zero.ptr());
            aiSetFinished(this);
            return;
        }
        aiChangeChildRaw(this, rodataStr<0x102aa55cu>(
                                   "\xe8\x90\xbd\xe9\xa6\xac\xe3\x81\x95\xe3\x81\x9b\xe3\x82\x8b"));
        return;
    }

    if (aiIsChildChangeable(child) && (static_cast<u32>(ctrl->mFlags108) & 1u) != 0u) {
        if (aiIsCurrentChildRaw(this,
                                rodataStr<0x102aa56cu>("\xe6\x9a\xb4\xe3\x82\x8c\xe3\x82\x8b")) &&
            (mFlags & 2u) == 0u)
            finishHorseSubState(ctrl);
        aiChangeChildRaw(this, rodataStr<0x102aa55cu>(
                                   "\xe8\x90\xbd\xe9\xa6\xac\xe3\x81\x95\xe3\x81\x9b\xe3\x82\x8b"));
    }
}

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
        botw::abi::call<void>(subFn, &ctrl->mSub100);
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
    botw::abi::call<void>(0x0331e264u, &ctrl->mSub100);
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

BOTW_EXPORT(0x032d9714, &HorseRiddenAI::enter_);
BOTW_EXPORT(0x032d9ab4, &HorseRiddenAI::calc_);
BOTW_EXPORT(0x032da18c, &HorseRiddenAI::leave_);
BOTW_EXPORT(0x032da434, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032da470, &aiPostLeave);
BOTW_EXPORT(0x032da47c, &HorseRiddenAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032da538, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
