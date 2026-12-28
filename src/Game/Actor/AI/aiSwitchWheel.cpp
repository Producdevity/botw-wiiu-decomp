// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/messageHelpers.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSwitchWheel.h"

namespace uking::ai {

namespace {

struct Matrix34Storage {
    be<f32> m[12];
};

void fadeSLinkHandle(void* handle) {
    if (!handle)
        return;
    void* event = fieldAt<gptr<void>>(handle, 0);
    if (!event)
        return;
    if (static_cast<u32>(fieldAt<be<u32>>(event, 0x0C)) !=
        static_cast<u32>(fieldAt<be<u32>>(handle, 0x04))) {
        return;
    }
    void* sys = fieldAt<gptr<void>>(event, 0x10);
    void* name_holder = fieldAt<gptr<void>>(event, 0x14);
    const char* name = fieldAt<gptr<const char>>(name_holder, 0);
    const char* fmt = rodataStr<0x10163f90u>("HandleSLink::fade(%s)");
    botw::abi::call<void>(0x03b9f470u, sys, fmt, name);
    void* event2 = fieldAt<gptr<void>>(handle, 0);
    void* name_holder2 = fieldAt<gptr<void>>(event2, 0x14);
    const char* name2 = fieldAt<gptr<const char>>(name_holder2, 0);
    botw::abi::call<void>(0x03ba12a8u, sys, event2, fmt, name2);
    botw::abi::call<void>(0x03b95ad8u, static_cast<void*>(fieldAt<gptr<void>>(handle, 0)), -1);
}

} // namespace

bool SwitchWheel::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dddcu, 0x1048dde0u, 0x10163f80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10163f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10163f60u>>(type);
}

bool SwitchWheel::init_(sead::Heap* heap) {
    void* handle = botw::abi::call<void*>(0x0308e5a0u, 8u, heap, 4u);
    if (handle != nullptr) {
        fieldAt<be<u32>>(handle, 4) = 0u;
        fieldAt<be<u32>>(handle, 0) = 0u;
    }
    fieldAt<gptr<void>>(this, 0x5C) = handle;
    return true;
}

void SwitchWheel::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<Matrix34Storage> mtx;
    void* actor = mActor;
    botw::abi::call<void>(0x03c6fe5cu, &fieldAt<u8>(actor, 0x22C), mtx.ptr());
    fieldAt<be<f32>>(this, 0x38) = mtx->m[0];
    fieldAt<be<f32>>(this, 0x3C) = mtx->m[1];
    fieldAt<be<f32>>(this, 0x40) = mtx->m[2];
    fieldAt<be<f32>>(this, 0x44) = mtx->m[4];
    fieldAt<be<f32>>(this, 0x48) = mtx->m[5];
    fieldAt<be<f32>>(this, 0x4C) = mtx->m[6];
    fieldAt<be<f32>>(this, 0x50) = mtx->m[8];
    fieldAt<be<f32>>(this, 0x54) = mtx->m[9];
    fieldAt<be<f32>>(this, 0x58) = mtx->m[10];
    void* inv = &fieldAt<u8>(this, 0x38);
    botw::abi::call<void>(0x020dbe78u, inv, inv);
    botw::abi::call<void>(0x02916c00u, this);
}

