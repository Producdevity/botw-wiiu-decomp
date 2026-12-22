// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastHeadBarrier.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

ForkGanonBeastHeadBarrier* ForkGanonBeastHeadBarrier::construct(ForkGanonBeastHeadBarrier* self,
                                                                const InitArg* arg) {
    if (!self) {
        self = static_cast<ForkGanonBeastHeadBarrier*>(detail::allocObject(0x50u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10053504u);

    for (s32 off = 0x10; off <= 0x20; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 actor_addr = detail::readField<u32>(self, 0x00);
    detail::writeField<u32>(self, 0x24, actor_addr + 0x3d4u);
    detail::writeField<u8>(self, 0x2c, 0u);
    detail::writeGuestPtr(self, 0x30, 0x10053454u);
    detail::writeField<u32>(self, 0x28, 0x080000a9u);
    detail::writeGuestPtr(self, 0x30, 0x1005346cu);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x34));
    detail::writeField<u32>(self, 0x40, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x44, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x48, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x4c, 0u);
    return self;
}

bool ForkGanonBeastHeadBarrier::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b14u, 0x10488b10u, 0x10053484u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10053434u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10053424u>>(type);
}

bool ForkGanonBeastHeadBarrier::init_(sead::Heap* heap) { return true; }

void ForkGanonBeastHeadBarrier::leave_() {}

void ForkGanonBeastHeadBarrier::loadParams_() {
    getStaticParam(&mBarrierRad_s, "BarrierRad");
    getStaticParam(&mBarrierFront_s, "BarrierFront");
    getStaticParam(&mBarrierBack_s, "BarrierBack");
    getStaticParam(&mBarrierHeight_s, "BarrierHeight");
    getStaticParam(&mBarrierHeightMax_s, "BarrierHeightMax");
}

void ForkGanonBeastHeadBarrier::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x022086e0, &ForkGanonBeastHeadBarrier::construct);
BOTW_EXPORT(0x022088b8, &ForkGanonBeastHeadBarrier::enter_);
BOTW_EXPORT(0x022090c8, &ForkGanonBeastHeadBarrier::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022088b0, &ForkGanonBeastHeadBarrier::init_);
BOTW_EXPORT(0x02208ce4, &ForkGanonBeastHeadBarrier::leave_);
BOTW_EXPORT(0x02208ce8, &ForkGanonBeastHeadBarrier::loadParams_);

} // namespace uking::action
