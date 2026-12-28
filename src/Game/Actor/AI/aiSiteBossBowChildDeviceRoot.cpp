// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossBowChildDeviceRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ChildDevActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101550acu>;

struct ChildDevActorRefLocal {
    be<u8> acquired{};
    u8 pad1[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(ChildDevActorRefLocal, 0x0c);

struct ChildDevLinkData {
    gptr<void> mgr{};
    be<s32> handleId{};
    be<u8> handleFlag{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(ChildDevLinkData, 0x0c);

struct ChildDevParamPackBuf {
    u8 data[0x680]{};
    be<u32> count{};
};
BOTW_CHECK_SIZE(ChildDevParamPackBuf, 0x684);

struct ChildDevGhsPmf {
    be<s16> delta{};
    be<s16> vindex{-1};
    be<u32> fn{};
};
BOTW_CHECK_SIZE(ChildDevGhsPmf, 0x08);

constexpr u32 kParamPackElemSize = 0x20u;
constexpr u32 kParamPackCapacity = 0x34u;
constexpr u32 kParamPackCtor = 0x028af424u;
constexpr u32 kParamPackDtor = 0x028af4c0u;
constexpr u32 kSetVec3Fn = 0x028af3bcu;
constexpr u32 kSetVec3Impl = 0x028af6c0u;
constexpr u32 kSetF32Fn = 0x028af368u;
constexpr u32 kSetF32Impl = 0x028af574u;
constexpr f32 kAngularVelEps = 1.1920928955078125e-7f;

const char* strDestroy() { return rodataStr<0x10155170u>("\347\240\264\345\243\212"); }
const char* strAppear() { return rodataStr<0x10155178u>("\345\207\272\347\217\276"); }
const char* strSpawn() { return rodataStr<0x10155184u>("\347\224\237\346\210\220"); }
const char* strGaleShot() { return rodataStr<0x101551c0u>("\347\226\276\351\242\250\345\274\276"); }
const char* strSkyShot() { return rodataStr<0x101551ccu>("\345\244\251\347\251\272\345\274\276"); }
const char* strReflectShot() {
    return rodataStr<0x101551d8u>("\345\217\215\345\260\204\345\274\276");
}
const char* strNaturalDisappear() {
    return rodataStr<0x10155200u>("\350\207\252\347\204\266\346\266\210\346\273\205");
}
const char* strNormalWait() {
    return rodataStr<0x10155210u>("\351\200\232\345\270\270\345\276\205\346\251\237");
}
const char* strSpawnWait() {
    return rodataStr<0x10155230u>("\347\224\237\346\210\220\345\276\205\346\251\237");
}

f32 getTimeScale() {
    void* world_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + (core_id << 2)));
#else
    const u32 slot =
        (core_id < 3u) ? static_cast<u32>(botw::global_at<be<u32>[3], 0x1054aba0u>()[core_id]) : 0u;
#endif
    const u32 idx = (slot < 3u) ? slot : 0u;
    const auto* scale_ptr = rawPtr(fieldAt<gptr<const be<f32>>>(world_mgr, 0xc0u + idx * 4u));
    return static_cast<f32>(*scale_ptr);
}

void initPack(ChildDevParamPackBuf* pack) {
    botw::abi::call<void>(0x0420cbd8u, pack->data, kParamPackElemSize, kParamPackCapacity,
                          kParamPackCtor);
    pack->count = 0u;
}

void destroyPack(ChildDevParamPackBuf* pack) {
    botw::abi::call<void>(0x0420cd64u, pack->data, kParamPackElemSize, kParamPackCapacity,
                          kParamPackDtor, 0u, 0u);
}

void addPackInt(ChildDevParamPackBuf* pack, s32 value, const char* key_str) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::abi::call<void>(0x030ec67cu, pack->data, value, key.ptr(), -1);
}

void addPackVec3(ChildDevParamPackBuf* pack, const sead::Vector3f* value, const char* key_str) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::abi::call<void>(0x030ec7dcu, pack->data, value, key.ptr(), -1);
}

void addPackBool(ChildDevParamPackBuf* pack, u8 value, const char* key_str) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::abi::call<void>(0x030ec860u, pack->data, static_cast<u32>(value), key.ptr(), -1);
}

void addPackActorLink(ChildDevParamPackBuf* pack, const void* link, const char* key_str) {
    botw::abi::call<void>(0x0378da88u, link);
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::abi::call<void>(0x030ec8d0u, pack->data, link, key.ptr(), -1);
}

