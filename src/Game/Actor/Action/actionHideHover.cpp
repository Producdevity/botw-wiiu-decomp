// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHideHover.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool HideHover::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104893c8u, 0x104893ccu, 0x1006ac70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006ac60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006ac50u>>(type);
}

bool HideHover::init_(sead::Heap* heap) { return true; }

void HideHover::loadParams_() {
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mEffectName_s, "EffectName");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsKeepLifeGage_s, "IsKeepLifeGage");
}

void HideHover::calc_() {
    u8 val_1 = detail::readField<u8>(this, 0x44);
    if (val_1 == 0) {
        u8 val_2 = detail::readField<u8>(this, 0x45);
        if (val_2 != 0) {
            botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x24), -1.0f);
            f32 fval_3 = detail::readField<f32>(this, 0x24);
            if (fval_3 > 0.0f) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            void* ptr_4 = detail::readPtr(this, 0x1c);
            detail::writeField<u8>(this, 0x45, static_cast<u8>(1u));
            const u8 gval_5 = detail::readGlobal<u8>(0x10263a00u);
            u8 val_6 = detail::readField<u8>(ptr_4, 0x0);
            if (static_cast<u32>(val_6) == static_cast<u32>(gval_5)) {
                botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x24), -1.0f);
                f32 fval_7 = detail::readField<f32>(this, 0x24);
                if (fval_7 > 0.0f) {
                    return;
                }
                detail::setFinished(this);
                return;
            } else {
                detail::vcallAt<void>(&mEffectName_s, 0x4, 0x1c);
                botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), mEffectName_s.cstr(),
                                      0x2u, detail::fieldPtr(this, 0x28));
                botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x24), -1.0f);
                f32 fval_9 = detail::readField<f32>(this, 0x24);
                if (fval_9 > 0.0f) {
                    return;
                }
                detail::setFinished(this);
                return;
            }
        }
    } else {
        detail::writeField<u8>(this, 0x44, static_cast<u8>(0u));
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x24), -1.0f);
        f32 fval_10 = detail::readField<f32>(this, 0x24);
        if (fval_10 > 0.0f) {
            return;
        }
        detail::setFinished(this);
        return;
    }
}

BOTW_EXPORT(0x0227af04, &HideHover::calc_);
BOTW_EXPORT(0x0227b1ec, &HideHover::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0227add0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0227ae24, &HideHover::init_);
BOTW_EXPORT(0x0227b044, &HideHover::loadParams_);

} // namespace uking::action
