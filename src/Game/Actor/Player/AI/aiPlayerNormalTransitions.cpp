// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerNormal.h"

#include "Game/Actor/AI/aiGuest.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

#include <array>

namespace uking::ai {
namespace player_normal {

using ksys::act::ai::InlineParamPack;

const sead::SafeString& runeName(ksys::act::Actor* player, u32 index) {
    return *botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, index);
}

void changeNormalChild(PlayerNormal* self, const char* name, InlineParamPack* params) {
    aiChangeChildRaw(self, name, params);
    auto* player = rawPtr(self->mActor);
    const auto& flags = fieldAt<be<u32>>(player, 0x8e0);
    const auto& controls = fieldAt<be<u32>>(player, 0x854);
    if ((flags & 4u) == 0 && (controls & 0x04000000u) == 0) {
        const bool enable = (fieldAt<be<u16>>(player, 0x1e7c) & 8u) == 0;
        botw::abi::call<void>(0x02d4b3d4u, player, enable);

        const auto& selected = fieldAt<sead::SafeString>(player, 0x91c);
        if (selected.isEqual(runeName(player, 3)))
            botw::abi::call<void>(0x02d8ae1cu, player);
        if (selected.isEqual(runeName(player, 1)) && (flags & 0x42000000u) == 0)
            botw::abi::call<void>(0x02da33b0u, player);

        auto& current = fieldAt<sead::BufferedSafeString>(player, 0x948);
        if (current.isEqual(runeName(player, 4))) {
            auto* manager = rawPtr(botw::global_at<gptr<void>, 0x10463798u>());
            botw::abi::call<void>(0x02a2c548u, manager, fieldAt<u8>(player, 0x903) != 0);
        }
        botw::abi::call<void>(0x02d4b72cu, player, -1.0f);
        current.assignCopy(runeName(player, 0));
    }
    if ((controls & 0x08000000u) == 0)
        botw::abi::call<void>(0x02d4b63cu, player, 4.0f);
    fieldAt<be<f32>>(player, 0x1788) = 0.0f;
    fieldAt<be<f32>>(player, 0x178c) = 1.0f;
    fieldAt<be<f32>>(player, 0x1784) = 0.0f;
}

void changeAfterUnequip(PlayerNormal* self, const char* next) {
    auto* player = rawPtr(self->mActor);
    if (!fieldAt<sead::SafeString>(player, 0x91c).isEqual(runeName(player, 0)) ||
        (fieldAt<be<u32>>(player, 0x83c) & 8u) != 0) {
        fieldAt<gptr<const char>>(self, 0x44) = next;
        next = botw::global_ptr_at<const char, 0x101e0318u>();
    }
    changeNormalChild(self, next, nullptr);
}

bool enterWallClimb(PlayerNormal* self) {
    changeNormalChild(self, botw::global_ptr_at<const char, 0x101e0390u>(), nullptr);
    return true;
}

namespace {

using Actor = ksys::act::Actor;
using ActorType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101dfe4cu>;
using ControllerType = sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x101dfec4u>;

template <typename R, typename... Args> R callPlayer(Actor* actor, u32 offset, Args... args) {
    return virtualCall<R>(actor, 0xe8, (offset - 0x0c) / 8, args...);
}

void resetUpDirection(Actor* player) {
    botw::GuestLocal<sead::Vector3f> up(sead::Vector3f{0.0f, 1.0f, 0.0f});
    botw::abi::call<void>(0x02d68cecu, player, up.ptr(), 2.0f);
}

bool matchesName(const sead::SafeString& actual, u32 name) {
    botw::GuestLocal<sead::SafeString> expected(sead::SafeString::fromGuestAddr(name));
    return actual.isEqual(*expected.ptr());
}

void* animationController(Actor* player) { return rawPtr(fieldAt<gptr<void>>(player, 0x394)); }

bool hasAnimation(Actor* player, u32 slot, u32 name) {
    auto* current = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, animationController(player), slot, slot);
    return matchesName(*current, name);
}

void resetItemAnimation(Actor* player) {
    if (hasAnimation(player, 1, 0x101e01e4u))
        return;

    botw::abi::call<void>(0x02d4b14cu, player, botw::global_ptr_at<const char, 0x101e01e4u>(), 0u,
                          -1.0f);
    using Key = std::array<be<u32>, 2>;
    botw::GuestLocal<Key> source(botw::global_at<Key, 0x101dfd88u>());
    const f32 value =
        botw::abi::call<f32>(0x03712cfcu, animationController(player), 1u, 1u, source.ptr());
    botw::GuestLocal<Key> dest(botw::global_at<Key, 0x101dfd80u>());
    botw::abi::call<void>(0x0370e720u, animationController(player), 1u, 1u, dest.ptr(), value);
}

bool isGrabbingLinkedActor(PlayerNormal* self) {
    if (!botw::abi::call<void*>(0x0378af6cu, rawPtr(self->mActor)))
        return false;
    auto* linked = botw::abi::call<Actor*>(0x0378af6cu, rawPtr(self->mActor));
    return dynamicCast<ActorType>(linked, 0xe8) &&
           matchesName(fieldAt<sead::SafeString>(linked, 4), 0x101e0188u);
}

bool raycastGround(Actor* player) {
    const auto& pos = fieldAt<sead::Vector3f>(player, 0x1238);
    botw::GuestLocal<sead::Vector3f> top(pos);
    botw::GuestLocal<sead::Vector3f> bottom(pos);
    top->y = pos.y + 0.1f;
    bottom->y = pos.y - 0.1f;
    return botw::abi::call<bool>(0x02d85374u, player, top.ptr(), bottom.ptr(), 0u, 0u);
}

void restoreBoardState(PlayerNormal* self) {
    auto player = [&] { return rawPtr(self->mActor); };
    if ((fieldAt<be<u32>>(player(), 0x844) & 0x10000u) != 0) {
        fieldAt<be<u32>>(player(), 0x8dc) |= 0x20000u;
        fieldAt<be<u32>>(player(), 0x844) &= ~0x10000u;
    } else {
        fieldAt<be<u32>>(player(), 0x8dc) &= ~0x20000u;
        auto* equipment = callPlayer<void*>(player(), 0x83c);
        auto* target = rawPtr(fieldAt<gptr<void>>(equipment, 0x70));
        if (target && (fieldAt<be<u16>>(target, 0x44) & 1u) != 0) {
            botw::abi::call<void>(0x03364334u, target);
            botw::abi::call<void>(0x0378b19cu, player(), 0u);
            resetUpDirection(player());
            botw::abi::call<void>(0x02d976ecu, player());
        }
    }
}

enum class InitialChild : u32 {
    Death = 0x101e0128u,
    Ride = 0x101e0130u,
    Swim = 0x101e0138u,
    Fall = 0x101e0140u,
    Wait = 0x101e0148u,
    SlateWait = 0x101e0160u,
    Grab = 0x101e01a8u,
    Board = 0x101e01c0u,
    Climb = 0x101e01d8u,
    FallWait = 0x101e01f4u,
    Glide = 0x101e0208u,
    Damage = 0x101e0234u,
    CrouchWait = 0x101e0254u,
};

void selectInitialChild(PlayerNormal* self) {
    auto player = [&] { return rawPtr(self->mActor); };
    auto change = [&](InitialChild child, InlineParamPack* params = nullptr) {
        changeNormalChild(self, ptrFromGuest<const char>(static_cast<u32>(child)), params);
    };
    if (isGrabbingLinkedActor(self))
        return change(InitialChild::Grab);
    auto* state = callPlayer<be<s32>*>(player(), 0x2bc);
    if (state && *state <= 0 && hasAnimation(player(), 0, 0x101e0150u))
        return change(InitialChild::Death);
    if ((fieldAt<be<u32>>(player(), 0x844) & 0x400000u) != 0)
        return change(InitialChild::FallWait);
    if (callPlayer<bool>(player(), 0x614) || fieldAt<u8>(player(), 0xec0) != 0) {
        fieldAt<u8>(player(), 0xec0) = 0;
        return change(InitialChild::Glide);
    }
    if (botw::abi::call<bool>(0x02e19634u, 0u) && fieldAt<u8>(player(), 0x901) == 0)
        return change(InitialChild::SlateWait);
    if (hasAnimation(player(), 0, 0x101e0224u))
        return change(InitialChild::Damage);
    if ((fieldAt<be<u32>>(player(), 0x8dc) & 0x20000u) != 0)
        return change(InitialChild::Board);

    if (callPlayer<bool>(player(), 0x58c)) {
        auto* ride = callPlayer<u8*>(player(), 0x414);
        auto* manager = rawPtr(botw::global_at<gptr<void>, 0x10463f38u>());
        botw::abi::call<void>(0x02d497bcu, manager, ride + 8);
        botw::GuestLocal<InlineParamPack> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 0x34u, 0x02d21744u);
        fieldAt<be<s32>>(pack.ptr(), 0x680) = 0;
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101e0194u));
        pack->addBool(false, *key.ptr(), -1);
        change(InitialChild::Ride, pack.ptr());
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 0x34u, 0x02d217e0u, 0u, 0u);
        return;
    }
    if ((fieldAt<be<u32>>(player(), 0x8e4) & 2u) != 0)
        return change(InitialChild::Climb);
    if (callPlayer<bool>(player(), 0x5e4))
        return change(InitialChild::Swim);
    if (isGrabbingLinkedActor(self))
        return change(InitialChild::Grab);
    if (raycastGround(player()) || botw::abi::call<bool>(0x02d82148u, player()))
        return change(callPlayer<bool>(player(), 0x63c) ? InitialChild::CrouchWait
                                                        : InitialChild::Wait);

    if (auto* body = botw::abi::call<void*>(0x037966a8u, player())) {
        botw::GuestLocal<be<u32>> mode(1u);
        botw::abi::call<void>(0x0344a898u, body, mode.ptr());
    }
    change(InitialChild::Fall);
}

} // namespace

} // namespace player_normal

