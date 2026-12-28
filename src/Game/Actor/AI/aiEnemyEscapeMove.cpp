#include "Game/Actor/AI/aiEnemyEscapeMove.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct NavActorView {
    BOTW_PAD(0x0, 0x39c);
    gptr<void> mNavMeshChar;
};
BOTW_CHECK_OFFSET(NavActorView, mNavMeshChar, 0x39c);

} // namespace

EnemyEscapeMove* EnemyEscapeMove::construct(EnemyEscapeMove* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<EnemyEscapeMove*>(detail::allocObject(0x9d0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100ea35cu);

    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);

    const u32 f_224 = detail::readGlobal<u32>(0x100ea224u);
    detail::writeField<u32>(self, 0x28, f_224);
    detail::writeField<u32>(self, 0x2c, f_224);
    detail::writeField<u32>(self, 0x30, f_224);

    const u32 list_head = detail::guestAddrOf(detail::addOffset(self, 0x34));
    detail::writeField<u32>(self, 0x34, list_head);
    detail::writeField<u32>(self, 0x38, list_head);
    detail::writeField<u32>(self, 0x3c, 0u);
    detail::writeField<u32>(self, 0x40, 0u);
    detail::writeField<u32>(self, 0x44, 0u);
    detail::writeField<u32>(self, 0x48, 0u);

    const u32 nodes_base = detail::guestAddrOf(detail::addOffset(self, 0x4c));
    detail::writeField<u32>(self, 0x40, nodes_base);
    for (s32 i = 0; i < 99; ++i)
        detail::writeField<u32>(self, 0x4c + i * 0x18,
                                nodes_base + static_cast<u32>((i + 1) * 0x18));
    detail::writeField<u32>(self, 0x994, 0u);
    detail::writeField<u32>(self, 0x44, nodes_base);
    detail::writeField<u32>(self, 0x48, 100u);

    detail::writeField<u32>(self, 0x9ac, 0xffffffffu);
    const u32 f_228 = detail::readGlobal<u32>(0x100ea228u);
    detail::writeField<u32>(self, 0x9b0, f_224);
    detail::writeField<u32>(self, 0x9b4, f_224);
    detail::writeField<u32>(self, 0x9b8, f_228);

    detail::writeField<u32>(self, 0x9bc, f_224);
    detail::writeField<u32>(self, 0x9c0, f_224);
    detail::writeField<u32>(self, 0x9c4, f_224);
    detail::writeField<u8>(self, 0x9c8, 0u);
    detail::writeField<u32>(self, 0x9cc, 0u);

    u32 cur = detail::readField<u32>(self, 0x38);
    while (cur != list_head) {
        const u32 next = detail::readField<u32>(detail::globalPtr(cur), 4);
        botw::abi::call<void>(0x0308e808u, detail::globalPtr(cur));
        const u32 count = detail::readField<u32>(self, 0x3c);
        detail::writeField<u32>(self, 0x3c, count - 1u);
        const u32 free_head = detail::readField<u32>(self, 0x40);
        detail::writeField<u32>(detail::globalPtr(cur - 0x10u), 0, free_head);
        detail::writeField<u32>(self, 0x40, cur - 0x10u);
        cur = next;
    }
    return self;
}

bool EnemyEscapeMove::isChangeable() const { return forwardChildBool<0x34u>(this); }

void EnemyEscapeMove::loadParams_() {
    auto* actor = reinterpret_cast<NavActorView*>(rawPtr(mActor));
    if (rawPtr(actor->mNavMeshChar) == nullptr)
        return;
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mBehindCheckDist_s, "BehindCheckDist");
}

bool EnemyEscapeMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bca4u, 0x1048bca0u, 0x100ea214u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ea204u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ea1f4u>>(type);
}

