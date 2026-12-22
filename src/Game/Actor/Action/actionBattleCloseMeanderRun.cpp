// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseMeanderRun.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

BattleCloseMeanderRun* BattleCloseMeanderRun::construct(BattleCloseMeanderRun* self,
                                                        const InitArg* arg) {
    if (!self) {
        self = static_cast<BattleCloseMeanderRun*>(detail::allocObject(0xc0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0210da34u, self, arg);
    detail::setVtable(self, 0xc, 0x100232fcu);
    detail::writeField<u32>(self, 0x78, 0u);
    detail::writeField<u32>(self, 0x7c, 0u);
    detail::writeField<u32>(self, 0x80, 0u);

    const u32 f_zero = detail::readGlobal<u32>(0x10023278u);
    for (s32 off = 0x84; off <= 0xb8; off += 4)
        detail::writeField<u32>(self, off, f_zero);

    detail::writeField<u8>(self, 0xbc, 0u);
    detail::writeField<u8>(self, 0xbd, 0u);
    detail::writeField<u8>(self, 0xbe, 0u);
    return self;
}

void BattleCloseMeanderRun::loadParams_() {
    botw::abi::call<void>(0x020f464cu, this); // base::loadParams_
    getStaticParam(&mMeanderWidth_s, "MeanderWidth");
    getStaticParam(&mMeanderSpeed_s, "MeanderSpeed");
    getStaticParam(&mJumpUpSpeedReduceRatio_s, "JumpUpSpeedReduceRatio");
}

bool BattleCloseMeanderRun::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104878e4u, 0x104878e8u, 0x10023268u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878a8u, 0x104878a4u, 0x10023258u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a8u, 0x104877a4u, 0x10023248u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a0u, 0x1048779cu, 0x10023238u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10023228u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10023218u>>(type);
}

BOTW_EXPORT(0x0210c1c4, &BattleCloseMeanderRun::construct);
BOTW_EXPORT(0x0210c578, &BattleCloseMeanderRun::loadParams_);

BOTW_EXPORT(0x0210c344, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020f4538u>);
BOTW_EXPORT(0x0210d580, &BattleCloseMeanderRun::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
