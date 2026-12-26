// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysForceGetUp.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

void* castGetUpOffsetUnit(gptr<gptr<void>> unitPtr) {
    auto* unit = detail::ptrOf(*detail::ptrOf(unitPtr));
    auto* guard = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10487b54u));
    auto* typeInfo = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10488774u));
    if (static_cast<u32>(*guard) == 0) {
        *typeInfo = 0x1004b430u;
        *guard = 1u;
    }
    if (unit && detail::vcallAt<u32>(unit, 0x00, 0x0c, typeInfo) != 0) {
        return unit;
    }
    return nullptr;
}

} // namespace

void ForkAlwaysForceGetUp::calc_() {
    if (static_cast<u8>(mIsFinishedGetUp) != 0) {
        botw::abi::call<void>(0x02b746c0u, detail::ptrOf(mActor), 0.0f);
        if (*reinterpret_cast<const u8*>(detail::ptrOf(mIsUseCRBOffsetUnit_s)) != 0) {
            if (auto* unit = castGetUpOffsetUnit(mOffsetUnitPtr)) {
                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                      reinterpret_cast<u8*>(unit) + 0x3c);
            }
        }
        return;
    }
    botw::abi::call<void>(0x02b7f8a0u, mGetUpCtrl, detail::ptrOf(mActor));
    const u32 done =
        botw::abi::call<u32>(0x02b7fe28u, mGetUpCtrl, mTargetMtx, detail::globalPtr(0x10549de8u),
                             1u, static_cast<f32>(*detail::ptrOf(mRotRatio_s)),
                             static_cast<f32>(*detail::ptrOf(mRotSpdMax_s)),
                             static_cast<f32>(*detail::ptrOf(mRotSpdMin_s)));
    mIsFinishedGetUp = static_cast<u8>(done);
    botw::abi::call<void>(0x02b81574u, mGetUpCtrl, detail::ptrOf(mActor));
    if (*reinterpret_cast<const u8*>(detail::ptrOf(mIsUseCRBOffsetUnit_s)) != 0) {
        if (auto* unit = castGetUpOffsetUnit(mOffsetUnitPtr)) {
            botw::abi::call<void>(0x02b86718u, reinterpret_cast<u8*>(unit) + 4,
                                  detail::globalPtr(0x10549864u),
                                  static_cast<f32>(*detail::ptrOf(mRotRatio_s)));
        }
    }
}

void ForkAlwaysForceGetUp::loadParams_() {
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mRotSpdMin_s, "RotSpdMin");
    getStaticParam(&mRotSpdMax_s, "RotSpdMax");
    getStaticParam(&mIsUseCRBOffsetUnit_s, "IsUseCRBOffsetUnit");
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

bool ForkAlwaysForceGetUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887e8u, 0x104887e4u, 0x1004b3d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004b3c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004b3b0u>>(type);
}

BOTW_EXPORT(0x021e46b4, &ForkAlwaysForceGetUp::calc_);
BOTW_EXPORT(0x021e4924, &ForkAlwaysForceGetUp::loadParams_);

BOTW_EXPORT(0x021e4d6c, &ForkAlwaysForceGetUp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
