// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBindOff.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void BindOff::loadParams_() { getAITreeVariable(&mEventBindUnit_a, "EventBindUnit"); }

bool BindOff::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a18u, 0x10487a1cu, 0x10025d00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10025cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10025ce0u>>(type);
}

void BindOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* gval_1 = detail::readGlobalPtr(0x10487678u);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mEventBindUnit_a), 0x0);
    if (gval_1 != nullptr) {
        if (val_2 == 0) {
            detail::setFinished(this);
            return;
        }
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0x0, 0xc,
                                         detail::globalPtr(0x1048767cu));
        if (res_3 == 0) {
            detail::setFinished(this);
            return;
        }
        if (val_2 == 0) {
            detail::setFinished(this);
            return;
        }
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x4);
        if (val_4 == 0) {
            detail::setFinished(this);
            return;
        }
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        detail::writeField<u32>(detail::globalPtr(val_2), 0x4, static_cast<u32>(0u));
        detail::setFinished(this);
        return;
    } else {
        detail::writeGlobal<u32>(0x10487678u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x1048767cu, static_cast<u32>(0x10025d10u));
        if (val_2 == 0) {
            detail::setFinished(this);
            return;
        }
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0x0, 0xc,
                                         detail::globalPtr(0x1048767cu));
        if (res_5 == 0) {
            detail::setFinished(this);
            return;
        }
        if (val_2 == 0) {
            detail::setFinished(this);
            return;
        }
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_2), 0x4);
        if (val_6 == 0) {
            detail::setFinished(this);
            return;
        }
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        detail::writeField<u32>(detail::globalPtr(val_2), 0x4, static_cast<u32>(0u));
        detail::setFinished(this);
        return;
    }
}

BOTW_EXPORT(0x02118614, &BindOff::enter_);
BOTW_EXPORT(0x0211854c, &constructAction<BindOff, 0x10025d38u>);
BOTW_EXPORT(0x021185b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021186d0, &BindOff::loadParams_);
BOTW_EXPORT(0x021187f0, &BindOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
