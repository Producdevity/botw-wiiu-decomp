// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionItemAmiiboCreateFromDropTable.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

ItemAmiiboCreateFromDropTable*
ItemAmiiboCreateFromDropTable::construct(ItemAmiiboCreateFromDropTable* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<ItemAmiiboCreateFromDropTable*>(detail::allocObject(0x8c0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100732c0u);

    for (s32 off = 0x10; off <= 0x50; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x54; off < 0x94; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0x94, 0u);

    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x98), 8u, 0xcu, 0x022b542cu);
    for (s32 off = 0xf8; off < 0x110; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeField<u8>(self, 0x110, 0u);
    detail::writeField<u8>(self, 0x111, 0u);
    detail::writeField<u8>(self, 0x112, 0u);

    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x114), 3u, 0x98u, 0x022b549cu);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x2dc), 3u, 0xd8u, 0x022b5610u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x564), 2u, 0xd8u, 0x022b5610u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x714), 0x32u, 8u, 0x022b4a94u);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x8a8));

    detail::writeField<u8>(self, 0x8b0, 0u);
    detail::writeField<u8>(self, 0x8b1, 0u);
    detail::writeField<u32>(self, 0x8b4, 0u);
    detail::writeField<u32>(self, 0x8b8, detail::readGlobal<u32>(0x10072e20u));
    detail::writeField<u8>(self, 0x8bc, 0u);
    detail::writeField<u8>(self, 0x8bd, 0u);
    detail::writeField<u8>(self, 0x8be, 1u);

    const u32 g_db0 = detail::readGlobal<u32>(0x10549db0u);
    const u32 g_db4 = detail::readGlobal<u32>(0x10549db4u);
    for (s32 i = 0; i < 0x32; ++i) {
        detail::writeField<u32>(self, 0x714 + i * 8, g_db0);
        detail::writeField<u32>(self, 0x714 + i * 8 + 4, g_db4);
    }

    botw::abi::call<void>(0x022adc20u, self);
    return self;
}

bool ItemAmiiboCreateFromDropTable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896ecu, 0x104896e8u, 0x10072d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10072c30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10072c20u>>(type);
}

void ItemAmiiboCreateFromDropTable::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x8bd);
    if (val_1 != 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(this, 0x8b4);
    botw::abi::tail_call<void>(0x0348ec20u, val_2);
}

BOTW_EXPORT(0x022adf20, &ItemAmiiboCreateFromDropTable::construct);
BOTW_EXPORT(0x022b3704, &ItemAmiiboCreateFromDropTable::leave_);
BOTW_EXPORT(0x022b5370, &ItemAmiiboCreateFromDropTable::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
