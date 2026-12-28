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

void showTebaMessageAddr(NpcTebaRoot* self, u32 key_addr, s32 index) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<void>(0x027cafb0u, self, key.ptr(), index);
}

void* findAttentionAddr(ksys::act::Actor* actor, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    return botw::abi::call<void*>(0x03171cd8u, rawPtr(fieldAt<gptr<void>>(actor, 0x3D0)),
                                  key.ptr());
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

void NpcTebaRoot::calc_() {
    botw::abi::call<void>(0x037924b4u, &fieldAt<be<f32>>(this, 0x30u));
    void* player_pos = botw::abi::call<void*>(0x02b62a40u);
    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x101325f8u>());

    botw::GuestLocal<sead::SafeString> child_a(sead::SafeString::fromGuestAddr(0x10132610u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_a.ptr()) != 0u) {
        if (static_cast<f32>(fieldAt<be<f32>>(player_pos, 0x4u)) >
            static_cast<f32>(*mApproachPlayerHeight_s)) {
            botw::abi::call<void>(kAiChangeChildByName, this, ptrFromGuest<const char>(0x10132644u),
                                  0u);
        }
    } else {
        botw::GuestLocal<sead::SafeString> child_b(sead::SafeString::fromGuestAddr(0x10132644u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_b.ptr()) != 0u) {
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x30u)) > zero)) {
                if (void* att = findAttentionAddr(rawPtr(mActor), 0x10132618u)) {
                    if (botw::abi::call<u32>(0x0316ff10u, att) == 0u)
                        botw::abi::call<void>(0x031707ccu, att);
                }
            }
            const f32 height_scale = static_cast<f32>(botw::global_at<be<f32>, 0x101325fcu>());
            if (static_cast<f32>(fieldAt<be<f32>>(player_pos, 0x4u)) <
                static_cast<f32>(*mApproachPlayerHeight_s) * height_scale) {
                if (void* att = findAttentionAddr(rawPtr(mActor), 0x10132618u))
                    botw::abi::call<void>(0x031707d8u, att);
                botw::abi::call<void>(kAiChangeChildByName, this,
                                      ptrFromGuest<const char>(0x10132610u), 0u);
            }
        }
    }

    bool entered_range = false;
    auto* actor = rawPtr(mActor);
    if (fieldAt<u8>(this, 0x2du) == 0u) {
        botw::GuestLocal<sead::Vector3f> pos;
        fieldAt<be<u32>>(pos.ptr(), 0x0u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x204u));
        fieldAt<be<u32>>(pos.ptr(), 0x4u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x214u));
        fieldAt<be<u32>>(pos.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x224u));
        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), player_pos);
        if (dist < static_cast<f32>(*mShowMessageDoDist_s)) {
            entered_range = true;
            fieldAt<u8>(this, 0x2du) = 1u;
        }
    } else {
        botw::GuestLocal<sead::Vector3f> pos;
        fieldAt<be<u32>>(pos.ptr(), 0x0u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x204u));
        fieldAt<be<u32>>(pos.ptr(), 0x4u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x214u));
        fieldAt<be<u32>>(pos.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x224u));
        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), player_pos);
        const f32 dist_scale = static_cast<f32>(botw::global_at<be<f32>, 0x10132600u>());
        if (dist > static_cast<f32>(*mShowMessageDoDist_s) * dist_scale)
            fieldAt<u8>(this, 0x2du) = 0u;
    }

    botw::abi::call<void>(0x037924b4u, &fieldAt<be<f32>>(this, 0x3cu));
    if (fieldAt<u8>(this, 0x2cu) != 0u) {
        fieldAt<u8>(this, 0x2cu) = 0u;
        void* mgr = botw::global_at<gptr<u8>, 0x1047b054u>();
        if (botw::abi::call<u32>(0x035fd888u, mgr, rawPtr(mActor)) == 0u &&
            !(static_cast<f32>(fieldAt<be<f32>>(this, 0x3cu)) > zero)) {
            const f32 interval =
                static_cast<f32>(static_cast<s32>(*mShowMessageLockonMinInterval_s));
            fieldAt<be<f32>>(this, 0x3cu) = interval;
            fieldAt<be<f32>>(this, 0x40u) = interval;
            fieldAt<be<u32>>(this, 0x44u) =
                static_cast<u32>(botw::global_at<be<u32>, 0x101325d0u>());
            showTebaMessageAddr(this, 0x10132620u, -1);
        }
    } else {
        botw::GuestLocal<be<s32>> break_count;
        botw::GuestLocal<sead::SafeString> flag_key(sead::SafeString::fromGuestAddr(0x1013262cu));
        if (botw::abi::call<u32>(0x02e1dba4u, break_count.ptr(), flag_key.ptr()) != 0u &&
            !(static_cast<s32>(*break_count) > 3)) {
            showTebaMessageAddr(this, 0x10132660u, static_cast<s32>(*break_count) - 1);
        } else if (entered_range) {
            botw::GuestLocal<sead::SafeString> child_b(
                sead::SafeString::fromGuestAddr(0x10132644u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_b.ptr()) != 0u)
                showTebaMessageAddr(this, 0x10132628u, -1);
        }
    }
    botw::abi::call<void>(0x02b5698cu, &fieldAt<u8>(this, 0x48u));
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
BOTW_EXPORT(0x027cb2c0, &NpcTebaRoot::calc_);
BOTW_EXPORT(0x027cb684, &NpcTebaRoot::leave_);
BOTW_EXPORT(0x027cb718, &NpcTebaRoot::loadParams_);
BOTW_EXPORT(0x027cb7ac, &NpcTebaRoot::handleMessage_);
void showTebaMessageAddr(NpcTebaRoot* self, u32 key_addr, s32 index) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<void>(0x027cafb0u, self, key.ptr(), index);
}

void* findAttentionAddr(ksys::act::Actor* actor, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    return botw::abi::call<void*>(0x03171cd8u, rawPtr(fieldAt<gptr<void>>(actor, 0x3D0)),
                                  key.ptr());
}

} // namespace uking::ai
