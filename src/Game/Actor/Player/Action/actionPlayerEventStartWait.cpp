// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerEventStartWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct EventStartWaitPlayerView {
    BOTW_PAD(0x00, 0xfc);
    be<u32> mFieldFc{};
    BOTW_PAD(0x100, 0x288);
    gptr<void> mSub388{};
    BOTW_PAD(0x38c, 0x08);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x164);
    gptr<be<u32>> mPtr4fc{};
    BOTW_PAD(0x500, 0x398);
    u8 mLock898[0x3c]{};
    be<u32> mFlags8d4{};
    BOTW_PAD(0x8d8, 0x04);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x12a8 - 0x8e8);
    be<u8> mFlag12a8{};
    be<u8> mFlag12a9{};
    BOTW_PAD(0x12aa, 0x16dc - 0x12aa);
    be<u32> mField16dc{};
    BOTW_PAD(0x16e0, 0x1700 - 0x16e0);
    be<u32> mDamageParam{};
    be<u32> mField1704{};
    BOTW_PAD(0x1708, 0x1ae4 - 0x1708);
    be<f32> mSpeed1ae4{};
    be<f32> mSpeed1ae8{};
};
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mFieldFc, 0xfc);
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mSub388, 0x388);
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mPtr4fc, 0x4fc);
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mLock898, 0x898);
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mFlags8d4, 0x8d4);
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mFlag12a8, 0x12a8);
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mField16dc, 0x16dc);
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mDamageParam, 0x1700);
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mField1704, 0x1704);
BOTW_CHECK_OFFSET(EventStartWaitPlayerView, mSpeed1ae4, 0x1ae4);

struct EventStartWaitSubView {
    BOTW_PAD(0x00, 0x278);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(EventStartWaitSubView, mFlags, 0x278);

struct EventStartWaitEnvMgrView {
    BOTW_PAD(0x00, 0x175b0);
    be<u32> mField175b0{};
    BOTW_PAD(0x175b4, 0x1c);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(EventStartWaitEnvMgrView, mField175b0, 0x175b0);
BOTW_CHECK_OFFSET(EventStartWaitEnvMgrView, mFlags, 0x175d0);

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const char* a = detail::ptrOf(lhs->mStringTop);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const char* b = detail::ptrOf(rhs->mStringTop);
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

} // namespace

void PlayerEventStartWait::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
    const u32 flags0 = static_cast<u32>(player->mFlags8dc);
    const u32 had_bit10 = (flags0 >> 10) & 1u;
    const u32 had_bit2 = (flags0 >> 2) & 1u;
    botw::abi::call<void>(0x02c64378u, this, params);

    player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x1u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x204u;
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x40u;

    const f32 zero_f = detail::readGlobal<f32>(0x101ce8c8u);
    player->mSpeed1ae4 = zero_f;
    player->mSpeed1ae8 = zero_f;
    player->mFlag12a8 = 0;
    player->mFlag12a9 = (static_cast<u32>(player->mField16dc) == 18u) ? 1u : 0u;
    mChangeable = 0;

    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr)
        botw::abi::call<void>(0x0344ae90u, body, detail::globalPtr(0x10549dd0u));

    const f32 blend = detail::readGlobal<f32>(0x101ce8ccu);
    if (had_bit2 != 0u) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101ce8d0u),
                              1u, blend);
        player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
        player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x4u;
        if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            body != nullptr) {
            player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
            botw::abi::call<void>(0x0344a830u, body, static_cast<u32>(player->mField1704));
        }
        player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
        void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
        detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 1u);
    } else if (had_bit10 != 0u) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101ce8e8u),
                              1u, blend);
        player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
        player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x400u;
        player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x80u;
    } else if (botw::abi::call<u32>(0x02d33884u, detail::ptrOf(mActor)) != 0u) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101ce8f4u),
                              1u, blend);
    } else if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c) != 0u) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101ce8dcu),
                              1u, blend);
    } else if (botw::abi::call<u32>(0x02d8f970u, detail::ptrOf(mActor)) != 0u) {
        player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
        botw::GuestLocal<sead::SafeString> target_as(
            reinterpret_cast<const char*>(detail::globalPtr(0x101ce904u)));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
        if (!safeStringsEqual(cur_as, target_as.ptr())) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101ce904u), 1u, blend);
        }
    } else {
        botw::abi::call<void>(0x02d7b0ecu, detail::ptrOf(mActor));
    }

    mElapsedTimer = zero_f;
    auto* env = detail::readGlobalPtr<EventStartWaitEnvMgrView>(0x1046d3acu);
    env->mFlags = static_cast<u32>(env->mFlags) | 1u;
}

