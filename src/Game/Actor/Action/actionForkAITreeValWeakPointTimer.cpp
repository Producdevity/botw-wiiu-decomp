// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAITreeValWeakPointTimer.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkAITreeValWeakPointTimer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887d4u, 0x104887d8u, 0x1004ae58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1004ae48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004ae38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004ae28u>>(type);
}

bool ForkAITreeValWeakPointTimer::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}
void ForkAITreeValWeakPointTimer::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkAITreeValWeakPointTimer::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this);
    getStaticParam(&mTimer_s, "Timer");
    getAITreeVariable(&mWeakPointCounter_a, "WeakPointCounter");
}

void ForkAITreeValWeakPointTimer::calc_() {
    botw::abi::call<void>(0x0221da14u, this);
    auto* gval_1 = detail::readGlobalPtr(0x104887c4u);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mWeakPointCounter_a), 0x0);
    if (gval_1 != nullptr) {
        if (val_2 == 0) {
            detail::setFailed(this);
            return;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0x0, 0xc,
                                             detail::globalPtr(0x104887c8u));
            if (res_3 == 0) {
                detail::setFailed(this);
                return;
            } else {
                if (val_2 == 0) {
                    detail::setFailed(this);
                    return;
                } else {
                    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x4);
                    if (fval_4 > 0.0f) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x104887c4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104887c8u, static_cast<u32>(0x1004ae68u));
        if (val_2 == 0) {
            detail::setFailed(this);
            return;
        } else {
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0x0, 0xc,
                                             detail::globalPtr(0x104887c8u));
            if (res_5 == 0) {
                detail::setFailed(this);
                return;
            } else {
                if (val_2 == 0) {
                    detail::setFailed(this);
                    return;
                } else {
                    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x4);
                    if (fval_6 > 0.0f) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                }
            }
        }
    }
}

BOTW_EXPORT(0x021e33c4, &ForkAITreeValWeakPointTimer::calc_);
BOTW_EXPORT(0x021e3498, &ForkAITreeValWeakPointTimer::loadParams_);
BOTW_EXPORT(0x021e32e4, &ForkAITreeValWeakPointTimer::init_);
BOTW_EXPORT(0x021e3494, &ForkAITreeValWeakPointTimer::leave_);
BOTW_EXPORT(0x021e3290, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x021e35f4, &ForkAITreeValWeakPointTimer::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021e3220,
            &constructActionWithPad<ForkAITreeValWeakPointTimer, 0x1004aebcu, 0x0221d928u, 0x8u>);

} // namespace uking::action