void PlayerNormal::enter_(ksys::act::ai::InlineParamPack*) {
    using namespace player_normal;
    auto player = [&] { return rawPtr(mActor); };
    fieldAt<u8>(this, 0x109) = 0;
    resetUpDirection(player());
    fieldAt<be<f32>>(callPlayer<void*>(player(), 0x30c), 0x114) = 1.0f;
    auto* const actor = player();
    const auto duration = *rawPtr(mDoForbidTime_s);
    fieldAt<be<f32>>(actor, 0x1720) = -1.0f;
    fieldAt<be<f32>>(actor, 0x1718) = duration;
    fieldAt<be<f32>>(actor, 0x171c) = duration;
    auto* slots = &fieldAt<u8>(player(), 0x1e7c);
    for (u32 slot = 0; slot < 12; ++slot)
        virtualCall<void>(slots, 0xc, 12, slot);

    botw::abi::call<void>(0x03195b04u, callPlayer<void*>(player(), 0x30c));
    fieldAt<be<f32>>(callPlayer<void*>(player(), 0x30c), 0x150) = 0.0f;
    if (auto* body = botw::abi::call<void*>(0x037966a8u, player())) {
        const auto saved = fieldAt<be<f32>>(this, 0x154);
        if (saved != -1.0f)
            fieldAt<be<f32>>(body, 0x120) = saved;
        botw::abi::call<void>(0x0344a064u, body);
    }
    if (fieldAt<u8>(player(), 0xec0) == 0) {
        auto* linked = botw::abi::call<Actor*>(0x0378de50u, &fieldAt<u8>(player(), 0x234c), 0u, 0u);
        if (dynamicCast<ActorType>(linked, 0xe8))
            botw::abi::call<void>(0x0378a24cu, linked, 0u);
    }

    restoreBoardState(this);
    auto* manager = rawPtr(botw::global_at<gptr<void>, 0x10463798u>());
    const bool reset_item = (fieldAt<be<u32>>(manager, 0x4c) & 0x20u) != 0;
    if (reset_item) {
        fieldAt<be<u32>>(player(), 0x840) &= ~0x8000u;
        resetItemAnimation(player());
    }
    if ((fieldAt<be<u32>>(player(), 0x840) & 0x8000u) != 0 &&
        !botw::abi::call<bool>(0x02e19634u, 0u) && !botw::abi::call<bool>(0x02c3e5f8u))
        fieldAt<be<u32>>(player(), 0x840) &= ~0x8000u;
    if ((fieldAt<be<u32>>(player(), 0x840) & 0x10000u) != 0 && !botw::abi::call<bool>(0x02c3e5f8u))
        fieldAt<be<u32>>(player(), 0x840) &= ~0x10000u;

    callPlayer<void>(player(), 0xb54);
    if (fieldAt<u8>(callPlayer<void*>(player(), 0x314), 0xc) == 0) {
        auto* current = player();
        if (!fieldAt<sead::SafeString>(current, 0x91c).isEqual(runeName(current, 1)))
            botw::abi::call<void>(0x02d9b938u, player(), 1u);
    }

    if (auto* controller = dynamicCast<ControllerType>(callPlayer<void*>(player(), 0x3fc), 0x1c)) {
        botw::abi::call<void>(0x02ae7960u, controller);
        virtualCall<void>(controller, 0x1c, 10, 3u, &fieldAt<u8>(this, 0x118));
        virtualCall<void>(controller, 0x1c, 10, 5u, &fieldAt<u8>(this, 0x12c));
        virtualCall<void>(controller, 0x1c, 10, 2u, &fieldAt<u8>(this, 0x140));
    }
    botw::abi::call<void>(0x02c1b484u, player(), &fieldAt<u8>(player(), 0x2318));
    botw::abi::call<void>(0x0294f720u, player(), 0u, &fieldAt<u8>(player(), 0x232c));
    fieldAt<be<u32>>(player(), 0x844) &= ~0x02000000u;
    fieldAt<be<u32>>(player(), 0x844) &= ~0x80000u;
    fieldAt<be<u32>>(player(), 0x848) &= ~0x10u;
    if (reset_item)
        fieldAt<be<u32>>(player(), 0x844) |= 0x800000u;
    if ((fieldAt<be<u32>>(player(), 0x848) & 0x2000u) != 0) {
        fieldAt<be<u32>>(player(), 0x848) &= ~0x2000u;
        fieldAt<be<u32>>(player(), 0x844) &= ~0x400000u;
    }
    fieldAt<be<u32>>(player(), 0x848) &= ~0x40000u;
    fieldAt<be<u32>>(player(), 0x364) &= ~0x20u;
    fieldAt<u8>(player(), 0x112c) = 1;
    fieldAt<be<f32>>(player(), 0x1130) = 0.0f;
    if (botw::abi::call<bool>(0x037b7cacu, this))
        aiChangeChildIdx(this, mPendingChildIdx);
    selectInitialChild(this);
}

BOTW_EXPORT(0x02d0a9a8, &PlayerNormal::enter_);
BOTW_EXPORT(0x02d0a544, &player_normal::changeNormalChild);
BOTW_EXPORT(0x02d0c484, &player_normal::changeAfterUnequip);
BOTW_EXPORT(0x02d0cc80, &player_normal::enterWallClimb);

} // namespace uking::ai