void PlayerEventStartWait::calc_() {
    auto* player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x030bb668u, player->mLock898);
    player->mFlags8d4 = static_cast<u32>(player->mFlags8d4) | 0x4000u;
    botw::abi::call<void>(0x030bb69cu, player->mLock898);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));

    player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
    const f32 blend = detail::readGlobal<f32>(0x101ce8ccu);
    const auto is_state_active = [](const EventStartWaitPlayerView* view) {
        if (static_cast<u32>(view->mFieldFc) != 0u)
            return true;
        const auto* ptr_4fc = detail::ptrOf(view->mPtr4fc);
        return ptr_4fc != nullptr && ((static_cast<u32>(*ptr_4fc) >> 17) & 1u) != 0u;
    };

    if (is_state_active(player)) {
        botw::GuestLocal<sead::SafeString> target_as(
            reinterpret_cast<const char*>(detail::globalPtr(0x101ce92cu)));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
        if (!safeStringsEqual(cur_as, target_as.ptr()) &&
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c) == 0u &&
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x63c) == 0u) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101ce92cu), 1u, blend);
        }
        player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
    }

    botw::GuestLocal<sead::SafeString> target_as2(
        reinterpret_cast<const char*>(detail::globalPtr(0x101ce938u)));
    const auto* cur_as2 = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
    if (safeStringsEqual(cur_as2, target_as2.ptr()) &&
        botw::abi::call<u32>(0x02d8f970u, detail::ptrOf(mActor)) == 0u) {
        const u32 as_addr = (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x63c) != 0u)
                                ? 0x101ce920u
                                : 0x101ce918u;
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(as_addr), 1u,
                              blend);
    }

    f32 timer = static_cast<f32>(mElapsedTimer);
    if (!(timer < detail::readGlobal<f32>(0x101ce910u))) {
        const auto* env = detail::readGlobalPtr<EventStartWaitEnvMgrView>(0x1046d3acu);
        if (static_cast<u32>(env->mField175b0) != 0u) {
            setFailed();
            mChangeable = 1;
            timer = static_cast<f32>(mElapsedTimer);
        }
    }
    mElapsedTimer = timer + detail::readGlobal<f32>(0x101ce914u);

    player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
    if (static_cast<u8>(player->mFlag12a8) == 0u) {
        if (is_state_active(player))
            player->mFlag12a8 = 1;
    } else if (!is_state_active(player)) {
        setFailed();
        mChangeable = 1;
    }
}

void PlayerEventStartWait::leave_() {
    auto* player = reinterpret_cast<EventStartWaitPlayerView*>(detail::ptrOf(mActor));
    if (detail::vcallAt<u32>(player, 0xe8, 0x63c) != 0) {
        auto* env = detail::readGlobalPtr<EventStartWaitEnvMgrView>(0x1046d3acu);
        auto* sub = botw::abi::call<EventStartWaitSubView*>(0x031cb9ecu, env);
        if (!sub || (static_cast<u32>(sub->mFlags) & 1u) == 0) {
            if (void* obj = botw::abi::call<void*>(0x037966a8u, player); obj != nullptr) {
                botw::abi::call<void>(0x0344a830u, obj, static_cast<u32>(player->mDamageParam));
            }
            void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
            detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 0u);
        }
    }
    auto* env = detail::readGlobalPtr<EventStartWaitEnvMgrView>(0x1046d3acu);
    env->mFlags = static_cast<u32>(env->mFlags) & ~1u;
}

bool PlayerEventStartWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff00u, 0x10490fa0u, 0x101ce6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ce6bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ce6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ce69cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ce68cu>>(type);
}

bool PlayerEventStartWait::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c8b830, &PlayerEventStartWait::enter_);
BOTW_EXPORT(0x02c8bbf4, &PlayerEventStartWait::calc_);
BOTW_EXPORT(0x02c8bf70, &PlayerEventStartWait::leave_);
BOTW_EXPORT(0x02c8cc20, &PlayerEventStartWait::isChangeable);
BOTW_EXPORT(0x02c8ca8c, &PlayerEventStartWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8cbcc, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
