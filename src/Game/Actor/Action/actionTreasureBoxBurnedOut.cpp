// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTreasureBoxBurnedOut.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

TreasureBoxBurnedOut* TreasureBoxBurnedOut::construct(TreasureBoxBurnedOut* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = static_cast<TreasureBoxBurnedOut*>(detail::allocObject(0x60u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100b373cu);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x10));

    void* proc_link = detail::addOffset(self, 0x18);
    if (!proc_link)
        proc_link = detail::allocObject(0x0cu);
    if (proc_link)
        botw::abi::call<void>(0x0378dca0u, proc_link);

    void* sub_24 = detail::addOffset(self, 0x24);
    if (!sub_24)
        sub_24 = detail::allocObject(0x0cu);
    if (sub_24) {
        detail::writeField<u32>(sub_24, 0x00, 0u);
        detail::writeField<u32>(sub_24, 0x08, 0u);
        detail::writeField<u32>(sub_24, 0x04, 0u);
    }

    for (s32 off = 0x30; off < 0x60; off += 4) {
        const u32 word = detail::readGlobal<u32>(0x10549860u + static_cast<u32>(off - 0x2c));
        detail::writeField<u32>(self, off, word);
    }
    return self;
}

bool TreasureBoxBurnedOut::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad14u, 0x1048ad18u, 0x100b3694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3674u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3664u>>(type);
}

void TreasureBoxBurnedOut::loadParams_() {
    getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox");
    getAITreeVariable(&mDropActorName_a, "DropActorName");
    getAITreeVariable(&mSharpWeaponAddParam_a, "SharpWeaponAddParam");
}

void TreasureBoxBurnedOut::leave_() {
    botw::abi::tail_call<void>(0x0378c734u, detail::fieldPtr(this, 0x10));
}

BOTW_EXPORT(0x0242e554, &TreasureBoxBurnedOut::construct);
BOTW_EXPORT(0x0242edf8, &TreasureBoxBurnedOut::leave_);
BOTW_EXPORT(0x0242ee00, &TreasureBoxBurnedOut::loadParams_);
BOTW_EXPORT(0x0242f15c, &TreasureBoxBurnedOut::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
