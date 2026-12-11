// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HorseAttackOffParam {
    be<u32> field00{};
    be<u32> field04{};
    be<f32> field08{};
    be<f32> field0c{};
    be<s32> field10{};
    be<u8> flag14{};
    u8 pad15[3]{};
    be<u32> field18{};
    be<u32> field1c{};
    be<u32> field20{};
    be<u32> field24{};
    be<u8> flag28{};
    u8 pad29[3]{};
};
BOTW_CHECK_SIZE(HorseAttackOffParam, 0x2c);

} // namespace

bool HorseRideAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489518u, 0x1048951cu, 0x1006d854u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e8u, 0x104894ecu, 0x1006d844u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006d834u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006d824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006d814u>>(type);
}

bool HorseRideAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022989d0u, this, heap);
}

void HorseRideAttack::loadParams_() {
    botw::abi::call<void>(0x02298ab4u, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
}

void HorseRideAttack::calc_() {
    if (botw::abi::call<u32>(0x029504f4u, detail::ptrOf(mActor)) != 0) {
        detail::setFailed(this);
        return;
    }

    auto* actor = detail::ptrOf(mActor);
    const f32 dist =
        botw::abi::call<f32>(0x02b6c000u, actor, static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)));
    const f32 back = static_cast<f32>(*detail::ptrOf(mJustAvoidBackDist_s)) + dist;
    const f32 side = static_cast<f32>(*detail::ptrOf(mJustAvoidSideDist_s)) + dist;
    const f32 angle = static_cast<f32>(*detail::ptrOf(mJustAvoidAngle_s));
    botw::abi::call<void>(0x0294ffa8u, actor, 0u, side, back, angle);

    botw::GuestLocal<sead::SafeString> event_name(detail::globalPtr<const char>(0x10263a00u));
    const f32 k_f = detail::readGlobal<f32>(0x1006d864u);
    if (botw::abi::call<u32>(0x02953430u, actor, event_name.ptr(), 0u, 0u) != 0) {
        const u32 flags = (static_cast<u8>(mAttackStarted) != 0) ? 65u : 1u;
        botw::abi::call<void>(0x0294d048u, actor, static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)),
                              flags, event_name.ptr(), 0u, 1u, 1u, 0u, k_f, k_f);
        mAttackStarted = 1;
    } else if (botw::abi::call<u32>(0x02953484u, actor, 0u, 0u, 0u) != 0) {
        botw::GuestLocal<HorseAttackOffParam> off;
        off->field00 = 1u;
        off->field04 = 0u;
        off->field08 = k_f;
        off->field0c = k_f;
        off->field10 = -1;
        off->flag14 = 0;
        off->field18 = 1u;
        off->field1c = 1u;
        off->field20 = 0u;
        off->field24 = 1u;
        off->flag28 = 0;
        botw::abi::call<void>(0x0294cbccu, actor, static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)),
                              off.ptr());
    }

    if (botw::abi::call<u32>(0x02296aa0u, this) != 0) {
        detail::setFinished(this);
    }
    botw::abi::call<void>(0x02298a48u, this);
}

BOTW_EXPORT(0x02296220, &HorseRideAttack::calc_);
BOTW_EXPORT(0x022964a0, &HorseRideAttack::loadParams_);
BOTW_EXPORT(0x022961dc, &HorseRideAttack::init_);
BOTW_EXPORT(0x02296188, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0229897cu>);
BOTW_EXPORT(0x02296650, &HorseRideAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
