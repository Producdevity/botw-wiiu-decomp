// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArmorBindNodeAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct ArmorActorView {
    BOTW_PAD(0x00, 0x328);
    be<u32> mBindFlag{};
};
BOTW_CHECK_OFFSET(ArmorActorView, mBindFlag, 0x328);

struct ArmorBindNodeView {
    BOTW_PAD(0x00, 0x18);
    gptr<const char> mBoneName{};
    be<s16> mBoneIdx0{};
    be<s16> mBoneIdx1{};
    BOTW_PAD(0x20, 0x1c);
    u8 mOffsetMtx[0x30]{};
};
BOTW_CHECK_OFFSET(ArmorBindNodeView, mBoneName, 0x18);
BOTW_CHECK_OFFSET(ArmorBindNodeView, mBoneIdx0, 0x1c);
BOTW_CHECK_OFFSET(ArmorBindNodeView, mBoneIdx1, 0x1e);
BOTW_CHECK_OFFSET(ArmorBindNodeView, mOffsetMtx, 0x3c);

} // namespace

void ArmorBindNodeAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    auto* actor = dynamicCastActor<ArmorActorView, 0x10486328u, 0x1048632cu, 0x10299844u>(
        detail::ptrOf(mActor));
    if (!actor) {
        return;
    }
    auto* node = detail::vcallAt<ArmorBindNodeView*>(this, 0x0c, 0x104);
    if (!node) {
        return;
    }
    auto* target = botw::abi::call<void*>(0x03289108u, actor);
    botw::abi::call<void>(0x0378dce8u, node, target, 0u);
    detail::vcallAt<void>(node, 0x14, 0x54, node);
    detail::vcallAt<void>(&mBoneName_d, 0x04, 0x1c);
    node->mBoneName = detail::ptrOf(*reinterpret_cast<const gptr<const char>*>(&mBoneName_d));
    node->mBoneIdx0 = -1;
    node->mBoneIdx1 = -1;
    botw::GuestLocal<sead::Vector3f> rotOffset;
    auto* rotSrc = detail::ptrOf(mRotOffsetXyz_d);
    rotOffset->x = static_cast<f32>(static_cast<f64>(static_cast<f32>(rotSrc->x)));
    rotOffset->y = static_cast<f32>(static_cast<f64>(static_cast<f32>(rotSrc->y)));
    rotOffset->z = static_cast<f32>(static_cast<f64>(static_cast<f32>(rotSrc->z)));
    botw::abi::call<void>(0x02000afcu, node->mOffsetMtx, rotOffset.ptr(),
                          detail::ptrOf(mPosOffset_d));
    if (static_cast<u32>(actor->mBindFlag) == 0) {
        botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), node);
    }
}

void ArmorBindNodeAction::loadParams_() {
    getDynamicParam(&mBoneName_d, "BoneName");
    getDynamicParam(&mPosOffset_d, "PosOffset");
    getDynamicParam(&mRotOffsetXyz_d, "RotOffsetXyz");
}

bool ArmorBindNodeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487680u, 0x10487684u, 0x10299834u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10299814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10299804u>>(type);
}

void ArmorBindNodeAction::calc_() { botw::abi::tail_call<void>(0x03260264u, this); }

BOTW_EXPORT(0x0326010c, &ArmorBindNodeAction::enter_);
BOTW_EXPORT(0x032602d0, &ArmorBindNodeAction::calc_);
BOTW_EXPORT(0x032600b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0326031c, &ArmorBindNodeAction::loadParams_);
BOTW_EXPORT(0x03260798, &ArmorBindNodeAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
