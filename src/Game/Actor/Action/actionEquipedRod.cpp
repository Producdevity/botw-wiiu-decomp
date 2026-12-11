// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedRod.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct RodParamEntryView {
    BOTW_PAD(0x00, 0x40);
    be<u32> mField40;
    BOTW_PAD(0x44, 0x0c);
    be<u32> mField50;
    BOTW_PAD(0x54, 0x6c);
    be<f32> mFieldC0;
};
BOTW_CHECK_OFFSET(RodParamEntryView, mField40, 0x40);
BOTW_CHECK_OFFSET(RodParamEntryView, mField50, 0x50);
BOTW_CHECK_OFFSET(RodParamEntryView, mFieldC0, 0xc0);

struct RodParamSubView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mEntryCount;
    gptr<gptr<RodParamEntryView>> mEntries;
};
BOTW_CHECK_OFFSET(RodParamSubView, mEntryCount, 0x240);
BOTW_CHECK_OFFSET(RodParamSubView, mEntries, 0x244);

struct RodParamHolderView {
    BOTW_PAD(0x00, 0x78);
    gptr<RodParamSubView> mSub;
};
BOTW_CHECK_OFFSET(RodParamHolderView, mSub, 0x78);

struct RodActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<RodParamHolderView> mParamHolder;
};
BOTW_CHECK_OFFSET(RodActorView, mParamHolder, 0x39c);

} // namespace

void EquipedRod::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x03267784u, this, params);
    const f32 c0 = detail::readGlobal<f32>(0x1003b1b0u);
    const f32 c1 = detail::readGlobal<f32>(0x1003b1b4u);
    mField50 = c0;
    mField54 = c1;
    mFlag5c = 0;
    mField48 = c1;
    mField58 = 0u;
    mField40 = c0;
    mField4c = c0;
    mField44 = c0;
    mFlag5d = 0;

    if (detail::readGlobal<u32>(0x10486440u) == 0) {
        detail::writeGlobal<u32>(0x10486440u, 1u);
        detail::writeGlobal<u32>(0x104864a4u, 0x1003b170u);
    }

    auto* actor = reinterpret_cast<RodActorView*>(detail::ptrOf(mActor));
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104864a4u)) == 0) {
        return;
    }

    auto* sub = detail::ptrOf(detail::ptrOf(actor->mParamHolder)->mSub);
    auto* entries = detail::ptrOf(sub->mEntries);
    if (static_cast<u32>(sub->mEntryCount) > 13u)
        entries += 13;
    if (auto* entry = detail::ptrOf(*entries); entry != nullptr) {
        mField60 = static_cast<u32>(entry->mField50);
        mField64 = static_cast<u32>(entry->mField40);
        mMagicRange = static_cast<f32>(entry->mFieldC0);
    }
}

void EquipedRod::loadParams_() {
    botw::abi::call<void>(0x03267a68u, this); // base::loadParams_
    getStaticParam(&mMagicCreateYOffset_s, "MagicCreateYOffset");
    getStaticParam(&mMagicShootVelOffset_s, "MagicShootVelOffset");
    getStaticParam(&mIsAxisYTop_s, "IsAxisYTop");
    getStaticParam(&mIsCreateWeaponPosOffset_s, "IsCreateWeaponPosOffset");
    getStaticParam(&mCreatePosOffset_s, "CreatePosOffset");
    getStaticParam(&mAxisYAngle_s, "AxisYAngle");
    getAITreeVariable(&mMagicCreateUnit_a, "MagicCreateUnit");
}

bool EquipedRod::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488268u, 0x10488264u, 0x1003b150u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486efcu, 0x10486f00u, 0x1003b140u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003b120u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003b110u>>(type);
}

void EquipedRod::leave_() { botw::abi::tail_call<void>(0x03267a58u, this); }

BOTW_EXPORT(0x02191464, &EquipedRod::enter_);
BOTW_EXPORT(0x02194b68, &EquipedRod::leave_);
BOTW_EXPORT(0x02194b6c, &EquipedRod::loadParams_);

BOTW_EXPORT(0x02194f58, &EquipedRod::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
