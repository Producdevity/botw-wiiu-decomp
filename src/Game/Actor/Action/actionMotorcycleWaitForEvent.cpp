// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMotorcycleWaitForEvent.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool MotorcycleWaitForEvent::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487094u, 0x10487098u, 0x1000fe68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000fe58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000fe48u>>(type);
}

void MotorcycleWaitForEvent::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    if (val_1 == 0) {
        return;
    }
    auto* gval_2 = detail::readGlobalPtr(0x10486d90u);
    if (gval_2 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            if (0u == 0) {
                return;
            }
            botw::abi::call<void>(0x0209bcb0u, nullptr);
            return;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486d94u));
            if (res_3 != 0) {
                if (detail::ptrOf(mActor) == nullptr) {
                    return;
                }
                botw::abi::call<void>(0x0209bcb0u, detail::ptrOf(mActor));
                return;
            } else {
                if (0u == 0) {
                    return;
                }
                botw::abi::call<void>(0x0209bcb0u, nullptr);
                return;
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10486d90u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486d94u, static_cast<u32>(0x1000fe98u));
        if (detail::ptrOf(mActor) == nullptr) {
            if (0u == 0) {
                return;
            }
            botw::abi::call<void>(0x0209bcb0u, nullptr);
            return;
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486d94u));
            if (res_4 != 0) {
                if (detail::ptrOf(mActor) == nullptr) {
                    return;
                }
                botw::abi::call<void>(0x0209bcb0u, detail::ptrOf(mActor));
                return;
            } else {
                if (0u == 0) {
                    return;
                }
                botw::abi::call<void>(0x0209bcb0u, nullptr);
                return;
            }
        }
    }
}

BOTW_EXPORT(0x020868dc, &MotorcycleWaitForEvent::leave_);
BOTW_EXPORT(0x020867c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02086a6c, &MotorcycleWaitForEvent::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
