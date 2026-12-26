// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSeqPunchByASEvent.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SeqPunchByASEvent::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a178u, 0x1048a17cu, 0x1009974cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1009973cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1009972cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009971cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009970cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100996fcu>>(type);
}

void SeqPunchByASEvent::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mIsHammer_s, "IsHammer");
    getStaticParam(&mASName_s, "ASName");
}

void SeqPunchByASEvent::calc_() {
    botw::abi::call<void>(0x0234565cu, this);
    botw::abi::call<void>(0x02b55550u, detail::fieldPtr(this, 0x28));
}

void SeqPunchByASEvent::leave_() {
    botw::abi::call<void>(0x023fec98u, this);
    botw::abi::call<void>(0x02b5570cu, detail::fieldPtr(this, 0x28));
}

bool SeqPunchByASEvent::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x0239d544, &SeqPunchByASEvent::calc_);
BOTW_EXPORT(0x0239d578, &SeqPunchByASEvent::leave_);
BOTW_EXPORT(0x0239d7b8, &SeqPunchByASEvent::isFinished);
BOTW_EXPORT(0x0239d5ac, &SeqPunchByASEvent::loadParams_);
BOTW_EXPORT(0x0239d808, &SeqPunchByASEvent::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
