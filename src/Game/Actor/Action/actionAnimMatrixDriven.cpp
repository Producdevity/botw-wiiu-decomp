// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimMatrixDriven.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

template <u32 GuestAddr> const char* rodataStr(const char* literal) {
#if BOTW_GUEST_LAYOUT
    (void)literal;
    return botw::guest_to_host<const char>(GuestAddr);
#else
    return literal;
#endif
}

} // namespace

void AnimMatrixDriven::enter_(ksys::act::ai::InlineParamPack*) {
    detail::writeField<u8>(this, 0x2c, 0u);
    if (detail::readBool(*mIsChangeable_d))
        mFlags.set(Flag_Changeable);
    else
        mFlags.reset(Flag_Changeable);

    void* actor = detail::ptrOf(mActor);
    void* as_ctrl = detail::readPtr(actor, 0x394);
    if (as_ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }

    mASName_d.callAssureTermination();
    botw::abi::call<void>(
        0x037946f0u, this, mASName_d.cstr(), detail::readBool(*mIsIgnoreSame_d) ? 1u : 0u,
        static_cast<u32>(static_cast<s32>(*mASSlot_d)),
        static_cast<u32>(static_cast<s32>(*mSequenceBank_d)), detail::readGlobal<f32>(0x100187c8u));

    const f32 start_frame = static_cast<f32>(*mStartFrame_d);
    if (!(start_frame < detail::readGlobal<f32>(0x100187ccu))) {
        botw::GuestLocal<sead::SafeString> key;
        detail::copyWords(key.ptr(), detail::globalPtr(0x10018790u), 2u);
        botw::abi::call<void>(0x0370e720u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                              static_cast<u32>(static_cast<s32>(*mASSlot_d)),
                              static_cast<u32>(static_cast<s32>(*mSequenceBank_d)), key.ptr(),
                              start_frame);
    }

    botw::GuestLocal<sead::SafeString> cur_name{sead::SafeString(rodataStr<0x100187d0u>(""))};
    const s16 slot_idx = detail::readField<s16>(as_ctrl, 0x0c);
    if (slot_idx != -1 && detail::readField<s16>(as_ctrl, 0x0e) != -1) {
        void* mgr = detail::readPtr(detail::ptrOf(mActor), 0x330);
        void* slot_ptr = nullptr;
        if (static_cast<u32>(static_cast<s32>(slot_idx)) < detail::readField<u32>(mgr, 0x1c))
            slot_ptr = detail::readPtr(detail::readPtr(mgr, 0x24), static_cast<s32>(slot_idx) * 4);
        void* model = detail::readPtr(slot_ptr, 0x0);
        botw::GuestLocal<detail::LocalStorage<0x08>> tmp_name;
        detail::vcallAt<void>(model, 0x74, 0x44, tmp_name.ptr());
        botw::abi::call<void>(0x030b0cb8u, cur_name.ptr(), tmp_name.ptr());
    }

    const botw::GuestLocal<sead::SafeString> empty_name{
        sead::SafeString(rodataStr<0x100187d4u>(""))};
    if (cur_name->isEqual(*empty_name)) {
        detail::writeField<u8>(this, 0x2d, 1u);
        return;
    }

    botw::GuestLocal<sead::SafeString> reset_name{sead::SafeString(rodataStr<0x100187d4u>(""))};
    botw::abi::call<void>(0x0370ea1cu, as_ctrl, reset_name.ptr());
    detail::writeField<u8>(this, 0x2c, 1u);

    botw::GuestLocal<sead::SafeString> stop_key;
    detail::copyWords(stop_key.ptr(), detail::globalPtr(0x10018788u), 2u);
    const u32 ok = botw::abi::call<u32>(0x03712d8cu, as_ctrl, 0u, 0u, stop_key.ptr());
    if (ok != 0u && detail::readField<s16>(as_ctrl, 0x0c) != -1 &&
        detail::readField<s16>(as_ctrl, 0x0e) != -1) {
        detail::writeField<u8>(this, 0x2d, 1u);
        return;
    }

    detail::setFailed(this);
}

