// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLandHumEnemyFindBait.h"

#include <array>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"
#include "botw/globals.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

u32 checkCurrentChildGuest(const ksys::act::ai::ActionBase* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr());
}

void resolveBaitActorLink(void* link_ptr, void* out_link) {
    if (detail::readField<s32>(link_ptr, 0x4) == -1) {
        botw::abi::call<void>(0x031f9dc0u, out_link, 0u);
        return;
    }
    void* proc_ref = botw::abi::call<void*>(0x0378d87cu, detail::readField<u32>(link_ptr, 0x0));
    void* found_actor = botw::abi::call<void*>(0x0378d8dcu, detail::readField<u32>(link_ptr, 0x0),
                                               detail::readField<u32>(link_ptr, 0x4),
                                               detail::readField<u8>(link_ptr, 0x8));
    if (found_actor != nullptr) {
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cdcu, 0x10119410u);
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
        }
        if (detail::vcallAt<u32>(found_actor, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
            found_actor = nullptr;
        botw::abi::call<void>(0x031f9dc0u, out_link, found_actor);
    }
    if (proc_ref != nullptr)
        botw::abi::call<void>(0x030bb69cu, proc_ref);
}

void copyActorLinkPos(void* actor_link, void* out_pos) {
    const void* sub_a = botw::abi::call<const void*>(0x030e3a9cu, actor_link);
    const u32 pos_x = detail::readField<u32>(sub_a, 0x0c);
    const u32 pos_y = detail::readField<u32>(sub_a, 0x1c);
    const u32 pos_z = detail::readField<u32>(sub_a, 0x2c);
    detail::writeField<u32>(out_pos, 0x0, pos_x);
    detail::writeField<u32>(out_pos, 0x4, pos_y);
    detail::writeField<u32>(out_pos, 0x8, pos_z);
}

} // namespace

void LandHumEnemyFindBait::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0277e918u, this, params);
    mWaitMin6C = 10;
    mWaitMax70 = 45;
    const u32 randVal =
        botw::abi::call<u32>(0x030c499cu, rawPtr(botw::global_at<gptr<void>, 0x1046c948u>()));
    const s32 frames = static_cast<s32>(((static_cast<u64>(randVal) * 35u) >> 32) + 10u);
    mWaitTimer68 = static_cast<f32>(frames);

    u8 isNotice = 0u;
    std::memcpy(&isNotice, rawPtr(mIsNotice_d), 1);
    if (isNotice != 0u)
        botw::abi::call<void>(0x026f354cu, this);
    else
        vcallSelf<void, 0x12cu>(this);
}

