// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDungeonRotateGyro.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DungeonRotateGyro::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048809cu, 0x10488098u, 0x10036614u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10036604u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100365f4u>>(type);
}

void DungeonRotateGyro::loadParams_() {
    getStaticParam(&mSlerpRatio_s, "SlerpRatio");
    getStaticParam(&mIsUseInstParamSlerpRatio_s, "IsUseInstParamSlerpRatio");
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
    getMapUnitParam(&mGyroSlerpRatio_m, "GyroSlerpRatio");
}

bool DungeonRotateGyro::init_(sead::Heap* heap) {
    void* obj_1 = botw::abi::call<void*>(0x0308e5a0u, 8u, heap, 4u);
    if (obj_1 == nullptr) {
        detail::writePtr(this, 0xdc, obj_1);
        return true;
    }
    detail::writeField<u32>(obj_1, 0x4, static_cast<u32>(0u));
    detail::writeField<u32>(obj_1, 0x0, static_cast<u32>(0u));
    detail::writePtr(this, 0xdc, obj_1);
    return true;
}

BOTW_EXPORT(0x021781ac, &DungeonRotateGyro::init_);
BOTW_EXPORT(0x021794bc, &DungeonRotateGyro::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02179114, &DungeonRotateGyro::loadParams_);

} // namespace uking::action
