// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSubAnmKnockBackShock.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SubAnmKnockBackShock::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a9f0u, 0x1048a9f4u, 0x100ab058u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048982cu, 0x10489830u, 0x100ab048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489824u, 0x10489828u, 0x100ab038u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ab028u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ab018u>>(type);
}

bool SubAnmKnockBackShock::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022c57a4u, this, heap);
}
void SubAnmKnockBackShock::calc_() { botw::abi::tail_call<void>(0x022c582cu, this); }

void SubAnmKnockBackShock::loadParams_() {
    botw::abi::call<void>(0x022c587cu, this);
    getStaticParam(&mSubASSlot_s, "SubASSlot");
    getStaticParam(&mSubAS_s, "SubAS");
    getStaticParam(&mLeaveSubAS_s, "LeaveSubAS");
}

void SubAnmKnockBackShock::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022c57a8u, this);
    detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x28);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, val_2, -1.0f);
}

void SubAnmKnockBackShock::leave_() {
    void* ptr_1 = detail::readPtr(this, 0x30);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        botw::abi::call<void>(0x022c5878u, this);
        return;
    }
    detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x30);
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
    botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, val_5, -1.0f);
    botw::abi::call<void>(0x022c5878u, this);
}

BOTW_EXPORT(0x02404424, &SubAnmKnockBackShock::enter_);
BOTW_EXPORT(0x0240448c, &SubAnmKnockBackShock::leave_);
BOTW_EXPORT(0x0240450c, &SubAnmKnockBackShock::loadParams_);
BOTW_EXPORT(0x02404420, &SubAnmKnockBackShock::init_);
BOTW_EXPORT(0x02404488, &SubAnmKnockBackShock::calc_);
BOTW_EXPORT(0x024043cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022c5750u>);
BOTW_EXPORT(0x02404648, &SubAnmKnockBackShock::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
