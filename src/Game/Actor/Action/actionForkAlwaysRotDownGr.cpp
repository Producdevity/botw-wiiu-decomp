// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysRotDownGr.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkAlwaysRotDownGr::loadParams_() { getStaticParam(&mGroundRotAngle_s, "GroundRotAngle"); }

bool ForkAlwaysRotDownGr::init_(sead::Heap* heap) { return true; }

bool ForkAlwaysRotDownGr::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488824u, 0x10488828u, 0x1004bb64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004bb54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004bb44u>>(type);
}

void ForkAlwaysRotDownGr::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x210);
    detail::writeField<f32>(this, 0x28, 0.0f);
    detail::writeField<f32>(this, 0x20, (fval_2 >= 0.0f ? -1.0f : 1.0f));
    detail::writeField<f32>(this, 0x24, 0.0f);
    if (res_1 == 0) {
        detail::writeField<f32>(this, 0x14, 0.0f);
        detail::writeField<f32>(this, 0x18, 0.0f);
        detail::writeField<u8>(this, 0x2c, static_cast<u8>(1u));
        mFlags.set(Flag_Changeable);
        return;
    }
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_1), 0xe8);
    detail::writeField<u32>(detail::globalPtr(res_1), 0xe8, static_cast<u32>((val_4 | 2u)));
    f32 fval_5 = detail::readField<f32>(this, 0x20);
    detail::writeField<f32>(detail::globalPtr(res_1), 0x1f4, fval_5);
    f32 fval_6 = detail::readField<f32>(this, 0x24);
    detail::writeField<f32>(detail::globalPtr(res_1), 0x1f8, fval_6);
    f32 fval_7 = detail::readField<f32>(this, 0x28);
    detail::writeField<f32>(detail::globalPtr(res_1), 0x1fc, fval_7);
    detail::writeField<f32>(this, 0x14, 0.0f);
    detail::writeField<f32>(this, 0x18, 0.0f);
    detail::writeField<u8>(this, 0x2c, static_cast<u8>(1u));
    mFlags.set(Flag_Changeable);
}

void ForkAlwaysRotDownGr::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0xe8);
    detail::writeField<u32>(detail::globalPtr(res_1), 0xe8,
                            static_cast<u32>((val_2 & 0xfffffffdu)));
}

BOTW_EXPORT(0x021e5ea8, &ForkAlwaysRotDownGr::enter_);
BOTW_EXPORT(0x021e6074, &ForkAlwaysRotDownGr::leave_);
BOTW_EXPORT(0x021e60ac, &ForkAlwaysRotDownGr::loadParams_);

BOTW_EXPORT(0x021e5e4c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e5ea0, &ForkAlwaysRotDownGr::init_);
BOTW_EXPORT(0x021e61e0, &ForkAlwaysRotDownGr::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
