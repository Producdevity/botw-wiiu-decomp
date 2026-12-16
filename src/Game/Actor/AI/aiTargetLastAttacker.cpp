#include "Game/Actor/AI/aiTargetLastAttacker.h"
#include "Game/Actor/AI/aiGuest.h"
#include <cstring>

namespace uking::ai {

namespace {

using EnemyActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10166f7cu>;

struct TargetParamPackBuf {
    u8 mEntries[32 * 52]{};
    be<u32> mCount{};
};
BOTW_CHECK_SIZE(TargetParamPackBuf, 0x684);

struct TargetChildNodeView {
    BOTW_PAD(0x00, 0x04);
    u8 mSub4[0x07]{};
    u8 mFlags0B{};
};
BOTW_CHECK_OFFSET(TargetChildNodeView, mSub4, 0x04);
BOTW_CHECK_OFFSET(TargetChildNodeView, mFlags0B, 0x0b);

struct TargetMemberFnPtr {
    be<s16> mDelta{};
    be<s16> mIndex{};
    be<u32> mAddr{};
};
BOTW_CHECK_SIZE(TargetMemberFnPtr, 0x08);

void propagateActorLink(TargetChildNodeView* node, void* link_ptr) {
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x10166fa0u>("TargetActor"));
    TargetMemberFnPtr fn{};
    fn.mDelta = 0;
    fn.mIndex = -1;
    fn.mAddr = 0x030ec3d8u;

    do {
        if ((node->mFlags0B & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23);
            for (s32 i = 0; i < count; ++i) {
                void* sub = virtualCall<void*>(node, 0x0cu, 29, i);
                botw::GuestLocal<TargetMemberFnPtr> fn_copy;
                *fn_copy = fn;
                botw::abi::call<void>(0x02925640u, sub, link_ptr, key.ptr(), fn_copy.ptr());
            }
            break;
        }
        botw::abi::call<void>(0x030ec3d8u, node->mSub4, link_ptr, key.ptr());
        if ((node->mFlags0B & 0x10u) == 0u)
            break;
        node = virtualCall<TargetChildNodeView*>(node, 0x0cu, 25);
    } while (node != nullptr);
}

} // namespace

void TargetLastAttacker::calc_() {
    u8 flag = 0u;
    std::memcpy(&flag, rawPtr(mFlag20), 1);
    if (flag != 0u)
        return;

    botw::GuestLocal<TargetParamPackBuf> pack;
    botw::abi::call<void>(0x0420cbd8u, pack->mEntries, 32u, 52u, 0x029254e8u);
    pack->mCount = 0u;

    if (auto* enemy =
            reinterpret_cast<u8*>(dynamicCast<EnemyActorTypeNode>(rawPtr(mActor), 0xe8u))) {
        auto* child = vcallSelf<TargetChildNodeView*, 0xd4u>(this);
        propagateActorLink(child, enemy + 0x998u);
    } else {
        auto* child = vcallSelf<TargetChildNodeView*, 0xd4u>(this);
        void* fallback_link = botw::abi::call<void*>(0x037b4dd0u);
        propagateActorLink(child, fallback_link);
    }

    botw::abi::call<void>(0x0420cd64u, pack->mEntries, 32u, 52u, 0x02925584u, 0u, 0u);
}

bool TargetLastAttacker::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dedcu, 0x1048dee0u, 0x10166f3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10166f2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10166f1cu>>(type);
}

BOTW_EXPORT(0x02924d20, (&constructAiZero<TargetLastAttacker, kAiCtor, 0x10166fccu>));
BOTW_EXPORT(0x02924d8c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02924f5c, &TargetLastAttacker::calc_);
BOTW_EXPORT(0x0292578c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029257c8, &aiPostLeave);
BOTW_EXPORT(0x029257d4, &TargetLastAttacker::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
