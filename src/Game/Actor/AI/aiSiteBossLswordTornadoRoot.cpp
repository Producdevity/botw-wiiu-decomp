#include "Game/Actor/AI/aiSiteBossLswordTornadoRoot.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10156d78u>;
using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10156da8u>;
using BossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x10156db8u>;

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0C);

struct EnemyLinkView {
    BOTW_PAD(0x0, 0xbf0);
    be<u32> subBf0;
};
BOTW_CHECK_OFFSET(EnemyLinkView, subBf0, 0xbf0);

struct ActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_OFFSET(ActorLinkData, mgr, 0x0);
BOTW_CHECK_OFFSET(ActorLinkData, handleId, 0x4);
BOTW_CHECK_OFFSET(ActorLinkData, handleFlag, 0x8);

} // namespace

void SiteBossLswordTornadoRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* boss = dynamicCast<BossTypeNode>(rawPtr(mActor), 0xE8u)) {
        fieldAt<be<u32>>(boss, 0xF00) =
            static_cast<u32>(fieldAt<be<u32>>(boss, 0xF00)) & ~0x00040000u;
    }
    botw::abi::call<void>(0x028bcba4u, this);
}

void SiteBossLswordTornadoRoot::leave_() {
    auto* enemy =
        reinterpret_cast<EnemyLinkView*>(dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u));
    bool has_link = false;
    if (enemy != nullptr) {
        botw::GuestLocal<sead::SafeString> link_name(rodataStr<0x10156f58u>("Tornado"));
        const u32 link = botw::abi::call<u32>(0x031271f0u, &enemy->subBf0, link_name.ptr(), 1u);
        has_link = botw::abi::call<u32>(0x0378da88u, link) != 0u;
    }
    if (!has_link)
        return;

    botw::GuestLocal<ActorLinkLocal> ref{};
    ref.ptr()->actor = 0u;
    ref.ptr()->acquired = 0u;
    ref.ptr()->flag = 0u;

    botw::GuestLocal<sead::SafeString> link_name(rodataStr<0x10156f58u>("Tornado"));
    auto* link = botw::abi::call<ActorLinkData*>(0x031271f0u, &enemy->subBf0, link_name.ptr());
    if (static_cast<s32>(link->handleId) != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
        void* target =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr), static_cast<s32>(link->handleId),
                                   static_cast<u32>(link->handleFlag));
        if (target != nullptr) {
            target = dynamicCast<ActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    }

    if (botw::abi::call<u32>(0x030e0f04u, ref.ptr()) == 0u) {
        botw::GuestLocal<be<u32>> msg_id{};
        *msg_id.ptr() = 0x08000004u;
        void* dst = botw::abi::call<void*>(0x030e0414u, ref.ptr());
        botw::abi::call<void>(0x03799f3cu, rawPtr(mActor), dst, msg_id.ptr(), nullptr, 1u);
    }
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

bool SiteBossLswordTornadoRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db24u, 0x1048db20u, 0x10156d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10156d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10156d48u>>(type);
}

void SiteBossLswordTornadoRoot::loadParams_() {
    getDynamicParam(&mTargetPos_d, rodataStr<0x10156f84u>(""));
    getDynamicParam(&mCenterPos_d, rodataStr<0x10156f70u>(""));
    getDynamicParam(&mTargetActor_d, rodataStr<0x10156f78u>(""));
}

