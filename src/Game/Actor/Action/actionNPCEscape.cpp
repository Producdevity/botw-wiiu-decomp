// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCEscape.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void NPCEscape::loadParams_() {
    botw::abi::call<void>(0x03116c8cu, this); // uking::action::RandomMoveAction::loadParams_
    getStaticParam(&mWallHitTime_s, "WallHitTime");
    getStaticParam(&mStopTime_s, "StopTime");
    getStaticParam(&mMaxDistance_s, "MaxDistance");
    getStaticParam(&mMinDistance_s, "MinDistance");
    getStaticParam(&mAngularRange_s, "AngularRange");
    getStaticParam(&mVerticalEscapeSpeed_s, "VerticalEscapeSpeed");
    getStaticParam(&mIsTurnToTargetPos_s, "IsTurnToTargetPos");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

bool NPCEscape::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cf4u, 0x10489cf0u, 0x10082df0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881d4u, 0x104881d0u, 0x10082dc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10082da0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082d90u>>(type);
}

bool NPCEscape::init_(sead::Heap* heap) {
    (void)heap;
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u32>(this, 0x68, static_cast<u32>(0u));
            return true;
        } else {
            u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_2 != 0) {
                detail::writePtr(this, 0x68, detail::ptrOf(mActor));
                return true;
            }
            detail::writeField<u32>(this, 0x68, static_cast<u32>(0u));
            return true;
        }
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x10082de0u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u32>(this, 0x68, static_cast<u32>(0u));
            return true;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_3 != 0) {
                detail::writePtr(this, 0x68, detail::ptrOf(mActor));
                return true;
            }
            detail::writeField<u32>(this, 0x68, static_cast<u32>(0u));
            return true;
        }
    }
}

BOTW_EXPORT(0x02312594, &NPCEscape::init_);
BOTW_EXPORT(0x023136bc, &NPCEscape::loadParams_);

BOTW_EXPORT(0x02312540, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02313da0, &NPCEscape::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
