// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDragonIceRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using DragonIceRootTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048badcu, 0x1048bae0u, 0x100e2c90u>;
using DragonActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867c4u, 0x104867c0u, 0x100e2c70u>;

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}
#endif

} // namespace

DragonIceRoot* DragonIceRoot::construct(DragonIceRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<DragonIceRoot*>(kOperatorNew, 0x22cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02579030u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100e3498u);

    fieldAt<be<u32>>(self, 0x164u) = 0u;
    fieldAt<be<u32>>(self, 0x168u) = 0u;

    for (u32 off = 0x16cu; off <= 0x19cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    for (u32 off = 0x1a0u; off <= 0x1f0u; off += 8u)
        initSafeString(self, off);

    const u32 val_2e8c = static_cast<u32>(botw::global_at<be<u32>, 0x100e2e8cu>());
    const u32 val_2e90 = static_cast<u32>(botw::global_at<be<u32>, 0x100e2e90u>());
    fieldAt<be<u32>>(self, 0x1f8u) = 6u;
    fieldAt<be<u32>>(self, 0x1fcu) = 0u;
    fieldAt<be<u32>>(self, 0x200u) = val_2e8c;
    for (u32 off = 0x204u; off <= 0x210u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    fieldAt<be<u32>>(self, 0x214u) = val_2e8c;
    fieldAt<be<u32>>(self, 0x218u) = val_2e8c;
    fieldAt<be<u32>>(self, 0x21cu) = val_2e8c;
    fieldAt<be<u32>>(self, 0x220u) = val_2e8c;
    fieldAt<be<u32>>(self, 0x224u) = val_2e90;
    fieldAt<be<u32>>(self, 0x228u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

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

BOTW_EXPORT(0x0256f798, &DragonIceRoot::construct);
BOTW_EXPORT(0x0256fea0, &DragonIceRoot::reenter_);
BOTW_EXPORT(0x02570f68, &DragonIceRoot::loadParams_);

BOTW_EXPORT(0x02574d2c, &aiHandlePendingChildChange);

} // namespace uking::ai