void addPackFloat(ChildDevParamPackBuf* pack, f32 value, const char* key_str) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::abi::call<void>(0x030ec75cu, pack->data, key.ptr(), -1, value);
}

template <typename T>
void propagateDynamicParam(void* root, const T* value, const char* key_str, u32 direct_fn,
                           u32 impl_fn) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::GuestLocal<ChildDevGhsPmf> pmf;
    pmf->delta = 0;
    pmf->vindex = -1;
    pmf->fn = direct_fn;

    void* node = root;
    do {
        const u8 flags = fieldAt<u8>(node, 0x0bu);
        if ((flags & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                void* child = virtualCall<void*>(node, 0x0cu, 29u, i);
                botw::abi::call<void>(impl_fn, child, value, key.ptr(), pmf.ptr());
            }
            return;
        }
        botw::abi::call<void>(direct_fn, static_cast<u8*>(node) + 0x04u, value, key.ptr());
        if ((fieldAt<u8>(node, 0x0bu) & 0x10u) == 0u)
            return;
        node = virtualCall<void*>(node, 0x0cu, 25u);
    } while (node != nullptr);
}

bool isCurrentChildDone(const ksys::act::ai::Ai* self) {
    const auto* child =
        static_cast<const ksys::act::ai::ActionBase*>(virtualCall<void*>(self, 0x0cu, 25u));
    return aiIsChildFinished(child) || aiIsChildFailed(child);
}

} // namespace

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

bool SiteBossBowChildDeviceRoot::isParentDead_() const {
    if (!botw::abi::call<bool>(0x0378da88u, mParentActor))
        return true;

    const auto* link = reinterpret_cast<const ChildDevLinkData*>(mParentActor);
    botw::GuestLocal<ChildDevActorRefLocal> ref{};
    ref->acquired = 0u;
    ref->actor = 0u;
    ref->flag = 0u;

    if (static_cast<s32>(link->handleId) != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
        void* target =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr), static_cast<s32>(link->handleId),
                                   static_cast<u32>(link->handleFlag));
        if (target != nullptr) {
            target = dynamicCast<ChildDevActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    }

    const bool dead =
        static_cast<u32>(ref->actor) != 0u && botw::abi::call<bool>(0x030e7854u, ref.ptr());
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    return dead;
}

void SiteBossBowChildDeviceRoot::propagateTargetAndAngle_(f32 step_angle) {
    // 0x028ad288 returns the object it was called with; forward its result.
    void* self_after = botw::abi::call<void*>(0x028ad288u, this, 0u);
    botw::GuestLocal<sead::Vector3f> target_pos;
    if (botw::abi::call<bool>(0x028ad468u, self_after, target_pos.ptr())) {
        void* child = virtualCall<void*>(this, 0x0cu, 25u);
        propagateDynamicParam(child, target_pos.ptr(), rodataStr<0x101551e4u>("TargetPos"),
                              kSetVec3Fn, kSetVec3Impl);
    }
    botw::GuestLocal<sead::Vector3f> move_target_pos;
    if (botw::abi::call<bool>(0x028ad5f0u, this, move_target_pos.ptr())) {
        void* child = virtualCall<void*>(this, 0x0cu, 25u);
        propagateDynamicParam(child, move_target_pos.ptr(), rodataStr<0x101551f0u>("MoveTargetPos"),
                              kSetVec3Fn, kSetVec3Impl);
    }
    botw::GuestLocal<be<f32>> angle_param;
    *angle_param = step_angle;
    void* child = virtualCall<void*>(this, 0x0cu, 25u);
    propagateDynamicParam(child, angle_param.ptr(), rodataStr<0x10155220u>("XRotateAngle"),
                          kSetF32Fn, kSetF32Impl);
}

