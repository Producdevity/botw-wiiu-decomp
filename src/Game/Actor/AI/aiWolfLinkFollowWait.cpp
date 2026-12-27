// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWolfLinkFollowWait.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct WolfLinkActorAccess {
    u8 mAcquired{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mProc{};
    u8 mAccessed{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(WolfLinkActorAccess, 0x0c);

struct WolfLinkInlineParamPack {
    u8 mEntries[0x680]{};
    be<s32> mCount{};
};
BOTW_CHECK_SIZE(WolfLinkInlineParamPack, 0x684);

f32 invSqrtWolf(f32 x, f32 half, f32 three) {
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est = static_cast<f32>(estimate);
    return -std::fmaf(est * est, x, -three) * (est * half);
}

} // namespace

bool WolfLinkFollowWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e34cu, 0x1048e348u, 0x10175920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10175910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10175900u>>(type);
}

void WolfLinkFollowWait::calc_() {
    if (callVirtual<u32>(0x24u) != 0u) {
        return;
    }

    botw::GuestLocal<sead::SafeString> child_name(sead::SafeString::fromGuestAddr(0x1017599cu));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_name.ptr()) == 0u) {
        auto* child = vcallGetCurrentChild();
        if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
            botw::abi::call<void>(kAiChangeChildByName, this,
                                  botw::global_ptr_at<u8, 0x1017599cu>(), 0u);
        }
        return;
    }

    botw::GuestLocal<WolfLinkActorAccess> access;
    access->mAcquired = 0;
    access->mProc = nullptr;
    access->mAccessed = 0;

    const u8* link = botw::abi::call<const u8*>(0x02b62ba8u);
    void* acquired_actor = nullptr;
    if (detail::readField<s32>(link, 0x04) == -1) {
        botw::abi::call<void>(0x031f9dc0u, access.ptr(), nullptr);
        setFailed();
        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
        return;
    }

    void* handle = detail::readPtr<void>(link, 0x00);
    void* lock = botw::abi::call<void*>(0x0378d87cu, handle);
    void* proc = botw::abi::call<void*>(0x0378d8dcu, handle, detail::readField<u32>(link, 0x04),
                                        static_cast<u32>(detail::readField<u8>(link, 0x08)));
    if (proc != nullptr) {
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x10175930u);
        }
        void* checked =
            detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr<void>(0x10485cdcu)) != 0u
                ? proc
                : nullptr;
        acquired_actor = botw::abi::call<void*>(0x031f9dc0u, access.ptr(), checked);
    }
    if (lock != nullptr) {
        botw::abi::call<void>(0x030bb69cu, lock);
    }
    if (acquired_actor == nullptr) {
        setFailed();
        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
        return;
    }

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> front;
    front->x = detail::readField<f32>(actor, 0x200);
    front->y = detail::readField<f32>(actor, 0x210);
    front->z = detail::readField<f32>(actor, 0x220);

    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = detail::readField<f32>(actor, 0x204);
    pos->y = detail::readField<f32>(actor, 0x214);
    pos->z = detail::readField<f32>(actor, 0x224);

    void* owner = detail::readPtr<void>(this, 0x28);
    if ((detail::readField<u16>(owner, 0x1014) & 0x10u) == 0u) {
        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
        return;
    }

    const u8* target_mtx = botw::abi::call<const u8*>(0x030e3a9cu, access.ptr());
    botw::GuestLocal<sead::Vector3f> target_pos;
    target_pos->x = detail::readField<f32>(target_mtx, 0x0c);
    target_pos->y = detail::readField<f32>(target_mtx, 0x1c);
    target_pos->z = detail::readField<f32>(target_mtx, 0x2c);

    botw::GuestLocal<sead::Vector3f> dir;
    const f32 dx = static_cast<f32>(target_pos->x) - static_cast<f32>(pos->x);
    const f32 dy = static_cast<f32>(target_pos->y) - static_cast<f32>(pos->y);
    const f32 dz = static_cast<f32>(target_pos->z) - static_cast<f32>(pos->z);
    dir->x = dx;
    dir->y = dy;
    dir->z = dz;

    const f32 sq_len = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    const f32 eps = detail::readGlobal<f32>(0x10175988u);
    if (sq_len > eps) {
        const f32 half = detail::readGlobal<f32>(0x1017598cu);
        const f32 three = detail::readGlobal<f32>(0x10175990u);
        const f32 inv = invSqrtWolf(sq_len, half, three);
        dir->x = dx * inv;
        dir->y = dy * inv;
        dir->z = dz * inv;
    }

    const f32 raw_dx = static_cast<f32>(target_pos->x) - static_cast<f32>(pos->x);
    const f32 raw_dz = static_cast<f32>(target_pos->z) - static_cast<f32>(pos->z);
    const f32 sq_xz = std::fmaf(raw_dx, raw_dx, raw_dz * raw_dz);
    const f32 min_xz = detail::readGlobal<f32>(0x10175994u);
    if (sq_xz < min_xz) {
        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
        return;
    }

    const f32 dot = std::fmaf(static_cast<f32>(front->z), static_cast<f32>(dir->z),
                              static_cast<f32>(front->x) * static_cast<f32>(dir->x) +
                                  static_cast<f32>(front->y) * static_cast<f32>(dir->y));
    botw::GuestLocal<sead::Vector3f> cross;
    botw::abi::call<void>(0x03c6fc8cu, front.ptr(), dir.ptr(), cross.ptr());
    const f32 cross_len = botw::abi::call<f32>(0x03c6fcf0u, cross.ptr());
    const f32 angle = botw::abi::call<f32>(0x04210e90u, cross_len, dot);
    const f32 threshold = static_cast<f32>(*mLockonTurnThreshold_s);
    if (!(angle > threshold)) {
        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
        return;
    }

    const auto* vel = botw::abi::call<const sead::Vector3f*>(0x030e4334u, access.ptr());
    const f32 vel_scale = detail::readGlobal<f32>(0x10175998u);
    target_pos->x = std::fmaf(static_cast<f32>(vel->x), vel_scale, static_cast<f32>(target_pos->x));
    target_pos->y = std::fmaf(static_cast<f32>(vel->y), vel_scale, static_cast<f32>(target_pos->y));
    target_pos->z = std::fmaf(static_cast<f32>(vel->z), vel_scale, static_cast<f32>(target_pos->z));

    botw::GuestLocal<WolfLinkInlineParamPack> pack;
    botw::abi::call<void>(0x0420cbd8u, pack->mEntries, 0x20u, 0x34u, 0x029933ecu);
    pack->mCount = 0;

    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101759acu));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), target_pos.ptr(), key.ptr(), -1);
    botw::abi::call<void>(kAiChangeChildByName, this, botw::global_ptr_at<u8, 0x101759a4u>(),
                          pack.ptr());
    botw::abi::call<void>(0x0420cd64u, pack->mEntries, 0x20u, 0x34u, 0x02993488u, 0u, 0u);
    botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
}

void WolfLinkFollowWait::leave_() {}

void WolfLinkFollowWait::loadParams_() {
    getStaticParam(&mTurnThreshold_s, "TurnThreshold");
    getStaticParam(&mLockonTurnThreshold_s, "LockonTurnThreshold");
}

BOTW_EXPORT(0x0299358c, &WolfLinkFollowWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02992b88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02992c80, &WolfLinkFollowWait::calc_);
BOTW_EXPORT(0x0299314c, &WolfLinkFollowWait::leave_);
BOTW_EXPORT(0x02993150, &WolfLinkFollowWait::loadParams_);

} // namespace uking::ai
