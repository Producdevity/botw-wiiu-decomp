// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelSpinAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

LynelSpinAttack* LynelSpinAttack::construct(LynelSpinAttack* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<LynelSpinAttack*>(0x0308e578u, 0x74u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x022285c4u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1007b554u);
    self->mMinLoopTime_s = nullptr;
    self->mLoopEndAngle_s = nullptr;
    for (s32 off = 0x44; off <= 0x54; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
#if !BOTW_GUEST_LAYOUT
    self->mStartASName_s.mStringTop = "";
    self->mLoopASName_s.mStringTop = "";
    self->mEndASName_s.mStringTop = "";
#endif
    self->mTargetPos_d = nullptr;

    const u32 f_val = detail::readGlobal<u32>(0x1007b4e0u);
    detail::writeField<u32>(self, 0x60, f_val);
    detail::writeField<u32>(self, 0x64, f_val);
    detail::writeField<u32>(self, 0x68, f_val);
    detail::writeField<u32>(self, 0x70, 0u);
    detail::writeField<u32>(self, 0x6c, 0u);
    return self;
}

void LynelSpinAttack::loadParams_() {
    botw::abi::call<void>(0x02228684u, this); // base::loadParams_
    getStaticParam(&mMinLoopTime_s, "MinLoopTime");
    getStaticParam(&mLoopEndAngle_s, "LoopEndAngle");
    getStaticParam(&mStartASName_s, "StartASName");
    getStaticParam(&mLoopASName_s, "LoopASName");
    getStaticParam(&mEndASName_s, "EndASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelSpinAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a1cu, 0x10489a18u, 0x1007b4d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488e84u, 0x10488e88u, 0x1007b4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488e7cu, 0x10488e80u, 0x1007b4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x1007b4a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b480u>>(type);
}

bool LynelSpinAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022289e8u, this, heap);
}
void LynelSpinAttack::leave_() { botw::abi::tail_call<void>(0x02228b14u, this); }

void LynelSpinAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022289f0u, this);
    u8 val_1 = detail::readField<u8>(this, 0xb);
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_1 & 0xfffffffbu)));
    botw::abi::call<void>(0x022eeb90u, this, &mStartASName_s);
    detail::writeField<u32>(this, 0x70, static_cast<u32>(0u));
    detail::writeField<u32>(this, 0x6c, static_cast<u32>(0u));
}

void LynelSpinAttack::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* model = detail::readPtr(actor, 0x394);
    void* unk_a = botw::abi::call<void*>(0x037966a8u, actor);
    void* unk_b = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (model != nullptr && unk_a != nullptr && unk_b != nullptr) {
        botw::abi::call<void>(0x03309c1cu, unk_b, model, unk_a);
    }

    const s32 state = detail::readField<s32>(this, 0x6c);
    if (state == 0) {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
            detail::writeField<s32>(this, 0x6c, 1);
            botw::abi::call<void>(0x022eeb90u, this, &mLoopASName_s);
            const s32 min_loop = static_cast<s32>(*detail::ptrOf(mMinLoopTime_s));
            const f32 loop_time = static_cast<f32>(static_cast<f64>(min_loop));
            detail::writeField<f32>(this, 0x60, loop_time);
            detail::writeField<f32>(this, 0x64, loop_time);
            detail::writeField<f32>(this, 0x68, detail::readGlobal<f32>(0x1007b4e4u));
            botw::abi::call<void>(0x02228a30u, this);
            return;
        }
    } else if (state == 1) {
        const f32 timer = detail::readField<f32>(this, 0x60);
        if (timer > detail::readGlobal<f32>(0x1007b4f0u)) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x60));
            botw::abi::call<void>(0x02228a30u, this);
            return;
        }
        const s32 dir = botw::abi::call<s32>(0x022eec78u, this);
        const s32 prev_dir = detail::readField<s32>(this, 0x70);
        if ((prev_dir == 1 && dir == 2) || (prev_dir == 2 && dir == 1)) {
            detail::writeField<s32>(this, 0x6c, 2);
            botw::abi::call<void>(0x022eeb90u, this, &mEndASName_s);
        }
        detail::writeField<s32>(this, 0x70, dir);
        botw::abi::call<void>(0x02228a30u, this);
        return;
    } else {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
            detail::setFinished(this);
        }
    }
    botw::abi::call<void>(0x02228a30u, this);
}

BOTW_EXPORT(0x022eea10, &LynelSpinAttack::construct);
BOTW_EXPORT(0x022eec28, &LynelSpinAttack::enter_);
BOTW_EXPORT(0x022eefdc, &LynelSpinAttack::calc_);
BOTW_EXPORT(0x022eeb8c, &LynelSpinAttack::init_);
BOTW_EXPORT(0x022ef18c, &LynelSpinAttack::leave_);
BOTW_EXPORT(0x022ef190, &LynelSpinAttack::loadParams_);

BOTW_EXPORT(0x022eeb38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02228630u>);
BOTW_EXPORT(0x022ef670, &LynelSpinAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