void SiteBossBowChildDeviceRoot::changeToSpawn_() {
    botw::GuestLocal<ChildDevParamPackBuf> pack;
    initPack(pack.ptr());
    addPackInt(pack.ptr(), static_cast<s32>(mBulletId), rodataStr<0x10155180u>("ID"));
    addPackActorLink(pack.ptr(), mParentActor, rodataStr<0x1015518cu>("ParentActor"));
    aiChangeChildRaw(this, strSpawn(),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    destroyPack(pack.ptr());
}

void SiteBossBowChildDeviceRoot::changeToGale_(f32 step_angle) {
    botw::GuestLocal<ChildDevParamPackBuf> pack;
    mRequestState = 7;
    initPack(pack.ptr());
    addPackInt(pack.ptr(), static_cast<s32>(mBulletId), rodataStr<0x10155180u>("ID"));
    addPackActorLink(pack.ptr(), mParentActor, rodataStr<0x1015518cu>("ParentActor"));
    addPackFloat(pack.ptr(), step_angle, rodataStr<0x10155220u>("XRotateAngle"));
    aiChangeChildRaw(this, strGaleShot(),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    destroyPack(pack.ptr());
}

void SiteBossBowChildDeviceRoot::changeToSky_(f32 step_angle) {
    botw::GuestLocal<ChildDevParamPackBuf> pack;
    mRequestState = 7;
    initPack(pack.ptr());
    addPackInt(pack.ptr(), static_cast<s32>(mBulletId), rodataStr<0x10155180u>("ID"));
    botw::GuestLocal<sead::Vector3f> target_pos;
    if (botw::abi::call<bool>(0x028ad468u, this, target_pos.ptr()))
        addPackVec3(pack.ptr(), target_pos.ptr(), rodataStr<0x101551e4u>("TargetPos"));
    botw::GuestLocal<sead::Vector3f> move_target_pos;
    if (botw::abi::call<bool>(0x028ad5f0u, this, move_target_pos.ptr()))
        addPackVec3(pack.ptr(), move_target_pos.ptr(), rodataStr<0x101551f0u>("MoveTargetPos"));
    addPackBool(pack.ptr(), static_cast<u8>(mIsIgnoreHeightOffset),
                rodataStr<0x10155198u>("IsIgnoreHightOffset"));
    addPackActorLink(pack.ptr(), mParentActor, rodataStr<0x1015518cu>("ParentActor"));
    addPackFloat(pack.ptr(), step_angle, rodataStr<0x10155220u>("XRotateAngle"));
    aiChangeChildRaw(this, strSkyShot(),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    destroyPack(pack.ptr());
}

void SiteBossBowChildDeviceRoot::changeToReflect_(f32 step_angle) {
    botw::GuestLocal<ChildDevParamPackBuf> pack;
    mRequestState = 7;
    initPack(pack.ptr());
    addPackInt(pack.ptr(), static_cast<s32>(mBulletId), rodataStr<0x10155180u>("ID"));
    botw::GuestLocal<sead::Vector3f> target_pos;
    if (botw::abi::call<bool>(0x028ad468u, this, target_pos.ptr()))
        addPackVec3(pack.ptr(), target_pos.ptr(), rodataStr<0x101551e4u>("TargetPos"));
    botw::GuestLocal<sead::Vector3f> move_target_pos;
    if (botw::abi::call<bool>(0x028ad5f0u, this, move_target_pos.ptr()))
        addPackVec3(pack.ptr(), move_target_pos.ptr(), rodataStr<0x101551f0u>("MoveTargetPos"));
    addPackActorLink(pack.ptr(), mParentActor, rodataStr<0x1015518cu>("ParentActor"));
    addPackBool(pack.ptr(), static_cast<u8>(mIsReflectAmongChild),
                rodataStr<0x101551acu>("IsReflectAmongChild"));
    addPackFloat(pack.ptr(), step_angle, rodataStr<0x10155220u>("XRotateAngle"));
    aiChangeChildRaw(this, strReflectShot(),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    destroyPack(pack.ptr());
}

void SiteBossBowChildDeviceRoot::updateLifetime_() {
    if (aiIsCurrentChildRaw(this, strDestroy()) ||
        aiIsCurrentChildRaw(this, strNaturalDisappear())) {
        return;
    }

    if (static_cast<s32>(mBulletId) == -1) {
        botw::abi::call<void>(0x037924b4u, &mLifeTimer);
        if (static_cast<f32>(mLifeTimer) > kAngularVelEps)
            return;
        botw::abi::call<void>(0x028ad8ecu, this);
        return;
    }

    if (!isParentDead_())
        return;

    const bool keep_alive_state = aiIsCurrentChildRaw(this, strNormalWait()) ||
                                  aiIsCurrentChildRaw(this, strAppear()) ||
                                  aiIsCurrentChildRaw(this, strSpawn());
    if (keep_alive_state) {
        botw::abi::call<void>(0x0378a24cu, rawPtr(mActor), 0u);
    } else {
        botw::abi::call<void>(0x028ad8ecu, this);
    }
}

void SiteBossBowChildDeviceRoot::calc_() {
    botw::abi::call<void>(0x028acc2cu, this);

    if (botw::abi::call<bool>(0x028acfb8u, this) && !aiIsCurrentChildRaw(this, strDestroy())) {
        botw::abi::call<void>(0x028ad2dcu, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, strDestroy()) ||
        aiIsCurrentChildRaw(this, strNaturalDisappear())) {
        return;
    }

    mXRotateSpeed = *mXRotateSpeed_s;
    f32 step_angle = static_cast<f32>(mXRotateSpeed) * getTimeScale();
    if (botw::abi::call<bool>(0x02b62774u))
        step_angle *= static_cast<f32>(*mSlowRate_s);

    if (aiIsCurrentChildRaw(this, strNormalWait())) {
        void* child = virtualCall<void*>(this, 0x0cu, 25u);
        if (aiIsChildFailed(static_cast<const ksys::act::ai::ActionBase*>(child))) {
            botw::abi::call<void>(0x028ad2dcu, this);
            return;
        }
    }

    const bool is_attack_child =
        aiIsCurrentChildRaw(this, strNormalWait()) || aiIsCurrentChildRaw(this, strGaleShot()) ||
        aiIsCurrentChildRaw(this, strSkyShot()) || aiIsCurrentChildRaw(this, strReflectShot());
    if (is_attack_child)
        propagateTargetAndAngle_(step_angle);

    if (aiIsCurrentChildRaw(this, strAppear()) && isCurrentChildDone(this) &&
        static_cast<s32>(mBulletId) != -1) {
        if (static_cast<s32>(mPendingState) == 7) {
            mRequestState = 3;
        } else {
            mRequestState = mPendingState;
            mPendingState = 7;
        }
    }

    if (aiIsCurrentChildRaw(this, strSpawnWait()) && static_cast<s32>(mRequestState) == 1) {
        mRequestState = 7;
        changeToSpawn_();
    } else {
        bool ready_to_spawn = false;
        if (aiIsCurrentChildRaw(this, strNormalWait())) {
            auto* actor = rawPtr(mActor);
            if (rawPtr(fieldAt<gptr<void>>(actor, 0xfcu)) != nullptr) {
                ready_to_spawn = true;
            } else if (void* sub = rawPtr(fieldAt<gptr<void>>(actor, 0x4fcu));
                       sub != nullptr &&
                       (static_cast<u32>(fieldAt<be<u32>>(sub, 0x0u)) & 0x20000u) != 0u) {
                ready_to_spawn = true;
            }
        }
        if (ready_to_spawn) {
            changeToSpawn_();
        } else if (aiIsCurrentChildRaw(this, strSpawn()) && static_cast<s32>(mRequestState) == 2) {
            mRequestState = 7;
            aiChangeChildRaw(this, strAppear());
        } else if (aiIsCurrentChildRaw(this, strAppear()) && isCurrentChildDone(this) &&
                   static_cast<s32>(mBulletId) == -1) {
            if (void* phys = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0xf4u))) {
                botw::abi::call<void>(0x03489708u, phys,
                                      &botw::global_at<sead::Vector3f, 0x10549dd0u>(),
                                      kAngularVelEps);
            }
        } else if (static_cast<s32>(mRequestState) == 4) {
            changeToGale_(step_angle);
        } else if (static_cast<s32>(mRequestState) == 5) {
            changeToSky_(step_angle);
        } else if (static_cast<s32>(mRequestState) == 6) {
            changeToReflect_(step_angle);
        } else {
            bool to_wait = false;
            if (aiIsCurrentChildRaw(this, strSkyShot())) {
                if (isCurrentChildDone(this)) {
                    to_wait = true;
                } else {
                    void* child = virtualCall<void*>(this, 0x0cu, 25u);
                    if (aiIsChildChangeable(static_cast<const ksys::act::ai::ActionBase*>(child)) &&
                        static_cast<s32>(mRequestState) == 3) {
                        to_wait = true;
                    }
                }
            } else {
                bool gale_active = false;
                if (aiIsCurrentChildRaw(this, strGaleShot()))
                    gale_active = isCurrentChildDone(this);
                if (gale_active || static_cast<s32>(mRequestState) == 3)
                    to_wait = true;
            }
            if (to_wait)
                botw::abi::call<void>(0x028ad7a4u, this);
        }
    }

    updateLifetime_();
}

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
BOTW_EXPORT(0x028ada78, &SiteBossBowChildDeviceRoot::calc_);
BOTW_EXPORT(0x028aeb04, &SiteBossBowChildDeviceRoot::leave_);
BOTW_EXPORT(0x028aeb08, &SiteBossBowChildDeviceRoot::loadParams_);
BOTW_EXPORT(0x028aeb9c, &SiteBossBowChildDeviceRoot::handleMessage_);
} // namespace uking::ai
