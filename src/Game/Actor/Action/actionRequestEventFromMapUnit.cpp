// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRequestEventFromMapUnit.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool RequestEventFromMapUnit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2e8u, 0x1048a2ecu, 0x10095018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10095008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10094ff8u>>(type);
}

bool RequestEventFromMapUnit::init_(sead::Heap* heap) { return true; }

void RequestEventFromMapUnit::leave_() {}

void RequestEventFromMapUnit::loadParams_() {
    getStaticParam(&mIsWaitStartEvent_s, "IsWaitStartEvent");
    getStaticParam(&mASKey_s, "ASKey");
    getMapUnitParam(&mEventFlowName_m, "EventFlowName");
    getMapUnitParam(&mEventFlowEntryName_m, "EventFlowEntryName");
}

void RequestEventFromMapUnit::enter_(ksys::act::ai::InlineParamPack* params) {
    void* ptr_1 = detail::readPtr(this, 0x14);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mASKey_s, 0x4, 0x1c, params);
    u32 val_4 = detail::readField<u32>(this, 0x14);
    botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, 0u, -1.0f);
}

void RequestEventFromMapUnit::calc_() {
    botw::abi::call<void>(0x02ddf744u, detail::ptrOf(mActor), &mEventFlowName_m,
                          &mEventFlowEntryName_m, 1u, 0u);
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsWaitStartEvent_s), 0x0);
    if (val_1 == 0) {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
        if (res_2 == 0) {
            return;
        }
        detail::setFinished(this);
        return;
    } else {
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xfc);
        if (val_3 != 0) {
            auto* gval_4 = detail::readGlobalPtr(0x1046d3acu);
            if (gval_4 == nullptr) {
                return;
            }
            u32 res_5 = botw::abi::call<u32>(0x031cb6fcu, gval_4, &mEventFlowName_m,
                                             &mEventFlowEntryName_m);
            if (res_5 == 0) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x4fc);
            if (val_6 == 0) {
                return;
            }
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
            if ((val_7 & 0x20000u) == 0u) {
                return;
            }
            auto* gval_8 = detail::readGlobalPtr(0x1046d3acu);
            if (gval_8 == nullptr) {
                return;
            }
            u32 res_9 = botw::abi::call<u32>(0x031cb6fcu, gval_8, &mEventFlowName_m,
                                             &mEventFlowEntryName_m);
            if (res_9 == 0) {
                return;
            }
            detail::setFinished(this);
            return;
        }
    }
}

BOTW_EXPORT(0x02385714, &RequestEventFromMapUnit::enter_);
BOTW_EXPORT(0x02385788, &RequestEventFromMapUnit::calc_);
BOTW_EXPORT(0x023860b8, &RequestEventFromMapUnit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023856b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0238570c, &RequestEventFromMapUnit::init_);
BOTW_EXPORT(0x02385848, &RequestEventFromMapUnit::leave_);
BOTW_EXPORT(0x0238584c, &RequestEventFromMapUnit::loadParams_);

} // namespace uking::action
