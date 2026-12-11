// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDragonRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using DragonRootTypeNode = sead::RuntimeTypeInfo::TypeNode<0x1048baa8u, 0x1048baacu, 0x100e4000u>;
using DragonActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867c4u, 0x104867c0u, 0x100e3fd8u>;

struct DragonActorFlagsView {
    BOTW_PAD(0x0, 0x364);
    be<u32> flags364;
};
BOTW_CHECK_OFFSET(DragonActorFlagsView, flags364, 0x364);

} // namespace

bool DragonRoot::reenter_(ksys::act::ai::ActionBase* other) {
    if (botw::abi::call<u32>(0x0255331cu, this, other, 1) == 0u)
        return false;
    auto* prev = reinterpret_cast<DragonRoot*>(dynamicCast<DragonRootTypeNode>(other, 0xcu));
    if (prev == nullptr)
        return false;
    void* prev_actor = dynamicCast<DragonActorTypeNode>(rawPtr(prev->mActor), 0xe8u);
    if (prev_actor == nullptr)
        return false;
    void* cur_actor = dynamicCast<DragonActorTypeNode>(rawPtr(mActor), 0xe8u);
    if (cur_actor == nullptr)
        return false;
    botw::abi::call<void>(0x020145c0u, cur_actor, prev_actor);
    mField154 = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField154)));
    mField110 = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField110)));
    const u16 prev_flags = prev->mFlags158;
    mFlags158 = static_cast<u16>((prev_flags | 0x40u) & ~0x3u);
    auto* actor_view = reinterpret_cast<DragonActorFlagsView*>(rawPtr(mActor));
    if (((prev->mFlags158 >> 3) & 1u) == 0u) {
        actor_view->flags364 = static_cast<u32>(actor_view->flags364) | 0x20u;
        botw::abi::call<void>(0x0379a7a8u, rawPtr(mActor));
    } else {
        actor_view->flags364 = static_cast<u32>(actor_view->flags364) & ~0x20u;
        botw::abi::call<void>(0x0379a7a8u, rawPtr(mActor));
    }
    return true;
}

void DragonRoot::loadParams_() {
    botw::abi::call<void>(0x02554258u, this); // base::loadParams_
    getStaticParam(&mChemicalBulletRate_s, "ChemicalBulletRate");
    getStaticParam(&mChemicalBulletNum_s, "ChemicalBulletNum");
    getStaticParam(&mUpdraftInterval_s, "UpdraftInterval");
    getStaticParam(&mReturnTime_s, "ReturnTime");
    getStaticParam(&mBodyHitDamage_s, "BodyHitDamage");
    getStaticParam(&mBodyHitPower_s, "BodyHitPower");
    getStaticParam(&mBodyHitImpact_s, "BodyHitImpact");
    getStaticParam(&mBodyHitShieldDamage_s, "BodyHitShieldDamage");
    getStaticParam(&mOnRailDistance_s, "OnRailDistance");
    getStaticParam(&mFarDistance_s, "FarDistance");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mChemicalBulletArea_s, "ChemicalBulletArea");
    getStaticParam(&mChemicalWindArea_s, "ChemicalWindArea");
    getStaticParam(&mChemicalWindPower_s, "ChemicalWindPower");
    getStaticParam(&mChemicalWindLimitHeight_s, "ChemicalWindLimitHeight");
    getStaticParam(&mUpdraftPower_s, "UpdraftPower");
    getStaticParam(&mUpdraftTime_s, "UpdraftTime");
    getStaticParam(&mUpdraftBoost_s, "UpdraftBoost");
    getStaticParam(&mInitBackRailDistance_s, "InitBackRailDistance");
    getStaticParam(&mIsEmitChemical_s, "IsEmitChemical");
    getStaticParam(&mCommonTableName_s, "CommonTableName");
    getStaticParam(&mTsunoTableName_s, "TsunoTableName");
    getStaticParam(&mTsumeTableName_s, "TsumeTableName");
    getStaticParam(&mKibaTableName_s, "KibaTableName");
    getStaticParam(&mChemicalBulletActor_s, "ChemicalBulletActor");
    getStaticParam(&mDefaultMaterialAnmName_s, "DefaultMaterialAnmName");
    getStaticParam(&mHornAnmName_s, "HornAnmName");
    getAITreeVariable(&mCreateRailName_a, "CreateRailName");
}

bool DragonRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048baa8u, 0x1048baacu, 0x100e4000u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b8dcu, 0x1048b8d8u, 0x100e3eb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e3ea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e3e90u>>(type);
}

BOTW_EXPORT(0x02579840, &DragonRoot::reenter_);
BOTW_EXPORT(0x0257a494, &DragonRoot::loadParams_);

BOTW_EXPORT(0x0257e9ac, &DragonRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
