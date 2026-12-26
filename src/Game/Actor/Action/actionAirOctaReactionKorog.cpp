// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaReactionKorog.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AirOctaReactionKorog::loadParams_() {
    getStaticParam(&mEndState_s, "EndState");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAS_s, "AS");
}

bool AirOctaReactionKorog::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487308u, 0x10487304u, 0x10015dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10015decu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10015ddcu>>(type);
}

void AirOctaReactionKorog::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02b7f998u, mSubState2c, detail::ptrOf(mActor));
    detail::vcallAt<void>(&mAS_s, 0x04, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, mAS_s.cstr(), 0u, 0u, 0u, -1.0f);
    if (auto* sub = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor))) {
        detail::vcallAt<void>(sub, 0x1c, 0xf4, &mDir20);
        mDir20.x = -static_cast<f32>(mDir20.x);
        mDir20.y = -static_cast<f32>(mDir20.y);
        mDir20.z = -static_cast<f32>(mDir20.z);
    } else {
        const auto* defDir =
            reinterpret_cast<const sead::Vector3f*>(detail::globalPtr(0x10549df4u));
        mDir20.x = -static_cast<f32>(defDir->x);
        mDir20.y = -static_cast<f32>(defDir->y);
        mDir20.z = -static_cast<f32>(defDir->z);
    }
}

void AirOctaReactionKorog::calc_() {
    botw::abi::call<void>(0x020bc3fcu, this);
    u32 res_1 = botw::abi::call<u32>(0x03799d7cu, detail::ptrOf(mActor), 0u);
    if (res_1 == 0) {
        detail::setFinished(this);
        u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
        if (res_2 == 0) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mEndState_s), 0x0);
        if (val_3 == 1u) {
            detail::setFinished(this);
            return;
        } else {
            if (val_3 != 2u) {
                return;
            }
            mFlags.set(Flag_Changeable);
            return;
        }
    } else {
        u16 val_5 = detail::readField<u16>(detail::globalPtr(res_1), 0x84);
        if ((val_5 & 0x4000u) != 0u) {
            u32 res_6 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
            if (res_6 == 0) {
                return;
            }
            u32 val_7 = detail::readField<u32>(detail::ptrOf(mEndState_s), 0x0);
            if (val_7 == 1u) {
                detail::setFinished(this);
                return;
            } else {
                if (val_7 != 2u) {
                    return;
                }
                mFlags.set(Flag_Changeable);
                return;
            }
        } else {
            detail::setFinished(this);
            u32 res_9 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
            if (res_9 == 0) {
                return;
            }
            u32 val_10 = detail::readField<u32>(detail::ptrOf(mEndState_s), 0x0);
            if (val_10 == 1u) {
                detail::setFinished(this);
                return;
            } else {
                if (val_10 != 2u) {
                    return;
                }
                mFlags.set(Flag_Changeable);
                return;
            }
        }
    }
}

BOTW_EXPORT(0x020bc2a8, &AirOctaReactionKorog::enter_);
BOTW_EXPORT(0x020bc520, &AirOctaReactionKorog::calc_);
BOTW_EXPORT(0x020bc24c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020bc5d0, &AirOctaReactionKorog::loadParams_);
BOTW_EXPORT(0x020bc92c, &AirOctaReactionKorog::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
