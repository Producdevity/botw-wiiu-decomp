// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossBowChildDeviceRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool SiteBossBowChildDeviceRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dad8u, 0x1048dadcu, 0x1015509cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015508cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015507cu>>(type);
}

bool SiteBossBowChildDeviceRoot::init_(sead::Heap* heap) { return true; }

void SiteBossBowChildDeviceRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = rawPtr(mActor);
    if (void* phys1 = rawPtr(fieldAt<gptr<void>>(actor, 0xF4))) {
        botw::abi::call<void>(0x03487920u, phys1);
        botw::abi::call<void>(0x0348cfa4u, phys1, 0.0f);
        actor = rawPtr(mActor);
    }
    if (void* phys2 = rawPtr(fieldAt<gptr<void>>(actor, 0xF8)))
        botw::abi::call<void>(0x03487920u, phys2);

    botw::GuestCString wait_battle("Wait_Battle");
    botw::abi::call<void>(0x037b8798u, this, wait_battle.cstr(), 1, 1, 0);
    aiChangeChildRaw(this, rodataStr<0x101550d4u>("生成待機"));

    fieldAt<be<bool>>(this, 0x32) = false;
    fieldAt<be<s32>>(this, 0x40) = 7;
    fieldAt<be<s32>>(this, 0x44) = 7;
    botw::abi::call<void>(0x0383ec68u, rawPtr(mActor), 25, 0, 0);

    if (void* eff = virtualCall<void*>(rawPtr(mActor), 0xE8u, 96)) {
        botw::abi::call<void>(0x03195b04u, eff);
        botw::abi::call<void>(0x03198230u, eff, 1);
    }

    fieldAt<be<f32>>(this, 0x60) = 300.0f;
    fieldAt<be<s32>>(this, 0x2C) = *mCount_m;
    fieldAt<be<f32>>(this, 0x68) = -1.0f;
    fieldAt<be<f32>>(this, 0x64) = 300.0f;
    fieldAt<be<f32>>(this, 0x6C) = *mXRotateSpeed_s;
    botw::abi::call<void>(0x0378dc60u, &fieldAt<u8>(this, 0x48),
                          &fieldAt<u8>(rawPtr(mActor), 0x4B4));
}

void SiteBossBowChildDeviceRoot::leave_() {}

void SiteBossBowChildDeviceRoot::loadParams_() {
    getStaticParam(&mXRotateSpeed_s, "XRotateSpeed");
    getStaticParam(&mSlowRate_s, "SlowRate");
    getMapUnitParam(&mCount_m, "Count");
}

