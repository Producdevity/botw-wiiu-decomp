// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCreateEpona.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

CreateEpona* CreateEpona::construct(CreateEpona* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CreateEpona*>(detail::allocObject(0x14cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1002df0cu);

    for (s32 off = 0x10; off < 0x20; off += 4)
        detail::writeField<u32>(self, off, 0u);

    botw::abi::call<void>(0x02022554u, detail::addOffset(self, 0x20), 0x120u);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    for (s32 off = 0x28; off < 0x100; ++off)
        detail::writeField<u8>(self, off, 0u);
    detail::writeField<u32>(self, 0x100, 0u);

    detail::writeField<u32>(self, 0x104, detail::guestAddrOf(detail::addOffset(self, 0x110)));
    detail::writeGuestPtr(self, 0x108, 0x10263910u);
    detail::writeField<u32>(self, 0x10c, 0x30u);
    detail::writeGuestPtr(self, 0x108, 0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, detail::addOffset(self, 0x104));
    detail::writeGuestPtr(self, 0x108, 0x1002dd58u);
    detail::writeField<u8>(self, 0x110, detail::readGlobal<u8>(0x10263a00u));
    detail::writeGuestPtr(self, 0x108, 0x1002dd88u);

    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x140));
    detail::writeField<u32>(self, 0x148, 0u);
    return self;
}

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

BOTW_EXPORT(0x0214bdb8, &CreateEpona::construct);
BOTW_EXPORT(0x0214c93c, &CreateEpona::leave_);
BOTW_EXPORT(0x0214cddc, &CreateEpona::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0214c008, &CreateEpona::init_);
BOTW_EXPORT(0x0214c99c, &CreateEpona::loadParams_);

} // namespace uking::action