void LandHumEnemyFindBait::calc_() {
    bool has_target_pos = false;
    if (checkCurrentChildGuest(this, 0x101194c4u) == 1u) {
        void* actor = detail::ptrOf(mActor);
        void* held_actor = botw::abi::call<void*>(0x0378af4cu, actor);
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cdcu, 0x10119410u);
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
        }
        if (held_actor != nullptr &&
            detail::vcallAt<u32>(held_actor, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) != 0u) {
            if (void* sub_comp = botw::abi::call<void*>(0x0294f338u, detail::ptrOf(mActor))) {
                botw::abi::call<void>(0x02498b34u, sub_comp, held_actor, 0x100u);
            }
        }
        has_target_pos = botw::abi::call<u32>(0x0277f32cu, this) != 0u;
    } else {
        botw::abi::call<void>(0x0277e9d4u, this);
        has_target_pos = botw::abi::call<u32>(0x0277f32cu, this) != 0u;
    }

    if (has_target_pos) {
        botw::GuestLocal<std::array<u8, 0x0cu>> actor_link{};
        void* bait_link = detail::ptrOf(mTargetBait_d);
        if (botw::abi::call<u32>(0x0378da88u, bait_link) != 0u) {
            resolveBaitActorLink(detail::ptrOf(mTargetBait_d), actor_link.ptr());
            botw::GuestLocal<sead::Vector3f> pos{};
            copyActorLinkPos(actor_link.ptr(), pos.ptr());
            botw::abi::call<void>(0x029505e4u, detail::ptrOf(mActor), pos.ptr());
        } else {
            botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));
        }
        botw::abi::call<void>(0x031f9d70u, actor_link.ptr(), 2u);
    } else {
        botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));
    }

    ActionBase* child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(child, 0xc, 0x2c) != 0u ||
        detail::vcallAt<u32>(child, 0xc, 0x24) != 0u) {
        if (checkCurrentChildGuest(this, 0x101194d0u) != 0u) {
            detail::vcallAt<void>(this, 0xc, 0x12c);
            return;
        }
        if (checkCurrentChildGuest(this, 0x101194acu) != 0u) {
            setFinished();
            return;
        }
        bool is_bait_step = false;
        if (checkCurrentChildGuest(this, 0x101194b4u) != 0u) {
            is_bait_step = true;
        } else if (checkCurrentChildGuest(this, 0x101194c4u) != 0u) {
            is_bait_step = true;
        }
        if (is_bait_step) {
            botw::abi::call<void>(0x026f3814u, this);
            ActionBase* cur = vcallGetCurrentChild();
            if (detail::vcallAt<u32>(cur, 0xc, 0x2c) != 0u) {
                setFinished();
                return;
            }
            if (botw::abi::call<u32>(0x026f3864u, this) != 0u) {
                detail::vcallAt<void>(this, 0xc, 0x12c);
                return;
            }
            botw::abi::call<void>(0x026f3884u, this);
            return;
        }
    }

    ActionBase* cur = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(cur, 0xc, 0x34) == 0u)
        return;

    if (checkCurrentChildGuest(this, 0x101194acu) != 0u &&
        botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(this, 0x5c)) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0cu>> actor_link{};
        resolveBaitActorLink(detail::fieldPtr(this, 0x5c), actor_link.ptr());
        botw::GuestLocal<sead::Vector3f> pos{};
        copyActorLinkPos(actor_link.ptr(), pos.ptr());
        ActionBase* pos_child = vcallGetCurrentChild();
        botw::GuestLocal<sead::SafeString> pos_key(sead::SafeString::fromGuestAddr(0x101194dcu));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pos_pmf(ksys::act::ai::GhsPmf{0, -1, 0x026f5e88u});
        pos_child->setDynamicParamImpl<0x026f6368u>(pos.ptr(), pos_key.ptr(), pos_pmf.ptr());
        botw::abi::call<void>(0x031f9d70u, actor_link.ptr(), 2u);
        return;
    }

    if (checkCurrentChildGuest(this, 0x101194c4u) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0cu>> actor_link{};
        resolveBaitActorLink(detail::ptrOf(mTargetBait_d), actor_link.ptr());
        botw::GuestLocal<sead::Vector3f> pos{};
        copyActorLinkPos(actor_link.ptr(), pos.ptr());
        ActionBase* pos_child = vcallGetCurrentChild();
        botw::GuestLocal<sead::SafeString> pos_key(sead::SafeString::fromGuestAddr(0x101194dcu));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pos_pmf(ksys::act::ai::GhsPmf{0, -1, 0x026f5e88u});
        pos_child->setDynamicParamImpl<0x026f6368u>(pos.ptr(), pos_key.ptr(), pos_pmf.ptr());
        if (detail::readField<u8>(detail::ptrOf(mIsValidForceNeck_s), 0x0) != 0u) {
            botw::abi::call<void>(0x026f39d8u, this);
        }
        botw::abi::call<void>(0x031f9d70u, actor_link.ptr(), 2u);
    }
}

void LandHumEnemyFindBait::loadParams_() {
    botw::abi::call<void>(0x0277eed4u, this); // base::loadParams_
    getStaticParam(&mRepathTime_s, "RepathTime");
    getDynamicParam(&mTargetBait_d, "TargetBait");
    getDynamicParam(&mIsNotice_d, "IsNotice");
    getStaticParam(&mIsDropWeapon_s, "IsDropWeapon");
    getStaticParam(&mIsValidForceNeck_s, "IsValidForceNeck");
}

bool LandHumEnemyFindBait::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool LandHumEnemyFindBait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c838u, 0x1048c834u, 0x10119400u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc40u, 0x1048bc44u, 0x101193f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101193e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101193d0u>>(type);
}

BOTW_EXPORT(0x026f3744, &LandHumEnemyFindBait::enter_);
BOTW_EXPORT(0x026f4018, &LandHumEnemyFindBait::calc_);
BOTW_EXPORT(0x026f4aa4, &LandHumEnemyFindBait::loadParams_);

BOTW_EXPORT(0x026f3510, &LandHumEnemyFindBait::isChangeable);
BOTW_EXPORT(0x026f64b4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026f6500, &LandHumEnemyFindBait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