void SiteBossLswordTornadoRoot::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr) {
        aiSetFailed(this);
        return;
    }

    sead::Vector3f up;
    up.x = -detail::readField<f32>(body, 0x40);
    up.y = -detail::readField<f32>(body, 0x44);
    up.z = -detail::readField<f32>(body, 0x48);
    const f32 zero = detail::readGlobal<f32>(0x10156dc8u);
    const f32 up_sq_len = std::fma(up.z, up.z, std::fma(up.x, up.x, up.y * up.y));
    f32 up_len = up_sq_len;
    if (up_sq_len > zero) {
        const f32 inv_len = invSqrt(up_sq_len);
        up.x *= inv_len;
        up.y *= inv_len;
        up.z *= inv_len;
        up_len = up_sq_len * inv_len;
    }
    if (up_len < detail::readGlobal<f32>(0x10156f0cu)) {
        up = botw::global_at<sead::Vector3f, 0x10549de8u>();
    }

    botw::GuestLocal<sead::Vector3f> up_local(up);
    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x2c), detail::ptrOf(mActor));

    const void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> dir;
    dir->x = static_cast<f32>(mTargetPos_d->x) - detail::readField<f32>(actor, 0x204);
    dir->y = static_cast<f32>(mTargetPos_d->y) - detail::readField<f32>(actor, 0x214);
    dir->z = static_cast<f32>(mTargetPos_d->z) - detail::readField<f32>(actor, 0x224);
    botw::abi::call<void>(0x037cfcc4u, dir.ptr(), dir.ptr(), up_local.ptr());

    const f32 dir_sq_len = std::fma(static_cast<f32>(dir->z), static_cast<f32>(dir->z),
                                    std::fma(static_cast<f32>(dir->x), static_cast<f32>(dir->x),
                                             static_cast<f32>(dir->y) * static_cast<f32>(dir->y)));
    if (dir_sq_len > zero) {
        const f32 inv_len = invSqrt(dir_sq_len);
        dir->x = static_cast<f32>(dir->x) * inv_len;
        dir->y = static_cast<f32>(dir->y) * inv_len;
        dir->z = static_cast<f32>(dir->z) * inv_len;
    }

    botw::GuestLocal<sead::SafeString> move_child_key(detail::globalPtr<const char>(0x10156f18u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, move_child_key.ptr()) != 1u) {
        botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x2c), dir.ptr(), up_local.ptr(),
                              1u, detail::readGlobal<f32>(0x10156f10u),
                              detail::readGlobal<f32>(0x10156f14u), zero);
        botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0x2c), body);
    }

    auto* child = vcallGetCurrentChild();
    if (child == nullptr) {
        aiSetFailed(this);
        return;
    }

    if (aiIsCurrentChildRaw(this, detail::globalPtr<const char>(0x10156f20u))) {
        auto* enemy =
            reinterpret_cast<EnemyLinkView*>(dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u));
        bool has_link = false;
        if (enemy != nullptr) {
            botw::GuestLocal<sead::SafeString> link_name(
                detail::globalPtr<const char>(0x10156f40u));
            const u32 link = botw::abi::call<u32>(0x031271f0u, &enemy->subBf0, link_name.ptr());
            has_link = botw::abi::call<u32>(0x0378da88u, link) != 0u;
        }
        if (!has_link)
            return;

        botw::GuestLocal<ActorLinkLocal> ref{};
        ref.ptr()->actor = 0u;
        ref.ptr()->acquired = 0u;
        ref.ptr()->flag = 0u;

        botw::GuestLocal<sead::SafeString> link_name(detail::globalPtr<const char>(0x10156f40u));
        auto* link = botw::abi::call<ActorLinkData*>(0x031271f0u, &enemy->subBf0, link_name.ptr());
        if (static_cast<s32>(link->handleId) != -1) {
            void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
            void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr),
                                                  static_cast<s32>(link->handleId),
                                                  static_cast<u32>(link->handleFlag));
            if (target != nullptr) {
                target = dynamicCast<ActorTypeNode>(target, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        }

        if (botw::abi::call<u32>(0x030e0f04u, ref.ptr()) != 0u &&
            botw::abi::call<u32>(0x02488020u) != 0u) {
            aiSetFinished(this);
        }
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        return;
    }

    if (!aiIsChildFinished(child) && !aiIsChildFailed(child))
        return;

    if (aiIsChildFailed(child)) {
        aiSetFailed(this);
        return;
    }

    if (aiIsCurrentChildRaw(this, detail::globalPtr<const char>(0x10156f30u))) {
        botw::abi::call<void>(0x028bcde8u, this);
        return;
    }
    if (aiIsCurrentChildRaw(this, detail::globalPtr<const char>(0x10156f18u))) {
        botw::abi::call<void>(0x028bcf4cu, this);
        return;
    }
    if (aiIsCurrentChildRaw(this, detail::globalPtr<const char>(0x10156f28u))) {
        botw::abi::call<void>(0x028bd018u, this);
    }
}

BOTW_EXPORT(0x028bcd48, &SiteBossLswordTornadoRoot::enter_);
BOTW_EXPORT(0x028bd0ec, &SiteBossLswordTornadoRoot::calc_);
BOTW_EXPORT(0x028bd734, &SiteBossLswordTornadoRoot::leave_);
BOTW_EXPORT(0x028bd934, &SiteBossLswordTornadoRoot::loadParams_);
BOTW_EXPORT(0x028be3dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028be418, &aiPostLeave);
BOTW_EXPORT(0x028be424, &SiteBossLswordTornadoRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
