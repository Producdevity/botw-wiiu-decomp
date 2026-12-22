// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNpcTebaRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct Vec3Pair {
    sead::Vector3f first{};
    sead::Vector3f second{};
};
BOTW_CHECK_SIZE(Vec3Pair, 0x18);

void* findAttention(ksys::act::Actor* actor, const char* name) {
    botw::GuestCString cs(name);
    botw::GuestLocal<sead::SafeString> key(cs.cstr());
    return botw::abi::call<void*>(0x03171cd8u, rawPtr(fieldAt<gptr<void>>(actor, 0x3D0)),
                                  key.ptr());
}

void showTebaMessage(NpcTebaRoot* self, const char* name, s32 index) {
    botw::GuestCString cs(name);
    botw::GuestLocal<sead::SafeString> key(cs.cstr());
    botw::abi::call<void>(0x027cafb0u, self, key.ptr(), index);
}

} // namespace

bool NpcTebaRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ced8u, 0x1048cedcu, 0x10132540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10132530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10132520u>>(type);
}

bool NpcTebaRoot::init_(sead::Heap* heap) { return true; }

void NpcTebaRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* att = findAttention(rawPtr(mActor), "Talk"))
        botw::abi::call<void>(0x031707d8u, att);
    if (void* att = findAttention(rawPtr(mActor), "LockOn"))
        botw::abi::call<void>(0x031707d8u, att);

    if (void* nav = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        botw::abi::call<void>(0x0344a2b8u, nav, 1.0f);
        auto* actor = rawPtr(mActor);
        botw::GuestLocal<Vec3Pair> pair;
        const f32 fx = fieldAt<be<f32>>(actor, 0x200);
        const f32 fy = fieldAt<be<f32>>(actor, 0x210);
        const f32 fz = fieldAt<be<f32>>(actor, 0x220);
        pair->first.x = fx;
        pair->first.y = fy;
        pair->first.z = fz;
        pair->second.x = fx;
        pair->second.y = fy;
        pair->second.z = fz;
        botw::abi::call<void>(0x0344a29cu, nav, pair.ptr());
    }

    botw::abi::call<void>(0x0339a0c4u, rawPtr(mActor));
    fieldAt<be<f32>>(this, 0x30) = 90.0f;
    fieldAt<be<f32>>(this, 0x3C) = -1.0f;
    fieldAt<be<f32>>(this, 0x38) = -1.0f;
    fieldAt<be<f32>>(this, 0x40) = -1.0f;
    fieldAt<be<f32>>(this, 0x34) = 90.0f;
    fieldAt<be<f32>>(this, 0x44) = 0.0f;
    botw::abi::call<void>(0x02b565d0u, &fieldAt<u8>(this, 0x48), rawPtr(mActor), 1);

    fieldAt<be<bool>>(this, 0xF4) = false;
    auto* actor = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = fieldAt<be<f32>>(actor, 0x204);
    pos->y = fieldAt<be<f32>>(actor, 0x214);
    pos->z = fieldAt<be<f32>>(actor, 0x224);
    void* player_pos = botw::abi::call<void*>(0x02b62a40u);
    const f32 dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), player_pos);
    fieldAt<be<bool>>(this, 0x2D) = (dist < static_cast<f32>(*mShowMessageDoDist_s));

    showTebaMessage(this, "GoBattle", -1);
    aiChangeChildRaw(this, rodataStr<0x101325e4u>("飛行"));
}

void NpcTebaRoot::leave_() {
    if (void* att = findAttention(rawPtr(mActor), "Ride"))
        botw::abi::call<void>(0x031707d8u, att);
    if (void* nav = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        auto* zero_vec = botw::global_ptr_at<sead::Vector3f, 0x10549dd0u>();
        botw::abi::call<void>(0x0344ae90u, nav, zero_vec);
        botw::abi::call<void>(0x0344afc8u, nav, zero_vec);
    }
}

void NpcTebaRoot::loadParams_() {
    getStaticParam(&mShowMessageLockonMinInterval_s, "ShowMessageLockonMinInterval");
    getStaticParam(&mApproachPlayerHeight_s, "ApproachPlayerHeight");
    getStaticParam(&mShowMessageDoDist_s, "ShowMessageDoDist");
}

bool NpcTebaRoot::handleMessage_(const ksys::Message* message) {
    if (message == nullptr || msgType(*message) != 0x0800000eu)
        return false;
    fieldAt<u8>(this, 0x2cu) = 1u;
    return true;
}

BOTW_EXPORT(0x027cbad4, &NpcTebaRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027cafa8, &NpcTebaRoot::init_);
BOTW_EXPORT(0x027cb0d8, &NpcTebaRoot::enter_);
BOTW_EXPORT(0x027cb684, &NpcTebaRoot::leave_);
BOTW_EXPORT(0x027cb718, &NpcTebaRoot::loadParams_);
BOTW_EXPORT(0x027cb7ac, &NpcTebaRoot::handleMessage_);
} // namespace uking::ai
