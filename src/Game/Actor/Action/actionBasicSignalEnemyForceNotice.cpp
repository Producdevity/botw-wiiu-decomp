// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBasicSignalEnemyForceNotice.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

BasicSignalEnemyForceNotice*
BasicSignalEnemyForceNotice::construct(BasicSignalEnemyForceNotice* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<BasicSignalEnemyForceNotice*>(detail::allocObject(0x60u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02106f04u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10021f7cu);
    detail::writeField<u32>(self, 0x14, 0u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    void* sub18 = detail::addOffset(self, 0x18);
    detail::writeField<u32>(sub18, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(sub18, 0x4, 0x08000006u);
    detail::writeField<u8>(sub18, 0x8, 0u);
    detail::writeGuestPtr(sub18, 0xc, 0x10021f30u);

    void* sub28 = detail::addOffset(sub18, 0x10);
    botw::abi::call<void>(0x0378dca0u, sub28);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(sub28, 0x0c));
    detail::writeField<u32>(sub28, 0x18, 0x7fffffffu);
    detail::writeField<u32>(sub28, 0x1c, 0u);
    detail::writeField<u32>(sub28, 0x20, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(sub28, 0x24, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(sub28, 0x28, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(sub28, 0x2c, 0u);
    detail::writeField<u32>(sub28, 0x30, 0u);

    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10021f58u));
    return self;
}

bool BasicSignalEnemyForceNotice::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048788cu, 0x10487890u, 0x10021f48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487874u, 0x10487878u, 0x10021ef8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10021ee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10021ed8u>>(type);
}

bool BasicSignalEnemyForceNotice::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02106fc4u, this, heap);
}
void BasicSignalEnemyForceNotice::calc_() { botw::abi::tail_call<void>(0x02107000u, this); }
void BasicSignalEnemyForceNotice::leave_() { botw::abi::tail_call<void>(0x021070c0u, this); }

void BasicSignalEnemyForceNotice::loadParams_() {
    botw::abi::call<void>(0x021070c4u, this);
    getStaticParam(&mInterval_s, "Interval");
}

void BasicSignalEnemyForceNotice::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02106fccu, this);
    detail::writeField<f32>(this, 0x5c, 0.0f);
}

BOTW_EXPORT(0x02106774, &BasicSignalEnemyForceNotice::construct);
BOTW_EXPORT(0x02106984, &BasicSignalEnemyForceNotice::enter_);
BOTW_EXPORT(0x021069c4, &BasicSignalEnemyForceNotice::loadParams_);
BOTW_EXPORT(0x02106980, &BasicSignalEnemyForceNotice::init_);
BOTW_EXPORT(0x021069bc, &BasicSignalEnemyForceNotice::calc_);
BOTW_EXPORT(0x021069c0, &BasicSignalEnemyForceNotice::leave_);
BOTW_EXPORT(0x02106e00, &BasicSignalEnemyForceNotice::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