bool SiteBossBowChildDeviceRoot::handleMessage_(const ksys::Message* message) {
    if (!message)
        return false;
    if (virtualCall<s32>(message, 0x0u, 5u) != -1)
        return false;

    if (msgType(*message) == 0x0800002fu) {
        if (fieldAt<u8>(this, 0x32u) != 0u)
            return true;
        void* actor = rawPtr(mActor);
        if (void* device_mgr = rawPtr(fieldAt<gptr<void>>(actor, 0x3a0u))) {
            const u32 arg_a = fieldAt<be<u32>>(device_mgr, 0xd8u);
            if (void* phys1 = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u))) {
                botw::GuestLocal<be<s32>> msg_val(0x13);
                botw::abi::call<void>(0x034875c8u, phys1, msg_val.ptr(), arg_a);
                actor = rawPtr(mActor);
            }
            const u32 arg_b = fieldAt<be<u32>>(device_mgr, 0xdcu);
            if (void* phys2 = rawPtr(fieldAt<gptr<void>>(actor, 0xf8u))) {
                botw::GuestLocal<be<s32>> msg_val(0x35);
                botw::abi::call<void>(0x034875c8u, phys2, msg_val.ptr(), arg_b);
            }
        }
        fieldAt<u8>(this, 0x32u) = 1u;
        return true;
    }

    if (msgType(*message) == 0x08000030u) {
        void* actor = rawPtr(mActor);
        void* device_mgr = rawPtr(fieldAt<gptr<void>>(actor, 0x3a0u));
        if (!device_mgr)
            return true;
        const u32 arg_a = fieldAt<be<u32>>(device_mgr, 0xd8u);
        if (void* phys1 = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u))) {
            botw::GuestLocal<be<s32>> msg_val(1);
            botw::abi::call<void>(0x034875c8u, phys1, msg_val.ptr(), arg_a);
            actor = rawPtr(mActor);
        }
        const u32 arg_b = fieldAt<be<u32>>(device_mgr, 0xdcu);
        if (void* phys2 = rawPtr(fieldAt<gptr<void>>(actor, 0xf8u))) {
            botw::GuestLocal<sead::SafeString> child_name(rodataStr<0x10155264u>(""));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_name.ptr()) != 1u) {
                botw::GuestLocal<be<s32>> msg_val(0x23);
                botw::abi::call<void>(0x034875c8u, phys2, msg_val.ptr(), arg_b);
            }
        }
        fieldAt<u8>(this, 0x32u) = 0u;
        return true;
    }

    if (msgData(*message) != nullptr &&
        (msgType(*message) == 0x0800004du || msgType(*message) == 0x0800004eu ||
         msgType(*message) == 0x0800004fu || msgType(*message) == 0x08000050u ||
         msgType(*message) == 0x08000053u || msgType(*message) == 0x08000055u)) {
        const void* payload = msgData(*message);
        if (void* src_first = rawPtr(fieldAt<gptr<void>>(payload, 0x0u)))
            botw::abi::call<void>(0x0378dce8u, &fieldAt<u8>(this, 0x48u), src_first, 0);
        if (void* src_second = rawPtr(fieldAt<gptr<void>>(payload, 0x4u)))
            botw::abi::call<void>(0x0378dc60u, &fieldAt<u8>(this, 0x54u), src_second);
        fieldAt<u8>(this, 0x31u) = 0u;
        fieldAt<be<u32>>(this, 0x2cu) = fieldAt<be<u32>>(payload, 0x14u);

        if (msgType(*message) == 0x0800004du) {
            const s32 prev = fieldAt<be<s32>>(this, 0x40u);
            if (prev != 7)
                fieldAt<be<s32>>(this, 0x44u) = prev;
            fieldAt<be<s32>>(this, 0x40u) = 1;
            return true;
        }
        if (msgType(*message) == 0x0800004eu) {
            const s32 prev = fieldAt<be<s32>>(this, 0x40u);
            if (prev != 7)
                fieldAt<be<s32>>(this, 0x44u) = prev;
            fieldAt<be<s32>>(this, 0x40u) = 2;
            return true;
        }
        if (msgType(*message) == 0x0800004fu) {
            fieldAt<be<s32>>(this, 0x40u) = 3;
            return true;
        }
        if (msgType(*message) == 0x08000050u) {
            fieldAt<be<s32>>(this, 0x40u) = 4;
            return true;
        }
        if (msgType(*message) == 0x08000053u) {
            const u32 flags = fieldAt<be<u32>>(payload, 0x18u);
            fieldAt<u8>(this, 0x31u) = static_cast<u8>((flags >> 1) & 1u);
            fieldAt<be<u32>>(this, 0x34u) = fieldAt<be<u32>>(payload, 0x08u);
            fieldAt<be<u32>>(this, 0x38u) = fieldAt<be<u32>>(payload, 0x0cu);
            fieldAt<be<s32>>(this, 0x40u) = 5;
            fieldAt<be<u32>>(this, 0x3cu) = fieldAt<be<u32>>(payload, 0x10u);
            return true;
        }
        if (msgType(*message) == 0x08000055u) {
            const u32 flags_a = fieldAt<be<u32>>(payload, 0x18u);
            fieldAt<u8>(this, 0x30u) = static_cast<u8>(flags_a & 1u);
            const u32 flags_b = fieldAt<be<u32>>(payload, 0x18u);
            fieldAt<u8>(this, 0x31u) = static_cast<u8>((flags_b >> 1) & 1u);
            fieldAt<be<u32>>(this, 0x34u) = fieldAt<be<u32>>(payload, 0x08u);
            fieldAt<be<u32>>(this, 0x38u) = fieldAt<be<u32>>(payload, 0x0cu);
            fieldAt<be<s32>>(this, 0x40u) = 6;
            fieldAt<be<u32>>(this, 0x3cu) = fieldAt<be<u32>>(payload, 0x10u);
            return true;
        }
    }

    return msgType(*message) == 0x03000007u;
}

BOTW_EXPORT(0x028af854, &SiteBossBowChildDeviceRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028acaec, &SiteBossBowChildDeviceRoot::init_);
BOTW_EXPORT(0x028acaf4, &SiteBossBowChildDeviceRoot::enter_);
BOTW_EXPORT(0x028aeb04, &SiteBossBowChildDeviceRoot::leave_);
BOTW_EXPORT(0x028aeb08, &SiteBossBowChildDeviceRoot::loadParams_);
BOTW_EXPORT(0x028aeb9c, &SiteBossBowChildDeviceRoot::handleMessage_);
} // namespace uking::ai
