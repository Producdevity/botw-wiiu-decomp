// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBeamIgnite.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GanonBeamIgnite::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f58u, 0x10488f54u, 0x1005ebecu>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x1005ebdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1005ebccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1005ebbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1005ebacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005eb9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005eb8cu>>(type);
}

void GanonBeamIgnite::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02344914u, this, params);
}
void GanonBeamIgnite::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }

void GanonBeamIgnite::loadParams_() {
    botw::abi::call<void>(0x02344994u, this);
    getStaticParam(&mIgniteSpeed_s, "IgniteSpeed");
    getStaticParam(&mOffsetHeight_s, "OffsetHeight");
    getStaticParam(&mIsConnectChild_s, "IsConnectChild");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getStaticParam(&mIgniteOffset_s, "IgniteOffset");
    getStaticParam(&mIgniteRotate_s, "IgniteRotate");
    getStaticParam(&mIgniteRotSpeed_s, "IgniteRotSpeed");
    getStaticParam(&mDirMinAngle_s, "DirMinAngle");
    getStaticParam(&mDirMaxAngle_s, "DirMaxAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mIgniteActor_d, "IgniteActor");
}

void GanonBeamIgnite::calc_() {
    botw::abi::call<void>(0x0234498cu, this);
    u32 res_1 = botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x47u, 0u, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0223b6ecu, this);
}

bool GanonBeamIgnite::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x0223bd0c, &GanonBeamIgnite::calc_);
BOTW_EXPORT(0x0223c758, &GanonBeamIgnite::isFinished);
BOTW_EXPORT(0x0223bd64, &GanonBeamIgnite::loadParams_);
BOTW_EXPORT(0x0223b6e8, &GanonBeamIgnite::enter_);
BOTW_EXPORT(0x0223bd60, &GanonBeamIgnite::leave_);
BOTW_EXPORT(0x0223c7a8, &GanonBeamIgnite::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