void EnemyEscapeMove::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kGetNavMeshRequest = 0x0295aac0u;
    constexpr s32 kGetNavMeshCharacter = 0x16c;
    constexpr s32 kCharacterSystem = 0x0c;
    constexpr u32 kNavMeshMgr = 0x1046fe50u;
    constexpr u32 kAddCharacter = 0x03478da0u;
    constexpr u32 kSetSearchRadius = 0x03467784u;
    constexpr f32 kSearchRadius = 0.2f;
    constexpr u32 kStop = 0x025a51c0u;
    constexpr u32 kChangeToWait = 0x025a59d0u;
    (void)params;
    auto* actor = detail::ptrOf(mActor);
    mNavMeshRequest = botw::abi::call<gptr<void>*>(kGetNavMeshRequest, actor);
    auto* character =
        detail::vcallAt<void*>(actor, uking::actor::ActorView::kVtableOffset, kGetNavMeshCharacter);
    if (character == nullptr) {
        botw::abi::call<void>(kStop, this);
        detail::setFailed(this);
        return;
    }
    if (detail::readPtr(character, kCharacterSystem) == nullptr)
        botw::abi::call<void>(kAddCharacter, detail::readGlobalPtr(kNavMeshMgr), character);
    if (auto* request = detail::ptrOf(mNavMeshRequest)) {
        if (auto* path_finder = detail::ptrOf(*request))
            botw::abi::call<void>(kSetSearchRadius, path_finder, kSearchRadius);
    }
    mIsPathFound = 0;
    mEscapePoints.clear();
    mEscapePointIdx = -1;
    mWaitTimer = 0.0f;
    mWaitTime = 0.0f;
    mWaitTimerStep = -1.0f;
    botw::abi::call<void>(kChangeToWait, this);
}

void EnemyEscapeMove::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u)
        return;
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u)
        return;

    auto* child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
        botw::GuestLocal<sead::SafeString> wait_key(botw::global_ptr_at<const char, 0x100ea2f0u>());
        if (botw::abi::call<u32>(0x037b82e8u, this, wait_key.ptr()) != 0u) {
            botw::abi::call<void>(0x025a59d0u, this);
            return;
        }
        botw::GuestLocal<sead::SafeString> turn_key(botw::global_ptr_at<const char, 0x100ea300u>());
        if (botw::abi::call<u32>(0x037b82e8u, this, turn_key.ptr()) != 0u) {
            detail::setFailed(this);
            return;
        }
        botw::GuestLocal<sead::SafeString> move_key_a(
            botw::global_ptr_at<const char, 0x100ea310u>());
        bool is_move_done = true;
        if (botw::abi::call<u32>(0x037b82e8u, this, move_key_a.ptr()) == 0u) {
            botw::GuestLocal<sead::SafeString> move_key_b(
                botw::global_ptr_at<const char, 0x100ea320u>());
            if (botw::abi::call<u32>(0x037b82e8u, this, move_key_b.ptr()) == 0u)
                is_move_done = false;
        }
        if (is_move_done) {
            detail::setFinished(this);
            return;
        }
    }

    botw::GuestLocal<sead::SafeString> search_key_a(botw::global_ptr_at<const char, 0x100ea310u>());
    bool is_move_state = true;
    if (botw::abi::call<u32>(0x037b82e8u, this, search_key_a.ptr()) == 0u) {
        botw::GuestLocal<sead::SafeString> search_key_b(
            botw::global_ptr_at<const char, 0x100ea320u>());
        if (botw::abi::call<u32>(0x037b82e8u, this, search_key_b.ptr()) == 0u)
            is_move_state = false;
    }

    if (!is_move_state) {
        botw::GuestLocal<sead::SafeString> turn_key_b(
            botw::global_ptr_at<const char, 0x100ea300u>());
        if (botw::abi::call<u32>(0x037b82e8u, this, turn_key_b.ptr()) != 0u) {
            botw::GuestLocal<sead::Vector3f> pos{};
            if (botw::abi::call<u32>(0x025a5c9cu, this, pos.ptr()) != 0u)
                botw::abi::call<void>(0x025a5d80u, this, pos.ptr());
        }
        return;
    }

    botw::GuestLocal<sead::Vector3f> pos{};
    if (botw::abi::call<u32>(0x025a5c9cu, this, pos.ptr()) != 0u) {
        botw::abi::call<void>(0x025a5d80u, this, pos.ptr());
        return;
    }

    if (void* request = detail::ptrOf(mNavMeshRequest)) {
        const u32 state = detail::readField<u32>(request, 0x4);
        if (state == 2u) {
            botw::abi::call<void>(0x025a51c0u, this);
            return;
        }
        if (state == 3u) {
            detail::setFinished(this);
            return;
        }
    }

    if (botw::abi::call<u32>(0x025a5f18u, this) != 0u) {
        botw::abi::call<void>(0x025a59d0u, this);
        return;
    }

    botw::GuestLocal<sead::SafeString> move_key_c(botw::global_ptr_at<const char, 0x100ea320u>());
    if (botw::abi::call<u32>(0x037b82e8u, this, move_key_c.ptr()) != 0u) {
        botw::GuestLocal<sead::Vector3f> next_pos{};
        if (botw::abi::call<u32>(0x025a60d4u, this, next_pos.ptr()) != 0u) {
            const u32 z_bits = detail::readField<u32>(next_pos.ptr(), 0x8);
            const u32 x_bits = detail::readField<u32>(next_pos.ptr(), 0x0);
            const u32 y_bits = detail::readField<u32>(next_pos.ptr(), 0x4);
            detail::writeField<u32>(this, 0x28, x_bits);
            detail::writeField<u32>(this, 0x2c, y_bits);
            detail::writeField<u32>(this, 0x30, z_bits);
            botw::abi::call<void>(0x025a53c4u, this);
            return;
        }
    }

    if (mIsPathFound != 0u)
        botw::abi::call<void>(0x025a6354u, this);
}

