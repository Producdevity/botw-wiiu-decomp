// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRodMagicPhysBall.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

RodMagicPhysBall* RodMagicPhysBall::construct(RodMagicPhysBall* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<RodMagicPhysBall*>(detail::allocObject(0x128u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02140350u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10096a14u);

    detail::writeGuestPtr(self, 0x7c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x80, 0x10263910u);
    detail::writeField<u32>(self, 0x84, 0u);
    detail::writeField<u32>(self, 0x88, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x8c));
    botw::abi::call<void>(0x02b048e4u, detail::addOffset(self, 0x98));
    detail::writeField<u8>(self, 0xf4, 0u);
    detail::writeField<u8>(self, 0xf5, 0u);
    for (s32 off = 0xf8; off < 0x118; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x10096970u);
    detail::writeField<u32>(self, 0x118, f_val);
    detail::writeField<u32>(self, 0x11c, f_val);
    detail::writeField<u32>(self, 0x120, f_val);
    detail::writeField<u8>(self, 0x124, 0u);
    for (s32 i = 0; i < 3; ++i)
        detail::writeField<u8>(self, 0x125 + i, 0u);
    return self;
}

void RodMagicPhysBall::loadParams_() {
    botw::abi::call<void>(0x021405e4u, this); // base::loadParams_
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getStaticParam(&mChemicalType_s, "ChemicalType");
    getStaticParam(&mBgCheckHeight_s, "BgCheckHeight");
}

bool RodMagicPhysBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a374u, 0x1048a370u, 0x100968e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c60u, 0x10487c64u, 0x100968c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c40u, 0x10487c44u, 0x100968b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x100968a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10096890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10096880u>>(type);
}

void RodMagicPhysBall::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0xf4);
    if (val_1 == 0) {
        botw::abi::call<void>(0x021405e0u, this);
        return;
    }
    botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
    botw::abi::call<void>(0x021405e0u, this);
}

BOTW_EXPORT(0x0238dbd4, &RodMagicPhysBall::construct);
BOTW_EXPORT(0x0238f574, &RodMagicPhysBall::leave_);
BOTW_EXPORT(0x0238f5bc, &RodMagicPhysBall::loadParams_);

BOTW_EXPORT(0x0238fa60, &RodMagicPhysBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
