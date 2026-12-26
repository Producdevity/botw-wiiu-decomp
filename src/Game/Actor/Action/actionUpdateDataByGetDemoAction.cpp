// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionUpdateDataByGetDemoAction.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool UpdateDataByGetDemoAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490144u, 0x104925fcu, 0x10282b2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10282b1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10282b0cu>>(type);
}

bool UpdateDataByGetDemoAction::oneShot_() {
    u32 res_1 = botw::abi::call<u32>(0x0378af6cu, detail::ptrOf(mActor));
    auto* gval_2 = detail::readGlobalPtr(0x10485cd8u);
    if (gval_2 != nullptr) {
        if (res_1 == 0) {
            botw::abi::call<void>(0x0339c378u, detail::ptrOf(mActor),
                                  detail::fieldPtr(detail::ptrOf(mActor), 0x4));
            return true;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_3 == 0) {
                botw::abi::call<void>(0x0339c378u, detail::ptrOf(mActor),
                                      detail::fieldPtr(detail::ptrOf(mActor), 0x4));
                return true;
            } else {
                if (res_1 == 0) {
                    botw::abi::call<void>(0x0339c378u, detail::ptrOf(mActor),
                                          detail::fieldPtr(detail::ptrOf(mActor), 0x4));
                    return true;
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x03394870u, res_1, 0x4abb738eu);
                    if (res_4 == 0) {
                        botw::abi::call<void>(0x0339c378u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x4));
                        return true;
                    } else {
                        botw::abi::call<void>(0x0339c360u, res_1, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x4));
                        return true;
                    }
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10282b3cu));
        if (res_1 == 0) {
            botw::abi::call<void>(0x0339c378u, detail::ptrOf(mActor),
                                  detail::fieldPtr(detail::ptrOf(mActor), 0x4));
            return true;
        } else {
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_5 == 0) {
                botw::abi::call<void>(0x0339c378u, detail::ptrOf(mActor),
                                      detail::fieldPtr(detail::ptrOf(mActor), 0x4));
                return true;
            } else {
                if (res_1 == 0) {
                    botw::abi::call<void>(0x0339c378u, detail::ptrOf(mActor),
                                          detail::fieldPtr(detail::ptrOf(mActor), 0x4));
                    return true;
                } else {
                    u32 res_6 = botw::abi::call<u32>(0x03394870u, res_1, 0x4abb738eu);
                    if (res_6 == 0) {
                        botw::abi::call<void>(0x0339c378u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x4));
                        return true;
                    } else {
                        botw::abi::call<void>(0x0339c360u, res_1, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x4));
                        return true;
                    }
                }
            }
        }
    }
}

BOTW_EXPORT(0x0311aeb0, &UpdateDataByGetDemoAction::oneShot_);
BOTW_EXPORT(0x0311adf8, &constructAction<UpdateDataByGetDemoAction, 0x10282b54u>);
BOTW_EXPORT(0x0311ae5c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0311b074, &UpdateDataByGetDemoAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
