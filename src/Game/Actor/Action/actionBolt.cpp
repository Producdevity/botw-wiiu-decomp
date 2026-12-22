// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBolt.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct BoltMsgPayload {
    be<u32> mWords[4]{};
};
BOTW_CHECK_SIZE(BoltMsgPayload, 0x10);

} // namespace

Bolt* Bolt::construct(Bolt* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<Bolt*>(detail::allocObject(0x44u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x10026b1cu);
    detail::writeField<u32>(self, 0x10, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x14));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x20));
    detail::writeField<u32>(self, 0x2c, 0xffffffffu);
    detail::writeField<u32>(self, 0x30, 0xffffffffu);
    detail::writeField<u32>(self, 0x34, 0u);
    detail::writeField<u32>(self, 0x38, 0u);
    detail::writeField<u8>(self, 0x3c, 0u);
    detail::writeField<u32>(self, 0x40, 0x10026adcu);
    return self;
}

bool Bolt::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a58u, 0x10487a5cu, 0x10026accu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10026a8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10026a7cu>>(type);
}

bool Bolt::init_(sead::Heap* heap) { return true; }

void Bolt::leave_() {}

void Bolt::loadParams_() { getMapUnitParam(&mIsNoBindAlive_m, "IsNoBindAlive"); }

bool Bolt::handleMessage_(const ksys::Message& message) {
    if (static_cast<u8>(mHasMsg) != 0)
        return false;
    const auto* msg_type = detail::vcallAt<const be<u32>*>(&message, 0x00, 0x24);
    if (static_cast<u32>(*msg_type) != 0x0800002au)
        return false;
    mHasMsg = 1;
    const auto* payload = detail::vcallAt<const BoltMsgPayload*>(&message, 0x00, 0x14);
    for (s32 i = 0; i < 4; ++i) {
        mMsgData[i] = static_cast<u32>(payload->mWords[i]);
    }
    return true;
}

BOTW_EXPORT(0x0211cca8, &Bolt::construct);
BOTW_EXPORT(0x0211d2d8, &Bolt::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0211ce64, &Bolt::init_);
BOTW_EXPORT(0x0211d0e8, &Bolt::leave_);
BOTW_EXPORT(0x0211d0ec, &Bolt::loadParams_);
BOTW_EXPORT(0x0211d12c, &Bolt::handleMessage_);

} // namespace uking::action
