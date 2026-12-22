// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoVoiceTrigger.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

DemoVoiceTrigger* DemoVoiceTrigger::construct(DemoVoiceTrigger* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<DemoVoiceTrigger*>(detail::allocObject(0xc4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1029a71cu);

    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);

    detail::writeField<u8>(self, 0x2a, 0u);
    detail::writeField<u8>(self, 0x28, 0u);
    detail::writeField<u8>(self, 0x29, 0u);
    detail::writeField<u32>(self, 0x24, 0u);

    detail::writeGuestPtr(self, 0x2c, 0x1029a81cu);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeField<u32>(self, 0x30, detail::guestAddrOf(self) + 0x3cu);
    detail::writeField<u32>(self, 0x38, 0x80u);
    detail::writeGuestPtr(self, 0x34, 0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, detail::addOffset(self, 0x30));
    detail::writeGuestPtr(self, 0x34, 0x1029a39cu);
    if (void* str_buf = detail::readPtr(self, 0x30); str_buf != nullptr)
        detail::writeField<u8>(str_buf, 0x0, detail::readGlobal<u8>(0x10263a00u));
    detail::writeGuestPtr(self, 0x34, 0x1029a3ccu);

    botw::abi::call<void>(0x03ba9bc4u, detail::addOffset(self, 0xbc));
    return self;
}

void DemoVoiceTrigger::loadParams_() {
    getDynamicParam(&mIsHideCaption_d, "IsHideCaption");
    getDynamicParam(&mLabel_d, "Label");
    getDynamicParam(&mActorInstance_d, "ActorInstance");
}

bool DemoVoiceTrigger::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd08u, 0x10492918u, 0x1029a38cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029a37cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029a36cu>>(type);
}

bool DemoVoiceTrigger::init_(sead::Heap* heap) {
    botw::abi::call<void>(0x03264e04u, this, heap);
    return true;
}

void DemoVoiceTrigger::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<sead::SafeString> label(sead::SafeString::fromGuestAddr(0x10263a00u));
    if (getDynamicParam(label.ptr(), "Label"))
        botw::abi::call<void>(0x030b0cb8u, &mLabel_d, label.ptr());

    botw::GuestLocal<sead::SafeString> actor_inst(sead::SafeString::fromGuestAddr(0x10263a00u));
    if (getDynamicParam(actor_inst.ptr(), "ActorInstance"))
        botw::abi::call<void>(0x030b0cb8u, &mActorInstance_d, actor_inst.ptr());

    botw::GuestLocal<gptr<be<bool>>> is_hide;
    *is_hide = nullptr;
    if (getDynamicParam(is_hide.ptr(), "IsHideCaption"))
        mIsHideCaption_d = *is_hide;

    botw::abi::call<void>(0x03265390u, this, &mLabel_d, &mActorInstance_d,
                          detail::readField<u8>(detail::ptrOf(mIsHideCaption_d), 0x0));
}

void DemoVoiceTrigger::calc_() {
    u8 val_1 = detail::readField<u8>(this, 0x28);
    if (val_1 == 0) {
        u8 val_2 = detail::readField<u8>(this, 0x2a);
        if (val_2 != 0) {
            return;
        }
        u8 val_3 = detail::readField<u8>(this, 0x29);
        if (val_3 == 0) {
            return;
        }
        u32 res_4 = botw::abi::call<u32>(0x03ba9c04u, detail::fieldPtr(this, 0xbc));
        if (res_4 != 0) {
            return;
        }
        auto* gval_5 = detail::readGlobalPtr(0x1047b054u);
        u32 res_6 = botw::abi::call<u32>(0x035fd958u, gval_5);
        if (res_6 == 0) {
            return;
        }
        auto* gval_7 = detail::readGlobalPtr(0x1047b054u);
        botw::abi::call<void>(0x035fee94u, gval_7);
        return;
    } else {
        u8 val_8 = detail::readField<u8>(this, 0x2a);
        if (val_8 != 0) {
            detail::writeField<u8>(this, 0x28, static_cast<u8>(0u));
            u8 val_9 = detail::readField<u8>(this, 0x2a);
            if (val_9 != 0) {
                return;
            }
            u8 val_10 = detail::readField<u8>(this, 0x29);
            if (val_10 == 0) {
                return;
            }
            u32 res_11 = botw::abi::call<u32>(0x03ba9c04u, detail::fieldPtr(this, 0xbc));
            if (res_11 != 0) {
                return;
            }
            auto* gval_12 = detail::readGlobalPtr(0x1047b054u);
            u32 res_13 = botw::abi::call<u32>(0x035fd958u, gval_12);
            if (res_13 == 0) {
                return;
            }
            auto* gval_14 = detail::readGlobalPtr(0x1047b054u);
            botw::abi::call<void>(0x035fee94u, gval_14);
            return;
        } else {
            auto* gval_15 = detail::readGlobalPtr(0x1047b054u);
            botw::abi::call<void>(0x035ff154u, gval_15);
            detail::writeField<u8>(this, 0x28, static_cast<u8>(0u));
            u8 val_16 = detail::readField<u8>(this, 0x2a);
            if (val_16 != 0) {
                return;
            }
            u8 val_17 = detail::readField<u8>(this, 0x29);
            if (val_17 == 0) {
                return;
            }
            u32 res_18 = botw::abi::call<u32>(0x03ba9c04u, detail::fieldPtr(this, 0xbc));
            if (res_18 != 0) {
                return;
            }
            auto* gval_19 = detail::readGlobalPtr(0x1047b054u);
            u32 res_20 = botw::abi::call<u32>(0x035fd958u, gval_19);
            if (res_20 == 0) {
                return;
            }
            auto* gval_21 = detail::readGlobalPtr(0x1047b054u);
            botw::abi::call<void>(0x035fee94u, gval_21);
            return;
        }
    }
}

void DemoVoiceTrigger::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x2a);
    if (val_1 != 0) {
        return;
    }
    auto* gval_2 = detail::readGlobalPtr(0x1047b054u);
    botw::abi::tail_call<void>(0x035fee94u, gval_2);
}

BOTW_EXPORT(0x03264bc8, &DemoVoiceTrigger::construct);
BOTW_EXPORT(0x03265854, &DemoVoiceTrigger::init_);
BOTW_EXPORT(0x03265878, &DemoVoiceTrigger::enter_);
BOTW_EXPORT(0x03265d3c, &DemoVoiceTrigger::calc_);
BOTW_EXPORT(0x03265dd8, &DemoVoiceTrigger::leave_);
BOTW_EXPORT(0x03265df0, &DemoVoiceTrigger::loadParams_);
BOTW_EXPORT(0x0326735c, &DemoVoiceTrigger::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
