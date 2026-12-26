// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMotorcycleDisappear.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void MotorcycleDisappear::loadParams_() {
    getStaticParam(&mModelWarpEffectFrames_s, "ModelWarpEffectFrames");
    getDynamicParam(&mDisappearEffectName_d, "DisappearEffectName");
}

bool MotorcycleDisappear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487064u, 0x10487068u, 0x1000f744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000f734u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000f724u>>(type);
}

void MotorcycleDisappear::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mDisappearEffectName_d, 0x4, 0x1c, params);
    botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), mDisappearEffectName_d.cstr(), 0x2u,
                          0x0u);
    auto* gval_2 = detail::readGlobalPtr(0x10486d90u);
    if (gval_2 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<f32>(this, 0x1c, 0.0f);
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486d94u));
        if (res_3 == 0) {
            detail::writeField<f32>(this, 0x1c, 0.0f);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<f32>(this, 0x1c, 0.0f);
            return;
        }
        botw::abi::call<void>(0x0209c18cu, detail::ptrOf(mActor));
        detail::writeField<f32>(this, 0x1c, 0.0f);
        return;
    } else {
        detail::writeGlobal<u32>(0x10486d90u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486d94u, static_cast<u32>(0x1000f774u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<f32>(this, 0x1c, 0.0f);
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486d94u));
        if (res_4 == 0) {
            detail::writeField<f32>(this, 0x1c, 0.0f);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<f32>(this, 0x1c, 0.0f);
            return;
        }
        botw::abi::call<void>(0x0209c18cu, detail::ptrOf(mActor));
        detail::writeField<f32>(this, 0x1c, 0.0f);
        return;
    }
}

BOTW_EXPORT(0x02083330, &MotorcycleDisappear::enter_);
BOTW_EXPORT(0x020832d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02083698, &MotorcycleDisappear::loadParams_);
BOTW_EXPORT(0x02083ac8, &MotorcycleDisappear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
