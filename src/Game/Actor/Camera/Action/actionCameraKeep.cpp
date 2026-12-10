// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraKeep.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool CameraKeep::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc8cu, 0x104905f0u, 0x101ba410u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101ba400u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ba3f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ba3e0u>>(type);
}

bool CameraKeep::isFinished() const {
    u32 res_1 = botw::abi::call<u32>(0x02bd5618u, this);
    if (res_1 != 0) {
        return true;
    }
    u8 val_2 = detail::readField<u8>(this, 0xb);
    return ((val_2 & 1u)) != 0;
}

BOTW_EXPORT(0x02bd5804, &CameraKeep::isFinished);
BOTW_EXPORT(0x02bd59c4, &CameraKeep::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
