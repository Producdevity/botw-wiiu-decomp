// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCliffStopEnemyNormal.h"

#include <bit>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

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

void CliffStopEnemyNormal::calc_() {
    botw::abi::call<void>(0x0254c448u, this);
    botw::abi::call<void>(0x0254c780u, this);

    const f32 zero_threshold = detail::readGlobal<f32>(0x100dc6b8u);
    if (detail::readField<f32>(this, 0x48) > zero_threshold) {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x48),
                              detail::readGlobal<f32>(0x100dc7a4u));
    }

    auto* child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
        botw::abi::call<void>(0x0254bfe4u, this);
        return;
    }

    if (detail::vcallAt<u32>(child, 0x0c, 0x34) == 0u)
        return;

    botw::GuestLocal<sead::SafeString> primary_state(sead::SafeString::fromGuestAddr(0x100dc7bcu));
    if (botw::abi::call<u32>(0x037b82e8u, this, primary_state.ptr()) != 0u) {
        if (botw::abi::call<u32>(0x0254c9f4u, this) != 0u)
            return;

        botw::GuestLocal<sead::Vector3f> sound_pos;
        if (botw::abi::call<u32>(0x0254cb10u, this, sound_pos.ptr()) == 0u) {
            if (!(detail::readField<f32>(this, 0x48) > zero_threshold))
                botw::abi::call<void>(0x0254bfe4u, this);
            return;
        }

        detail::writeField<u32>(this, 0x40, detail::readField<u32>(sound_pos.ptr(), 0x04));
        detail::writeField<u32>(this, 0x44, detail::readField<u32>(sound_pos.ptr(), 0x08));
        detail::writeField<u32>(this, 0x3c, detail::readField<u32>(sound_pos.ptr(), 0x00));

        botw::GuestLocal<sead::SafeString> target_pos_key(
            sead::SafeString::fromGuestAddr(0x100dc7b0u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter_pmf(
            ksys::act::ai::GhsPmf{0, -1, 0x0254d674u});
        child->setDynamicParamImpl<0x0254d834u>(detail::fieldPtr(this, 0x3c), target_pos_key.ptr(),
                                                setter_pmf.ptr());

        const s32 notice_time = static_cast<s32>(*detail::ptrOf(mNoticeSoundTime_s));
        detail::writeField<f32>(this, 0x48, static_cast<f32>(notice_time));
        return;
    }

    botw::GuestLocal<sead::SafeString> secondary_state(
        sead::SafeString::fromGuestAddr(0x100dc7a8u));
    if (botw::abi::call<u32>(0x037b82e8u, this, secondary_state.ptr()) == 0u)
        return;

    if (static_cast<s8>(detail::readField<u8>(this, 0x13c)) == -1) {
        void* actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> actor_pos;
        detail::writeField<u32>(actor_pos.ptr(), 0x00, detail::readField<u32>(actor, 0x204));
        detail::writeField<u32>(actor_pos.ptr(), 0x04, detail::readField<u32>(actor, 0x214));
        detail::writeField<u32>(actor_pos.ptr(), 0x08, detail::readField<u32>(actor, 0x224));

        void* world_mgr = detail::readGlobalPtr(0x1047c318u);
        if (botw::abi::call<u32>(0x037c25f0u, world_mgr, actor_pos.ptr(), 0u) != 0u) {
            void* actor_mtx = detail::ptrOf(mActor);
            const f32 scale = detail::readGlobal<f32>(0x100dc734u);
            const f32 neg_up_x =
                std::bit_cast<f32>(detail::readField<u32>(actor_mtx, 0x1fc) ^ 0x80000000u);
            const f32 neg_up_y =
                std::bit_cast<f32>(detail::readField<u32>(actor_mtx, 0x20c) ^ 0x80000000u);
            const f32 neg_up_z =
                std::bit_cast<f32>(detail::readField<u32>(actor_mtx, 0x21c) ^ 0x80000000u);

            botw::GuestLocal<sead::Vector3f> ray_dir;
            ray_dir->x = neg_up_x * scale;
            ray_dir->y = neg_up_y * scale;
            ray_dir->z = neg_up_z * scale;

            if (botw::abi::call<u32>(0x02952c2cu, detail::fieldPtr(this, 0x4c), actor_mtx,
                                     ray_dir.ptr(), 1u) != 0u) {
                botw::abi::call<void>(0x02953000u, detail::ptrOf(mActor),
                                      detail::readField<u32>(this, 0x4c),
                                      detail::readGlobal<f32>(0x100dc738u));
                *detail::ptrOf(mMimicryMaterial_a) = detail::readField<s32>(this, 0x4c);
                detail::writeField<u8>(this, 0x13c, 0u);
            } else {
                detail::writeField<u8>(this, 0x13c, 1u);
            }
        }
    }

    botw::abi::call<void>(0x02953114u, detail::ptrOf(mActor), 0u);
    if (botw::abi::call<u32>(0x0254c9f4u, this) != 0u)
        return;

    botw::GuestLocal<sead::Vector3f> sound_pos;
    if (botw::abi::call<u32>(0x0254cb10u, this, sound_pos.ptr()) == 0u)
        return;

    detail::writeField<u32>(this, 0x40, detail::readField<u32>(sound_pos.ptr(), 0x04));
    detail::writeField<u32>(this, 0x44, detail::readField<u32>(sound_pos.ptr(), 0x08));
    detail::writeField<u32>(this, 0x3c, detail::readField<u32>(sound_pos.ptr(), 0x00));
    botw::abi::call<void>(0x0254cc08u, this);
}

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
BOTW_EXPORT(0x0254cce0, &CliffStopEnemyNormal::calc_);
BOTW_EXPORT(0x0254d1fc, &CliffStopEnemyNormal::leave_);
BOTW_EXPORT(0x0254d338, &CliffStopEnemyNormal::loadParams_);

} // namespace uking::ai
