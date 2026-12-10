// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelRodeo.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool LynelRodeo::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a10u, 0x10489a14u, 0x1007b320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b310u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b300u>>(type);
}

bool LynelRodeo::init_(sead::Heap* heap) { return true; }

void LynelRodeo::loadParams_() {
    getStaticParam(&mForwardSpeed_s, "ForwardSpeed");
    getStaticParam(&mSideSpeed_s, "SideSpeed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mTurnCheckAngleStep_s, "TurnCheckAngleStep");
}

void LynelRodeo::leave_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x41c);
    if (res_1 == 0) {
        u32 res_2 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
        if (res_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x0344a2c8u, res_2, 0.0f);
        botw::abi::call<void>(0x0344a2b8u, res_2, 1.0f);
        return;
    } else {
        botw::abi::call<void>(0x032fdfbcu, (res_1 + 8u), 0u);
        u32 res_3 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
        if (res_3 == 0) {
            return;
        }
        botw::abi::call<void>(0x0344a2c8u, res_3, 0.0f);
        botw::abi::call<void>(0x0344a2b8u, res_3, 1.0f);
        return;
    }
}

BOTW_EXPORT(0x022ee72c, &LynelRodeo::leave_);
BOTW_EXPORT(0x022ee954, &LynelRodeo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022ee518, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ee56c, &LynelRodeo::init_);
BOTW_EXPORT(0x022ee7ac, &LynelRodeo::loadParams_);

} // namespace uking::action