void EnemyEscapeMove::leave_() {
    auto* request = detail::ptrOf(mNavMeshRequest);
    if (!request)
        return;
    void* nav = detail::ptrOf(*request);
    if (!nav)
        return;

    void* mutex = detail::fieldPtr(nav, 0x198);
    botw::abi::call<void>(0x030bb668u, mutex);
    detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) | 0x00010000u);
    detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) & 0xffdfefffu);
    detail::writeField<u8>(nav, 0x248, 0u);

    if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
        detail::writeGlobal<u32>(0x10485d38u, 1u);
        detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
    }
    const u32 nan_a = detail::readGlobal<u32>(0x10486b1cu);
    detail::writeField<u32>(nav, 0x15c, nan_a);
    detail::writeField<u32>(nav, 0x160, nan_a);
    detail::writeField<u32>(nav, 0x164, nan_a);

    if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
        detail::writeGlobal<u32>(0x10485d38u, 1u);
        detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
    }
    const u32 nan_b = detail::readGlobal<u32>(0x10486b1cu);
    const u32 zero_bits = detail::readGlobal<u32>(0x100ea224u);
    detail::writeField<u32>(nav, 0x168, nan_b);
    detail::writeField<u32>(nav, 0x1f0, zero_bits);
    detail::writeField<u32>(nav, 0x170, nan_b);
    detail::writeField<u32>(nav, 0x280, zero_bits);
    detail::writeField<u8>(nav, 0x197, 0u);
    detail::writeField<u32>(nav, 0x1f8, zero_bits);
    detail::writeField<u32>(nav, 0x16c, nan_b);
    detail::writeField<u32>(nav, 0x1f4, zero_bits);
    botw::abi::call<void>(0x030bb69cu, mutex);
}

BOTW_EXPORT(0x025a4d98, &EnemyEscapeMove::construct);
BOTW_EXPORT(0x025a4fb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025a5004, &EnemyEscapeMove::isChangeable);
BOTW_EXPORT(0x025a5040, &EnemyEscapeMove::loadParams_);
BOTW_EXPORT(0x025a6588, &EnemyEscapeMove::calc_);
BOTW_EXPORT(0x025a68d0, &EnemyEscapeMove::leave_);
BOTW_EXPORT(0x025a744c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a7488, &aiPostLeave);
BOTW_EXPORT(0x025a7494, &EnemyEscapeMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025a5b4c, &EnemyEscapeMove::enter_);

} // namespace uking::ai
