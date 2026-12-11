// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDragonIceRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using DragonIceRootTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048badcu, 0x1048bae0u, 0x100e2c90u>;
using DragonActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867c4u, 0x104867c0u, 0x100e2c70u>;

} // namespace

bool DragonIceRoot::reenter_(ksys::act::ai::ActionBase* other) {
    if (botw::abi::call<u32>(0x02579840u, this, other, 1u) == 0u)
        return false;
    auto* prev = reinterpret_cast<DragonIceRoot*>(dynamicCast<DragonIceRootTypeNode>(other, 0xcu));
    if (prev == nullptr)
        return false;
    void* prev_actor = dynamicCast<DragonActorTypeNode>(rawPtr(prev->mActor), 0xe8u);
    if (prev_actor == nullptr)
        return false;
    void* cur_actor = dynamicCast<DragonActorTypeNode>(rawPtr(mActor), 0xe8u);
    if (cur_actor == nullptr)
        return false;
    mField218 = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField218)));
    mField21c = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField21c)));
    mField220 = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField220)));
    mField224 = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField224)));
    return true;
}

void DragonIceRoot::loadParams_() {
    botw::abi::call<void>(0x0257a494u, this); // uking::ai::DragonRoot::loadParams_
    getStaticParam(&mGrudgeBulletMaxNum_s, "GrudgeBulletMaxNum");
    getStaticParam(&mGrudgeBulletMinInterval_s, "GrudgeBulletMinInterval");
    getStaticParam(&mGrudgeSmokeTime_s, "GrudgeSmokeTime");
    getStaticParam(&mGrudgeEventRail_pre1stSpeed_s, "GrudgeEventRail_pre1stSpeed");
    getStaticParam(&mGrudgeEventRail_1stSpeed_s, "GrudgeEventRail_1stSpeed");
    getStaticParam(&mGrudgeEventRail_pre2ndSpeed_s, "GrudgeEventRail_pre2ndSpeed");
    getStaticParam(&mGrudgeEventRail_2ndSpeed_s, "GrudgeEventRail_2ndSpeed");
    getStaticParam(&mGrudgeEventRail_pre3rdSpeed_s, "GrudgeEventRail_pre3rdSpeed");
    getStaticParam(&mGrudgeEventRail_3rdSpeed_s, "GrudgeEventRail_3rdSpeed");
    getStaticParam(&mGrudgeEventRail_preEndSpeed_s, "GrudgeEventRail_preEndSpeed");
    getStaticParam(&mGrudgeEventRail_EndSpeed_s, "GrudgeEventRail_EndSpeed");
    getStaticParam(&mGrudgeEventRail_ReturnSpeed_s, "GrudgeEventRail_ReturnSpeed");
    getStaticParam(&mGrudgeBulletRate_s, "GrudgeBulletRate");
    getStaticParam(&mGrudgeEventRail_Start_s, "GrudgeEventRail_Start");
    getStaticParam(&mGrudgeEventRail_pre1st_s, "GrudgeEventRail_pre1st");
    getStaticParam(&mGrudgeEventRail_1st_s, "GrudgeEventRail_1st");
    getStaticParam(&mGrudgeEventRail_pre2nd_s, "GrudgeEventRail_pre2nd");
    getStaticParam(&mGrudgeEventRail_2nd_s, "GrudgeEventRail_2nd");
    getStaticParam(&mGrudgeEventRail_pre3rd_s, "GrudgeEventRail_pre3rd");
    getStaticParam(&mGrudgeEventRail_3rd_s, "GrudgeEventRail_3rd");
    getStaticParam(&mGrudgeEventRail_preEnd_s, "GrudgeEventRail_preEnd");
    getStaticParam(&mGrudgeEventRail_End_s, "GrudgeEventRail_End");
    getStaticParam(&mGrudgeEventRail_ReturnToSky_s, "GrudgeEventRail_ReturnToSky");
    getStaticParam(&mGrudgeBulletActorName_s, "GrudgeBulletActorName");
}

BOTW_EXPORT(0x0256fea0, &DragonIceRoot::reenter_);
BOTW_EXPORT(0x02570f68, &DragonIceRoot::loadParams_);

BOTW_EXPORT(0x02574d2c, &aiHandlePendingChildChange);

} // namespace uking::ai
