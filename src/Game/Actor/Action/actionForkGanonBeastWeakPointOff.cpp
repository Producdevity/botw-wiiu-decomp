// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastWeakPointOff.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkGanonBeastWeakPointOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b48u, 0x10488b4cu, 0x10053d60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488b30u, 0x10488b34u, 0x10053d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10053d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10053d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10053d10u>>(type);
}

bool ForkGanonBeastWeakPointOff::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022092c0u, this, heap);
}
void ForkGanonBeastWeakPointOff::calc_() { botw::abi::tail_call<void>(0x022093e4u, this); }
void ForkGanonBeastWeakPointOff::leave_() { botw::abi::tail_call<void>(0x022094c4u, this); }
void ForkGanonBeastWeakPointOff::loadParams_() { botw::abi::tail_call<void>(0x022094c8u, this); }

void ForkGanonBeastWeakPointOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022092c4u, this);
    void* ptr_1 = detail::readPtr(this, 0x20);
    auto* gval_2 = detail::readGlobalPtr(0x10488b20u);
    u32 val_3 = detail::readField<u32>(ptr_1, 0x0);
    if (gval_2 != nullptr) {
        if (val_3 == 0) {
            void* ptr_4 = detail::readPtr(this, 0x1c);
            detail::writeField<u8>(ptr_4, 0x0, static_cast<u8>(0u));
            return;
        }
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc,
                                         detail::globalPtr(0x10488b24u));
        if (res_5 == 0) {
            void* ptr_6 = detail::readPtr(this, 0x1c);
            detail::writeField<u8>(ptr_6, 0x0, static_cast<u8>(0u));
            return;
        }
        if (val_3 == 0) {
            void* ptr_7 = detail::readPtr(this, 0x1c);
            detail::writeField<u8>(ptr_7, 0x0, static_cast<u8>(0u));
            return;
        }
        detail::writeField<u32>(detail::globalPtr(val_3), 0x4, static_cast<u32>(0u));
        void* ptr_8 = detail::readPtr(this, 0x1c);
        detail::writeField<u8>(ptr_8, 0x0, static_cast<u8>(0u));
        return;
    } else {
        detail::writeGlobal<u32>(0x10488b20u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10488b24u, static_cast<u32>(0x10053d40u));
        if (val_3 == 0) {
            void* ptr_9 = detail::readPtr(this, 0x1c);
            detail::writeField<u8>(ptr_9, 0x0, static_cast<u8>(0u));
            return;
        }
        u32 res_10 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc,
                                          detail::globalPtr(0x10488b24u));
        if (res_10 == 0) {
            void* ptr_11 = detail::readPtr(this, 0x1c);
            detail::writeField<u8>(ptr_11, 0x0, static_cast<u8>(0u));
            return;
        }
        if (val_3 == 0) {
            void* ptr_12 = detail::readPtr(this, 0x1c);
            detail::writeField<u8>(ptr_12, 0x0, static_cast<u8>(0u));
            return;
        }
        detail::writeField<u32>(detail::globalPtr(val_3), 0x4, static_cast<u32>(0u));
        void* ptr_13 = detail::readPtr(this, 0x1c);
        detail::writeField<u8>(ptr_13, 0x0, static_cast<u8>(0u));
        return;
    }
}

BOTW_EXPORT(0x0220bedc, &ForkGanonBeastWeakPointOff::enter_);
BOTW_EXPORT(0x0220bed8, &ForkGanonBeastWeakPointOff::init_);
BOTW_EXPORT(0x0220bf88, &ForkGanonBeastWeakPointOff::calc_);
BOTW_EXPORT(0x0220bf8c, &ForkGanonBeastWeakPointOff::leave_);
BOTW_EXPORT(0x0220bf90, &ForkGanonBeastWeakPointOff::loadParams_);
BOTW_EXPORT(0x0220be84, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0220926cu>);
BOTW_EXPORT(0x0220c084, &ForkGanonBeastWeakPointOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