void SwitchWheel::calc_() {
    void* actor = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> ang_vel;
    std::memcpy(ang_vel.ptr(), botw::global_ptr_at<u8, 0x10549dd0u>(), sizeof(sead::Vector3f));
    if (void* sub = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u)))
        botw::abi::call<void>(0x03488b8cu, sub, ang_vel.ptr());

    const f32 vx = ang_vel->x;
    const f32 vy = ang_vel->y;
    const f32 vz = ang_vel->z;
    const f32 local_x = std::fmaf(fieldAt<be<f32>>(this, 0x40u), vz,
                                  std::fmaf(fieldAt<be<f32>>(this, 0x38u), vx,
                                            static_cast<f32>(fieldAt<be<f32>>(this, 0x3cu)) * vy));
    const f32 local_y = std::fmaf(fieldAt<be<f32>>(this, 0x4cu), vz,
                                  std::fmaf(fieldAt<be<f32>>(this, 0x44u), vx,
                                            static_cast<f32>(fieldAt<be<f32>>(this, 0x48u)) * vy));
    const f32 local_z = std::fmaf(fieldAt<be<f32>>(this, 0x58u), vz,
                                  std::fmaf(fieldAt<be<f32>>(this, 0x50u), vx,
                                            static_cast<f32>(fieldAt<be<f32>>(this, 0x54u)) * vy));
    ang_vel->x = local_x;
    ang_vel->y = local_y;
    ang_vel->z = local_z;

    const f32 threshold = static_cast<f32>(*botw::global_ptr_at<be<f32>, 0x10163f5cu>());
    const u32 axis = static_cast<u32>(static_cast<s32>(*rawPtr(mRotAxis_m)));
    f32 rot_speed = threshold;
    if (axis == 0u)
        rot_speed = local_x;
    else if (axis == 1u)
        rot_speed = local_y;
    else if (axis == 2u)
        rot_speed = local_z;

    const bool can_reverse = static_cast<bool>(*rawPtr(mIsAbleToReverse_s));
    auto is_child = [this](const char* name) -> u32 {
        botw::GuestLocal<sead::SafeString> key(name);
        return botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr());
    };

    if (!can_reverse) {
        if (!(rot_speed < static_cast<f32>(*rawPtr(mRotateStartRad_s)))) {
            if (is_child(rodataStr<0x10163fccu>("Rotate")) != 1u) {
                botw::abi::call<void>(0x02916c8cu, this);
                return;
            }
        } else if (!(rot_speed > static_cast<f32>(*rawPtr(mRotateEndRad_s)))) {
            if (is_child(rodataStr<0x10163fc4u>("Wait")) != 1u) {
                botw::abi::call<void>(0x02916c00u, this);
                return;
            }
        }
    } else {
        if (is_child(rodataStr<0x10163fc4u>("Wait")) != 0u) {
            if (!(rot_speed < static_cast<f32>(*rawPtr(mRotateStartRad_s)))) {
                botw::abi::call<void>(0x02916c8cu, this);
                return;
            }
            if (!(rot_speed > static_cast<f32>(*rawPtr(mReverseStartRad_s)))) {
                botw::abi::call<void>(0x02916c9cu, this);
                return;
            }
        } else {
            bool to_wait = true;
            if (is_child(rodataStr<0x10163fccu>("Rotate")) == 0u ||
                rot_speed > static_cast<f32>(*rawPtr(mRotateEndRad_s))) {
                if (is_child(rodataStr<0x10163fdcu>("Reverse")) == 0u ||
                    rot_speed < static_cast<f32>(*rawPtr(mReverseEndRad_s))) {
                    to_wait = false;
                }
            }
            if (to_wait) {
                botw::abi::call<void>(0x02916c00u, this);
                return;
            }
        }
    }

    void* handle = rawPtr(fieldAt<gptr<void>>(this, 0x5cu));
    const f32 abs_speed = std::fabs(rot_speed);
    if (handle != nullptr) {
        if (!(abs_speed > threshold)) {
            fadeSLinkHandle(handle);
        } else {
            void* event = rawPtr(fieldAt<gptr<void>>(handle, 0x0u));
            if (!event || static_cast<u32>(fieldAt<be<u32>>(event, 0x0cu)) !=
                              static_cast<u32>(fieldAt<be<u32>>(handle, 0x04u))) {
                botw::abi::call<void>(0x0359bb54u, actor, rodataStr<0x10163fd4u>("Rotate"), handle);
            }
        }
    }
}

void SwitchWheel::leave_() { fadeSLinkHandle(fieldAt<gptr<void>>(this, 0x5C)); }

void SwitchWheel::loadParams_() {
    getStaticParam(&mRotateStartRad_s, "RotateStartRad");
    getStaticParam(&mRotateEndRad_s, "RotateEndRad");
    getStaticParam(&mReverseEndRad_s, "ReverseEndRad");
    getStaticParam(&mReverseStartRad_s, "ReverseStartRad");
    getStaticParam(&mIsAbleToReverse_s, "IsAbleToReverse");
    getMapUnitParam(&mRotAxis_m, "RotAxis");
}

bool SwitchWheel::handleMessage_(const ksys::Message* message) {
    constexpr u32 kResetMessage = 0x03000003u;
    constexpr u32 kWait = 0x10164040u;
    constexpr u32 kChangeToReset = 0x02916c00u;
    if (uking::actor::getMessageType(message) != kResetMessage)
        return false;
    botw::GuestLocal<sead::SafeString> wait(sead::SafeString::fromGuestAddr(kWait));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, wait.ptr()) == 1u)
        return false;
    botw::abi::call<void>(kChangeToReset, this);
    return true;
}

BOTW_EXPORT(0x029173f0, &SwitchWheel::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02916bb0, &SwitchWheel::init_);
BOTW_EXPORT(0x02916c10, &SwitchWheel::enter_);
BOTW_EXPORT(0x02916cac, &SwitchWheel::calc_);
BOTW_EXPORT(0x029170f0, &SwitchWheel::leave_);
BOTW_EXPORT(0x02917194, &SwitchWheel::loadParams_);
BOTW_EXPORT(0x02917288, &SwitchWheel::handleMessage_);

} // namespace uking::ai
