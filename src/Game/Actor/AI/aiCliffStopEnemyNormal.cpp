// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCliffStopEnemyNormal.h"

namespace uking::ai {

namespace {

template <typename T> T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> T* rawPtr(const botw::gptr<T>& ptr) noexcept { return ptr.get(); }
#endif

struct CliffStopActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const void> mVtable{};
    BOTW_PAD(0xec, 0x2a0);
    gptr<void> mSub38c{};
    BOTW_PAD(0x390, 0x67c);
    be<u32> mFlagsA0c{};
};
BOTW_CHECK_OFFSET(CliffStopActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(CliffStopActorView, mSub38c, 0x38c);
BOTW_CHECK_OFFSET(CliffStopActorView, mFlagsA0c, 0xa0c);

} // namespace

bool CliffStopEnemyNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8a4u, 0x1048b8a0u, 0x100dc6dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dc6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dc6bcu>>(type);
}

bool CliffStopEnemyNormal::init_(sead::Heap* heap) { return true; }

void CliffStopEnemyNormal::leave_() {
    auto* saved_actor = reinterpret_cast<CliffStopActorView*>(rawPtr(mActor));
    *rawPtr(mIsStartResetMimicry_a) = true;
    auto* actor = reinterpret_cast<CliffStopActorView*>(rawPtr(mActor));

    bool clear_flag = false;
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* typeinfo = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *typeinfo = 0x100dc71cu;
    }
    if (actor) {
        const u32 vtbl = actor->mVtable.raw();
        const u32 check_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0cu);
        if (botw::abi::call<u32>(check_fn, actor, typeinfo) != 0u) {
            const u32 query_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x4bcu);
            if (botw::abi::call<u32>(query_fn, actor, 3u) == 0u)
                clear_flag = true;
        }
    }
#endif

    if (clear_flag) {
        actor->mFlagsA0c = static_cast<u32>(actor->mFlagsA0c) & ~0x10000u;
    } else {
        *rawPtr(mIsCliffFreeze_a) = true;
    }

    botw::abi::call<void>(0x0254d1ccu, this);
    botw::abi::call<void>(0x02953114u, rawPtr(mActor), 1u);
    if (void* sub = rawPtr(saved_actor->mSub38c); sub != nullptr)
        botw::abi::call<void>(0x0317be7cu, sub);
    botw::abi::call<void>(0x037988acu, saved_actor, mSub50);
    botw::abi::call<void>(0x037988acu, saved_actor, mSubC4);
}

void CliffStopEnemyNormal::loadParams_() {
    getStaticParam(&mNoticeSoundTime_s, "NoticeSoundTime");
    getStaticParam(&mOffsetHand_s, "OffsetHand");
    getStaticParam(&mOffsetTail_s, "OffsetTail");
    getStaticParam(&mOffsetHandRotBase_s, "OffsetHandRotBase");
    getAITreeVariable(&mMimicryMaterial_a, "MimicryMaterial");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
    getAITreeVariable(&mIsCliffFreeze_a, "IsCliffFreeze");
}

BOTW_EXPORT(0x0254d9c8, &CliffStopEnemyNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0254bfac, &CliffStopEnemyNormal::init_);
BOTW_EXPORT(0x0254d1fc, &CliffStopEnemyNormal::leave_);
BOTW_EXPORT(0x0254d338, &CliffStopEnemyNormal::loadParams_);

} // namespace uking::ai