void AnimMatrixDriven::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* as_ctrl = detail::readPtr(actor, 0x394);
    if (as_ctrl == nullptr || detail::readField<s16>(as_ctrl, 0x0c) == -1 ||
        detail::readField<s16>(as_ctrl, 0x0e) == -1) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x03711304u, as_ctrl, 0u);
    botw::abi::call<void>(0x03711204u, as_ctrl, 0u, 0u);
    botw::abi::call<void>(0x03711274u, as_ctrl);

    botw::GuestLocal<detail::LocalStorage<0x30>> mtx;
    botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(as_ctrl, 0x60), mtx.ptr());

    void* sub = detail::readPtr(actor, 0x4fc);
    const f32 pos_x =
        sub != nullptr ? detail::readField<f32>(sub, 0x38) : detail::readField<f32>(actor, 0x204);
    const f32 pos_z =
        sub != nullptr ? detail::readField<f32>(sub, 0x40) : detail::readField<f32>(actor, 0x224);

    const f32 c_neg1 = detail::readGlobal<f32>(0x100187c8u);
    const f32 c_0 = detail::readGlobal<f32>(0x100187ccu);
    const f32 c_pos1 = detail::readGlobal<f32>(0x100187dcu);
    const f32 c_step = detail::readGlobal<f32>(0x100187e0u);
    const f32 c_half = detail::readGlobal<f32>(0x100187f0u);

    const f32 sign_x = pos_x >= 0.0f ? c_pos1 : c_neg1;
    const f32 sign_z = pos_z >= 0.0f ? c_pos1 : c_neg1;

    auto snapGrid = [&](f32 val, f32 sign_sel) -> f32 {
        const f32 ratio = std::fabsf(val) / c_step;
        u32 q_u = static_cast<u32>(detail::floatToS32(static_cast<f64>(ratio)));
        if (static_cast<f32>(static_cast<s32>(q_u)) != ratio && ratio < c_0)
            --q_u;
        return std::fmaf(static_cast<f32>(static_cast<s32>(q_u)), c_step, c_half) * sign_sel;
    };

    const f32 tx = snapGrid(pos_x, sign_x);
    const f32 tz = snapGrid(pos_z, sign_z);
    botw::abi::call<void>(0x03c700b0u, mtx.ptr(), mtx.ptr(), tx, c_0, tz);

    if (detail::readField<u8>(this, 0x2d) != 0u) {
        detail::writeField<u8>(this, 0x2d, 0u);
        botw::abi::call<void>(0x037ad814u, detail::ptrOf(mActor));
        if (void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            obj != nullptr) {
            botw::abi::call<void>(0x0344b964u, obj, mtx.ptr());
        } else {
            void* cur_actor = detail::ptrOf(mActor);
            void* phys = detail::readPtr(cur_actor, 0xf4);
            if (phys != nullptr)
                botw::abi::call<void>(0x03486cd4u, phys, mtx.ptr(), 1u);
            else
                botw::abi::call<void>(0x03798598u, cur_actor, mtx.ptr());
        }
    } else {
        if (void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            obj != nullptr) {
            botw::abi::call<void>(0x0344b07cu, obj, mtx.ptr());
        } else {
            void* cur_actor = detail::ptrOf(mActor);
            void* phys = detail::readPtr(cur_actor, 0xf4);
            if (phys != nullptr)
                botw::abi::call<void>(0x03489a80u, phys, mtx.ptr(),
                                      detail::readGlobal<f32>(0x100187f4u));
            else
                botw::abi::call<void>(0x03798598u, cur_actor, mtx.ptr());
        }
    }

    const auto* cur_as_name =
        botw::abi::call<const sead::SafeString*>(0x0370e458u, as_ctrl, 0u, 0u);
    if (!mASName_d.isEqual(*cur_as_name))
        return;

    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
        detail::setFinished(this);
}

void AnimMatrixDriven::loadParams_() {
    getDynamicParam(&mASSlot_d, "ASSlot");
    getDynamicParam(&mSequenceBank_d, "SequenceBank");
    getDynamicParam(&mStartFrame_d, "StartFrame");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mIsChangeable_d, "IsChangeable");
    getDynamicParam(&mASName_d, "ASName");
}

bool AnimMatrixDriven::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874f8u, 0x104874fcu, 0x100187b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100187a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10018798u>>(type);
}

void AnimMatrixDriven::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x2c);
    if (val_1 == 0) {
        return;
    }
    detail::writeField<u8>(this, 0x2c, static_cast<u8>(0u));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::tail_call<void>(0x0370ebdcu, val_2);
}

BOTW_EXPORT(0x020ca2cc, &AnimMatrixDriven::enter_);
BOTW_EXPORT(0x020ca594, &AnimMatrixDriven::calc_);
BOTW_EXPORT(0x020caae4, &AnimMatrixDriven::leave_);
BOTW_EXPORT(0x020ca270, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020cab04, &AnimMatrixDriven::loadParams_);
BOTW_EXPORT(0x020cba20, &AnimMatrixDriven::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
