// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLevelFlyRise.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void LevelFlyRise::loadParams_() {
    getStaticParam(&mHeight_s, "Height");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool LevelFlyRise::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489970u, 0x1048996cu, 0x1007958cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007957cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007956cu>>(type);
}

void LevelFlyRise::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x74), res_1);
}

BOTW_EXPORT(0x022e4148, &LevelFlyRise::leave_);
BOTW_EXPORT(0x022e4184, &LevelFlyRise::loadParams_);
BOTW_EXPORT(0x022e434c, &LevelFlyRise::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
