// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCreateEpona.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool CreateEpona::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d58u, 0x10487d5cu, 0x1002ddc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002dd38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002dd28u>>(type);
}

bool CreateEpona::init_(sead::Heap* heap) { return true; }

void CreateEpona::loadParams_() {
    getStaticParam(&mAreaSearchCharacterRadius_s, "AreaSearchCharacterRadius");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getStaticParam(&mAreaSearchRadius_s, "AreaSearchRadius");
    getStaticParam(&mCreateStartRate_s, "CreateStartRate");
}

void CreateEpona::leave_() {
    u32 val_1 = detail::readField<u32>(this, 0x140);
    if (val_1 != 0) {
        botw::abi::call<void>(0x0378c734u, detail::fieldPtr(this, 0x140));
        u32 val_2 = detail::readField<u32>(this, 0x148);
        if (val_2 == 0) {
            return;
        }
        auto* gval_3 = detail::readGlobalPtr(0x1046fe50u);
        botw::abi::call<void>(0x03479bc8u, gval_3, val_2);
        return;
    } else {
        u8 val_4 = detail::readField<u8>(this, 0x144);
        if (val_4 == 0) {
            u32 val_5 = detail::readField<u32>(this, 0x148);
            if (val_5 == 0) {
                return;
            }
            auto* gval_6 = detail::readGlobalPtr(0x1046fe50u);
            botw::abi::call<void>(0x03479bc8u, gval_6, val_5);
            return;
        } else {
            botw::abi::call<void>(0x0378c734u, detail::fieldPtr(this, 0x140));
            u32 val_7 = detail::readField<u32>(this, 0x148);
            if (val_7 == 0) {
                return;
            }
            auto* gval_8 = detail::readGlobalPtr(0x1046fe50u);
            botw::abi::call<void>(0x03479bc8u, gval_8, val_7);
            return;
        }
    }
}

BOTW_EXPORT(0x0214c93c, &CreateEpona::leave_);
BOTW_EXPORT(0x0214cddc, &CreateEpona::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0214c008, &CreateEpona::init_);
BOTW_EXPORT(0x0214c99c, &CreateEpona::loadParams_);

} // namespace uking::action
