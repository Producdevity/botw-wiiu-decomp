#include "Game/Actor/AI/aiSiteBossThrowIceRoot.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using BossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x1015b750u>;
using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1015b710u>;

struct IceActorLinkLocal {
    u8 acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    u8 flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(IceActorLinkLocal, 0x0c);

struct IceActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    u8 handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_OFFSET(IceActorLinkData, mgr, 0x0);
BOTW_CHECK_OFFSET(IceActorLinkData, handleId, 0x4);
BOTW_CHECK_OFFSET(IceActorLinkData, handleFlag, 0x8);

f32 invSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

void* castActorByType(void* obj, const sead::RuntimeTypeInfo::Interface* type) {
    if (obj == nullptr)
        return nullptr;
    return detail::vcallAt<u32>(obj, 0xe8, 0x0c, type) != 0u ? obj : nullptr;
}

} // namespace

void SiteBossThrowIceRoot::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr) {
        setFailed();
        return;
    }

    const u32 up_x_bits = detail::readField<u32>(body, 0x40) ^ 0x80000000u;
    const u32 up_y_bits = detail::readField<u32>(body, 0x44) ^ 0x80000000u;
    const u32 up_z_bits = detail::readField<u32>(body, 0x48) ^ 0x80000000u;
    sead::Vector3f up;
    up.x = std::bit_cast<f32>(up_x_bits);
    up.y = std::bit_cast<f32>(up_y_bits);
    up.z = std::bit_cast<f32>(up_z_bits);

    const f32 eps = detail::readGlobal<f32>(0x1015b760u);
    const f32 half = detail::readGlobal<f32>(0x1015b7bcu);
    const f32 three = detail::readGlobal<f32>(0x1015b7c0u);
    const f32 min_len = detail::readGlobal<f32>(0x1015b7c4u);

    const f32 up_sq_len = std::fmaf(up.z, up.z, std::fmaf(up.x, up.x, up.y * up.y));
    f32 up_len = up_sq_len;
    bool scaled_up = false;
    if (up_sq_len > eps) {
        const f32 inv_len = invSqrt(up_sq_len, half, three);
        up.x *= inv_len;
        up.y *= inv_len;
        up.z *= inv_len;
        up_len = up_sq_len * inv_len;
        scaled_up = true;
    }

    botw::GuestLocal<sead::Vector3f> up_local{};
    if (up_len < min_len) {
        const auto* ey = detail::globalPtr<const u8>(0x10549de8u);
        detail::writeField<u32>(up_local.ptr(), 0x0, detail::readField<u32>(ey, 0x0));
        detail::writeField<u32>(up_local.ptr(), 0x4, detail::readField<u32>(ey, 0x4));
        detail::writeField<u32>(up_local.ptr(), 0x8, detail::readField<u32>(ey, 0x8));
    } else if (scaled_up) {
        up_local->x = up.x;
        up_local->y = up.y;
        up_local->z = up.z;
    } else {
        detail::writeField<u32>(up_local.ptr(), 0x0, up_x_bits);
        detail::writeField<u32>(up_local.ptr(), 0x4, up_y_bits);
        detail::writeField<u32>(up_local.ptr(), 0x8, up_z_bits);
    }

    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x38), detail::ptrOf(mActor));

    botw::GuestLocal<sead::Vector3f> target_pos{};
    void* target_src = detail::ptrOf(mTargetPos_d);
    detail::writeField<u32>(target_pos.ptr(), 0x0, detail::readField<u32>(target_src, 0x0));
    detail::writeField<u32>(target_pos.ptr(), 0x4, detail::readField<u32>(target_src, 0x4));
    detail::writeField<u32>(target_pos.ptr(), 0x8, detail::readField<u32>(target_src, 0x8));

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> dir{};
    dir->x = static_cast<f32>(target_pos->x) - detail::readField<f32>(actor, 0x204);
    dir->y = static_cast<f32>(target_pos->y) - detail::readField<f32>(actor, 0x214);
    dir->z = static_cast<f32>(target_pos->z) - detail::readField<f32>(actor, 0x224);

    botw::abi::call<void>(0x037cfcc4u, dir.ptr(), dir.ptr(), up_local.ptr());

    const f32 dir_sq_len =
        std::fmaf(static_cast<f32>(dir->z), static_cast<f32>(dir->z),
                  std::fmaf(static_cast<f32>(dir->x), static_cast<f32>(dir->x),
                            static_cast<f32>(dir->y) * static_cast<f32>(dir->y)));
    if (dir_sq_len > eps) {
        const f32 inv_len = invSqrt(dir_sq_len, half, three);
        dir->x = static_cast<f32>(dir->x) * inv_len;
        dir->y = static_cast<f32>(dir->y) * inv_len;
        dir->z = static_cast<f32>(dir->z) * inv_len;
    }

    botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x38), dir.ptr(), up_local.ptr(), 1u,
                          detail::readGlobal<f32>(0x1015b7c8u),
                          detail::readGlobal<f32>(0x1015b7ccu), eps);
    botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0x38), body);

    botw::GuestLocal<sead::SafeString> throw_child(sead::SafeString::fromGuestAddr(0x1015b7d8u));
    if (botw::abi::call<u32>(0x037b82e8u, this, throw_child.ptr()) != 0u) {
        auto* child = vcallGetCurrentChild();
        if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
            botw::abi::call<void>(0x028e5a5cu, this, target_pos.ptr());
        }
        return;
    }

    botw::GuestLocal<sead::SafeString> shoot_child(sead::SafeString::fromGuestAddr(0x1015b7e4u));
    const bool is_shoot_child = botw::abi::call<u32>(0x037b82e8u, this, shoot_child.ptr()) != 0u;
    auto* child = vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> target_key(sead::SafeString::fromGuestAddr(0x1015b7f0u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x028e6ab0u;
    child->setDynamicParamImpl<0x028e6f90u>(target_pos.ptr(), target_key.ptr(), setter.ptr());

    if (is_shoot_child) {
        auto* active_child = vcallGetCurrentChild();
        if (active_child->callVirtual<u32>(0x2cu) != 0u ||
            active_child->callVirtual<u32>(0x24u) != 0u) {
            mWaitState = 1u;
            botw::abi::call<void>(0x028e5b3cu, this, target_pos.ptr());
            detail::writeField<u32>(this, 0x64, detail::readGlobal<u32>(0x1015b7d4u));
            detail::writeField<u32>(this, 0x60, detail::readGlobal<u32>(0x1015b7d0u));
            detail::writeField<u32>(this, 0x5c, detail::readGlobal<u32>(0x1015b7d0u));
            mFlags.set(Flag_Changeable);
        }
        return;
    }

    if (mWaitState != 0u) {
        void* boss = castActorByType(detail::ptrOf(mActor), BossTypeNode::get());
        if (boss != nullptr) {
            void* sub_f04 = detail::fieldPtr(boss, 0xf04);
            if (sub_f04 != nullptr) {
                void* links_base = detail::fieldPtr(sub_f04, 0x12c);
                bool has_active_ice = false;
                bool has_ready_ice = false;
                for (u32 idx = 0; idx < 9u; ++idx) {
                    const u32 offset = idx < 20u ? idx * 12u : 0u;
                    auto* entry =
                        detail::fieldPtr<IceActorLinkData>(links_base, static_cast<s32>(offset));
                    if (botw::abi::call<u32>(0x0378da88u, entry) == 0u)
                        continue;

                    botw::GuestLocal<IceActorLinkLocal> ref{};
                    ref->acquired = 0u;
                    ref->actor = 0u;
                    ref->flag = 0u;

                    if (static_cast<s32>(entry->handleId) == -1) {
                        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
                    } else {
                        void* mgr = detail::ptrOf(entry->mgr);
                        void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
                        void* target = botw::abi::call<void*>(0x0378d8dcu, mgr,
                                                              static_cast<s32>(entry->handleId),
                                                              static_cast<u32>(entry->handleFlag));
                        if (target != nullptr) {
                            target = castActorByType(target, ActorTypeNode::get());
                            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                        }
                        if (lock != nullptr)
                            botw::abi::call<void>(0x030bb69cu, lock);
                    }

                    if (botw::abi::call<u32>(0x030e0facu, ref.ptr()) != 0u)
                        has_active_ice = true;
                    if (botw::abi::call<u32>(0x030e46b0u, ref.ptr()) != 0u) {
                        has_ready_ice = true;
                        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                        break;
                    }
                    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                }

                if (has_active_ice) {
                    if (has_ready_ice)
                        return;
                    botw::abi::call<void>(0x037924b4u, &mWaitTimer);
                    if (static_cast<f32>(mWaitTimer) > min_len)
                        return;
                }
            }
        }
    }

    auto* final_child = vcallGetCurrentChild();
    if (final_child->callVirtual<u32>(0x2cu) != 0u || final_child->callVirtual<u32>(0x24u) != 0u) {
        setFinished();
    }
}

bool SiteBossThrowIceRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dbb4u, 0x1048dbb0u, 0x1015b700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015b6f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015b6e0u>>(type);
}

void SiteBossThrowIceRoot::loadParams_() {
    getStaticParam(&mIgnitionNum_s, "IgnitionNum");
    getStaticParam(&mThrowActorName_s, "ThrowActorName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x028e5bf0, &SiteBossThrowIceRoot::calc_);
BOTW_EXPORT(0x028e6558, &SiteBossThrowIceRoot::loadParams_);
BOTW_EXPORT(0x028e5950, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028e70dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028e7118, &aiPostLeave);
BOTW_EXPORT(0x028e7124, &SiteBossThrowIceRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
