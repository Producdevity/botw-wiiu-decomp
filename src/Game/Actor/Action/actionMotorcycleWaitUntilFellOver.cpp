// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMotorcycleWaitUntilFellOver.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool MotorcycleWaitUntilFellOver::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048709cu, 0x104870a0u, 0x1000ffe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048708cu, 0x10487090u, 0x1000ffd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000ffc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000ffb0u>>(type);
}

bool MotorcycleWaitUntilFellOver::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0208640cu, this, heap);
}
void MotorcycleWaitUntilFellOver::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02086414u, this, params);
}
void MotorcycleWaitUntilFellOver::leave_() { botw::abi::tail_call<void>(0x020865a0u, this); }
void MotorcycleWaitUntilFellOver::loadParams_() { botw::abi::tail_call<void>(0x020865a4u, this); }

void MotorcycleWaitUntilFellOver::calc_() {
    botw::abi::call<void>(0x02086424u, this);
    auto* gval_1 = detail::readGlobalPtr(0x10486d90u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            if (0u == 0) {
                return;
            }
            u32 res_2 = botw::abi::call<u32>(0x0209c63cu, nullptr);
            if (res_2 == 0) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486d94u));
            if (res_3 != 0) {
                if (detail::ptrOf(mActor) == nullptr) {
                    return;
                }
                u32 res_4 = botw::abi::call<u32>(0x0209c63cu, detail::ptrOf(mActor));
                if (res_4 == 0) {
                    return;
                }
                detail::setFinished(this);
                return;
            } else {
                if (0u == 0) {
                    return;
                }
                u32 res_5 = botw::abi::call<u32>(0x0209c63cu, nullptr);
                if (res_5 == 0) {
                    return;
                }
                detail::setFinished(this);
                return;
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10486d90u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486d94u, static_cast<u32>(0x10010010u));
        if (detail::ptrOf(mActor) == nullptr) {
            if (0u == 0) {
                return;
            }
            u32 res_6 = botw::abi::call<u32>(0x0209c63cu, nullptr);
            if (res_6 == 0) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            u32 res_7 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486d94u));
            if (res_7 != 0) {
                if (detail::ptrOf(mActor) == nullptr) {
                    return;
                }
                u32 res_8 = botw::abi::call<u32>(0x0209c63cu, detail::ptrOf(mActor));
                if (res_8 == 0) {
                    return;
                }
                detail::setFinished(this);
                return;
            } else {
                if (0u == 0) {
                    return;
                }
                u32 res_9 = botw::abi::call<u32>(0x0209c63cu, nullptr);
                if (res_9 == 0) {
                    return;
                }
                detail::setFinished(this);
                return;
            }
        }
    }
}

BOTW_EXPORT(0x02086be8, &MotorcycleWaitUntilFellOver::calc_);
BOTW_EXPORT(0x02086be0, &MotorcycleWaitUntilFellOver::init_);
BOTW_EXPORT(0x02086be4, &MotorcycleWaitUntilFellOver::enter_);
BOTW_EXPORT(0x02086c94, &MotorcycleWaitUntilFellOver::leave_);
BOTW_EXPORT(0x02086c98, &MotorcycleWaitUntilFellOver::loadParams_);
BOTW_EXPORT(0x02086b8c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020863b8u>);
BOTW_EXPORT(0x02086d90, &MotorcycleWaitUntilFellOver::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02086b28,
            &constructActionWithPad<MotorcycleWaitUntilFellOver, 0x10010028u, 0x02086354u, 0x0u>);

} // namespace uking::action
