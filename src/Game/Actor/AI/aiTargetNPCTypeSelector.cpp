#include "Game/Actor/AI/aiTargetNPCTypeSelector.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct SelectorParamPackBuf {
    u8 mEntries[32 * 52]{};
    be<u32> mCount{};
};
BOTW_CHECK_SIZE(SelectorParamPackBuf, 0x684);

struct SelectorChildNodeView {
    BOTW_PAD(0x00, 0x04);
    u8 mSub4[0x07]{};
    u8 mFlags0B{};
};
BOTW_CHECK_OFFSET(SelectorChildNodeView, mSub4, 0x04);
BOTW_CHECK_OFFSET(SelectorChildNodeView, mFlags0B, 0x0b);

struct SelectorMemberFnPtr {
    be<s16> mDelta{};
    be<s16> mIndex{};
    be<u32> mAddr{};
};
BOTW_CHECK_SIZE(SelectorMemberFnPtr, 0x08);

} // namespace

void TargetNPCTypeSelector::calc_() {
    auto* cur_child = vcallSelf<void*, 0xd4u>(this);
    if (virtualCall<u32>(cur_child, 0x0cu, 5) != 0u) {
        botw::GuestLocal<sead::SafeString> fighter_key(rodataStr<0x101678a0u>("戦士"));
        const u32 is_fighter = botw::abi::call<u32>(0x037b82e8u, this, fighter_key.ptr());
        void* target = botw::abi::call<void*>(0x0294e3b8u, rawPtr(mActor));
        const bool target_is_fighter =
            (target != nullptr) && (botw::abi::call<u32>(0x02b71914u, target) != 0u);

        if (is_fighter != 0u) {
            if (!target_is_fighter) {
                botw::GuestLocal<SelectorParamPackBuf> pack;
                botw::abi::call<void>(0x0420cbd8u, pack->mEntries, 32u, 52u, 0x02927c38u);
                pack->mCount = 0u;
                void* pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
                botw::GuestLocal<sead::SafeString> pos_key(rodataStr<0x101678b0u>("TargetPos"));
                botw::abi::call<void>(0x030ec7dcu, pack.ptr(), pos, pos_key.ptr(), -1);
                aiChangeChildRaw(this, rodataStr<0x101678a8u>("一般"),
                                 reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
                botw::abi::call<void>(0x0420cd64u, pack->mEntries, 32u, 52u, 0x02927cd4u, 0u, 0u);
            }
        } else if (target_is_fighter) {
            botw::GuestLocal<SelectorParamPackBuf> pack;
            botw::abi::call<void>(0x0420cbd8u, pack->mEntries, 32u, 52u, 0x02927c38u);
            pack->mCount = 0u;
            void* pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
            botw::GuestLocal<sead::SafeString> pos_key(rodataStr<0x101678b0u>("TargetPos"));
            botw::abi::call<void>(0x030ec7dcu, pack.ptr(), pos, pos_key.ptr(), -1);
            aiChangeChildRaw(this, rodataStr<0x101678a0u>("戦士"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
            botw::abi::call<void>(0x0420cd64u, pack->mEntries, 32u, 52u, 0x02927cd4u, 0u, 0u);
        }
    }

    auto* node = vcallSelf<SelectorChildNodeView*, 0xd4u>(this);
    void* pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
    botw::GuestLocal<sead::SafeString> pos_key(rodataStr<0x101678b0u>("TargetPos"));
    SelectorMemberFnPtr fn{};
    fn.mDelta = 0;
    fn.mIndex = -1;
    fn.mAddr = 0x02927bd0u;

    do {
        if ((node->mFlags0B & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23);
            for (s32 i = 0; i < count; ++i) {
                void* sub = virtualCall<void*>(node, 0x0cu, 29, i);
                botw::GuestLocal<SelectorMemberFnPtr> fn_copy;
                *fn_copy = fn;
                botw::abi::call<void>(0x02927d78u, sub, pos, pos_key.ptr(), fn_copy.ptr());
            }
            break;
        }
        botw::abi::call<void>(0x02927bd0u, node->mSub4, pos, pos_key.ptr());
        if ((node->mFlags0B & 0x10u) == 0u)
            break;
        node = virtualCall<SelectorChildNodeView*>(node, 0x0cu, 25);
    } while (node != nullptr);
}

bool TargetNPCTypeSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df0cu, 0x1048df10u, 0x10167874u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10167864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10167854u>>(type);
}

bool TargetNPCTypeSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetNPCTypeSelector::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetNPCTypeSelector::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x029276d4, (&constructAiZero<TargetNPCTypeSelector, kAiCtor, 0x101678c4u>));
BOTW_EXPORT(0x02927738, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029278a8, &TargetNPCTypeSelector::calc_);
BOTW_EXPORT(0x02927ec4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02927f00, &aiPostLeave);
BOTW_EXPORT(0x02927f0c, &TargetNPCTypeSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02927fc8, &TargetNPCTypeSelector::isFinished);
BOTW_EXPORT(0x02928004, &TargetNPCTypeSelector::isFailed);
BOTW_EXPORT(0x02928040, &TargetNPCTypeSelector::isChangeable);

} // namespace uking::ai
