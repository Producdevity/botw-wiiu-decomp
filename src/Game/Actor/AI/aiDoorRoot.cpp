// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDoorRoot.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

DoorRoot* DoorRoot::construct(DoorRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<DoorRoot*>(detail::allocObject(0x90u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100e21e4u);

    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    for (s32 off = 0x28; off < 0x50; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0x50, 0u);
    detail::writeField<u32>(self, 0x54, 0u);

    detail::writeGuestPtr(self, 0x78, 0x100e20ccu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x58));
    detail::writeField<u32>(self, 0x64, 0xffffffffu);
    detail::writeField<u32>(self, 0x68, 0xffffffffu);
    detail::writeField<u32>(self, 0x6c, 0u);
    detail::writeField<u32>(self, 0x70, 0u);
    detail::writeField<u8>(self, 0x74, 0u);
    detail::writeGuestPtr(self, 0x78, 0x101ad020u);
    detail::writeField<u32>(self, 0x7c, 0x01800005u);
    detail::writeField<u8>(self, 0x80, 0u);
    detail::writeGuestPtr(self, 0x78, 0x101ad478u);

    const u32 f_val = detail::readGlobal<u32>(0x100e20ecu);
    detail::writeField<u32>(self, 0x84, f_val);
    detail::writeField<u32>(self, 0x88, f_val);
    detail::writeField<u32>(self, 0x8c, f_val);
    return self;
}

bool DoorRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba8cu, 0x1048ba88u, 0x100e20acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e209cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e208cu>>(type);
}

void DoorRoot::loadParams_() {
    getStaticParam(&mCloseWaitFrame_s, "CloseWaitFrame");
    getStaticParam(&mIsCheckBack_s, "IsCheckBack");
    getStaticParam(&mOpen_L_AS_s, "Open_L_AS");
    getStaticParam(&mOpen_R_AS_s, "Open_R_AS");
    getStaticParam(&mClose_L_AS_s, "Close_L_AS");
    getStaticParam(&mClose_R_AS_s, "Close_R_AS");
    getMapUnitParam(&mNpcCanOpenFlag_m, "NpcCanOpenFlag");
    getAITreeVariable(&mIsOpenDoor_a, "IsOpenDoor");
    getAITreeVariable(&mIsOpenToInside_a, "IsOpenToInside");
}

BOTW_EXPORT(0x0256b6a0, &DoorRoot::construct);
BOTW_EXPORT(0x0256cb8c, &DoorRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0256c594, &DoorRoot::loadParams_);

} // namespace uking::ai
