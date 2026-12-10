// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoMotorcyclePutMaterials.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DemoMotorcyclePutMaterials::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e74u, 0x10486e70u, 0x1000c244u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000c234u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000c224u>>(type);
}

bool DemoMotorcyclePutMaterials::init_(sead::Heap* heap) { return true; }

void DemoMotorcyclePutMaterials::loadParams_() {
    getStaticParam(&mCloseSaddleFramesSincePut_s, "CloseSaddleFramesSincePut");
    getStaticParam(&mFinishCookFramesSincePut_s, "FinishCookFramesSincePut");
    getStaticParam(&mCloseSaddleFramesSincePutFairy_s, "CloseSaddleFramesSincePutFairy");
    getStaticParam(&mFinishCookFramesSincePutFairy_s, "FinishCookFramesSincePutFairy");
}

void DemoMotorcyclePutMaterials::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10486d90u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            if (0u == 0) {
                return;
            }
            f32 fres_2 = botw::abi::call<f32>(0x020956f0u, 0x7fcu, detail::globalPtr(0x10486d94u));
            if (!(fres_2 > 0.0f)) {
                return;
            }
            detail::writeGlobal<u8>(0x0000097eu, static_cast<u8>(0u));
            return;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486d94u));
            if (res_3 != 0) {
                if (detail::ptrOf(mActor) == nullptr) {
                    return;
                }
                f32 fres_4 = botw::abi::call<f32>(0x020956f0u,
                                                  detail::fieldPtr(detail::ptrOf(mActor), 0x7fc));
                if (!(fres_4 > 0.0f)) {
                    return;
                }
                detail::writeField<u8>(detail::ptrOf(mActor), 0x97e, static_cast<u8>(0u));
                return;
            } else {
                if (0u == 0) {
                    return;
                }
                f32 fres_5 = botw::abi::call<f32>(0x020956f0u, 0x7fcu);
                if (!(fres_5 > 0.0f)) {
                    return;
                }
                detail::writeGlobal<u8>(0x0000097eu, static_cast<u8>(0u));
                return;
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10486d90u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486d94u, static_cast<u32>(0x1000c2dcu));
        if (detail::ptrOf(mActor) == nullptr) {
            if (0u == 0) {
                return;
            }
            f32 fres_6 = botw::abi::call<f32>(0x020956f0u, 0x7fcu, detail::globalPtr(0x10486d94u));
            if (!(fres_6 > 0.0f)) {
                return;
            }
            detail::writeGlobal<u8>(0x0000097eu, static_cast<u8>(0u));
            return;
        } else {
            u32 res_7 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486d94u));
            if (res_7 != 0) {
                if (detail::ptrOf(mActor) == nullptr) {
                    return;
                }
                f32 fres_8 = botw::abi::call<f32>(0x020956f0u,
                                                  detail::fieldPtr(detail::ptrOf(mActor), 0x7fc));
                if (!(fres_8 > 0.0f)) {
                    return;
                }
                detail::writeField<u8>(detail::ptrOf(mActor), 0x97e, static_cast<u8>(0u));
                return;
            } else {
                if (0u == 0) {
                    return;
                }
                f32 fres_9 = botw::abi::call<f32>(0x020956f0u, 0x7fcu);
                if (!(fres_9 > 0.0f)) {
                    return;
                }
                detail::writeGlobal<u8>(0x0000097eu, static_cast<u8>(0u));
                return;
            }
        }
    }
}

BOTW_EXPORT(0x02072f40, &DemoMotorcyclePutMaterials::leave_);
BOTW_EXPORT(0x020736f4, &DemoMotorcyclePutMaterials::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02072040, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02072094, &DemoMotorcyclePutMaterials::init_);
BOTW_EXPORT(0x02072fe4, &DemoMotorcyclePutMaterials::loadParams_);

} // namespace uking::action
