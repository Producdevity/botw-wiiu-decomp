// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWindControl.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct WindActorView {
    BOTW_PAD(0x00, 0x04);
    sead::SafeString mName;
};
BOTW_CHECK_OFFSET(WindActorView, mName, 0x04);

} // namespace

bool WindControl::init_(sead::Heap* heap) {
    (void)heap;
    botw::abi::call<void>(0x0362b13cu, mWindSub, heap);
    auto* actor = reinterpret_cast<WindActorView*>(detail::ptrOf(mActor));
    if (actor != nullptr) {
        botw::GuestLocal<sead::SafeString> expected(sead::SafeString::fromGuestAddr(0x100bd258u));
        detail::vcallAt<void>(&actor->mName, 0x04, 0x1c);
        detail::vcallAt<void>(&actor->mName, 0x04, 0x1c);
        const char* lhs = actor->mName.cstr();
        detail::vcallAt<void>(expected.ptr(), 0x04, 0x1c);
        const char* rhs = expected->cstr();

        bool equal = (lhs == rhs);
        if (!equal) {
            const u8 nul = detail::readGlobal<u8>(0x10263a00u);
            for (u32 i = 0; i < 0x80001u; ++i) {
                const u8 a = static_cast<u8>(lhs[i]);
                const u8 b = static_cast<u8>(rhs[i]);
                if (a != b)
                    break;
                if (a == nul) {
                    equal = true;
                    break;
                }
            }
        }
        if (equal)
            mIsLength = 1;
    }
    return true;
}

void WindControl::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mMaxRadSpeed_s, "MaxRadSpeed");
    getStaticParam(&mRadAccel_s, "RadAccel");
    getStaticParam(&mTemperature_s, "Temperature");
    getStaticParam(&mUseEnvTemperature_s, "UseEnvTemperature");
    getStaticParam(&mIsModelControlOnly_s, "IsModelControlOnly");
    getStaticParam(&mTargetNodeName_s, "TargetNodeName");
}

bool WindControl::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104871d0u, 0x104871d4u, 0x100bd240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bd230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bd220u>>(type);
}

bool WindControl::hasUpdateForPreDeleteCb() { return true; }

void WindControl::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x0339a0e0u, detail::ptrOf(mActor));
    u32 val_2 = detail::readField<u32>(this, 0xa0);
    if (res_1 == 0) {
        f32 fval_3 = detail::readField<f32>(detail::ptrOf(mMaxRadSpeed_s), 0x0);
        detail::writeField<f32>(this, 0xa8, fval_3);
        const u8 gval_4 = detail::readGlobal<u8>(0x10263a00u);
        u8 val_5 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
        if (static_cast<u32>(val_5) == static_cast<u32>(gval_4)) {
            detail::writeField<f32>(this, 0x110, 0.100000001f);
            detail::writeField<f32>(this, 0x114, 1.0f);
            return;
        }
        u8 val_6 = detail::readField<u8>(this, 0x10);
        if (val_6 != 0) {
            detail::writeField<f32>(this, 0x110, 0.100000001f);
            detail::writeField<f32>(this, 0x114, 1.0f);
            return;
        }
        botw::abi::call<void>(0x03124a4cu, detail::fieldPtr(this, 0x10), &mTargetNodeName_s);
        botw::abi::call<void>(0x0379888cu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10), 0u);
        detail::writeField<f32>(this, 0x110, 0.100000001f);
        detail::writeField<f32>(this, 0x114, 1.0f);
        return;
    } else {
        detail::writeField<f32>(this, 0xa8, 0.0f);
        const u8 gval_7 = detail::readGlobal<u8>(0x10263a00u);
        u8 val_8 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
        if (static_cast<u32>(val_8) != static_cast<u32>(gval_7)) {
            u8 val_9 = detail::readField<u8>(this, 0x10);
            if (val_9 != 0) {
                detail::writeField<f32>(this, 0x110, 0.100000001f);
                detail::writeField<f32>(this, 0x114, 1.0f);
                return;
            }
            botw::abi::call<void>(0x03124a4cu, detail::fieldPtr(this, 0x10), &mTargetNodeName_s);
            botw::abi::call<void>(0x0379888cu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10),
                                  0u);
            detail::writeField<f32>(this, 0x110, 0.100000001f);
            detail::writeField<f32>(this, 0x114, 1.0f);
            return;
        } else {
            detail::writeField<f32>(this, 0x110, 0.100000001f);
            detail::writeField<f32>(this, 0x114, 1.0f);
            return;
        }
    }
}

void WindControl::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    if (val_1 == 0) {
        botw::abi::call<void>(0x0362aee8u, detail::fieldPtr(this, 0xac), 0u);
        return;
    }
    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
    botw::abi::call<void>(0x0362aee8u, detail::fieldPtr(this, 0xac), 0u);
}

BOTW_EXPORT(0x0246822c, &WindControl::init_);
BOTW_EXPORT(0x02468350, &WindControl::enter_);
BOTW_EXPORT(0x024688f0, &WindControl::leave_);
BOTW_EXPORT(0x0246893c, &WindControl::loadParams_);

BOTW_EXPORT(0x02468b40, &WindControl::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02468c04, &WindControl::hasUpdateForPreDeleteCb);

} // namespace uking::action
