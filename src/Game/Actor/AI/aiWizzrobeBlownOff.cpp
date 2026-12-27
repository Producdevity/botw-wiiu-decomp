#include "Game/Actor/AI/aiWizzrobeBlownOff.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using WizzrobeBlownOffActorRtti =
    sead::RuntimeTypeInfo::TypeNode<0x10486330u, 0x10486334u, 0x10173768u>;

bool isCurrentChildNamed(const ksys::act::ai::Ai* self, const char* name) {
    botw::GuestLocal<sead::SafeString> key(name);
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

void* castWizzrobeActor(void* actor) {
    const auto* type = WizzrobeBlownOffActorRtti::get();
    if (!actor) {
        return nullptr;
    }
    return virtualCall<u32>(actor, 0xe8u, 0u, type) != 0u ? actor : nullptr;
}

bool isChildFinishedOrFailed(const void* child) {
    return virtualCall<u32>(child, 0x0cu, 4u) != 0u || virtualCall<u32>(child, 0x0cu, 3u) != 0u;
}

} // namespace

void WizzrobeBlownOff::calc_() {
    const char* const kFrozen = rodataStr<0x1017382cu>("\xe5\x87\x8d\xe7\xb5\x90");
    const char* const kDrown = rodataStr<0x10173834u>("\xe6\xb0\xb4\xe6\xad\xbb");
    const char* const kGetUp =
        rodataStr<0x1017383cu>("\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8a");
    const char* const kChanceGetUp =
        rodataStr<0x1017384cu>("\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xb3\xe3\x82\xb9\xe8\xb5\xb7"
                               "\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8a");
    const char* const kChanceTime =
        rodataStr<0x10173868u>("\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xb3\xe3\x82\xb9\xe3\x82\xbf"
                               "\xe3\x82\xa4\xe3\x83\xa0");
    const char* const kGetUpFrozen =
        rodataStr<0x10173880u>("\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8a"
                               "\xe5\x87\x8d\xe7\xb5\x90");
    const char* const kChanceFrozen =
        rodataStr<0x10173898u>("\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xb3\xe3\x82\xb9\xe5\x87\x8d"
                               "\xe7\xb5\x90");

    void* child = vcallSelf<void*, 0xd4u>(this);
    if (isCurrentChildNamed(this, kChanceTime) || isCurrentChildNamed(this, kChanceGetUp) ||
        isCurrentChildNamed(this, kFrozen) || isCurrentChildNamed(this, kGetUpFrozen) ||
        isCurrentChildNamed(this, kChanceFrozen)) {
        void* mgr = botw::abi::call<void*>(0x02b62bc8u, rawPtr(mActor));
        if (mgr != nullptr && (static_cast<u16>(fieldAt<be<u16>>(mgr, 0x18eu)) & 0x2u) != 0u) {
            void* damage = virtualCall<void*>(mgr, 0x1cu, 7u);
            if (botw::abi::call<u32>(0x02b72674u, damage) != 0u) {
                botw::abi::call<void>(0x0297e644u, this, 0u);
                return;
            }
        }
        if (isChildFinishedOrFailed(child) && isCurrentChildNamed(this, kChanceGetUp)) {
            botw::abi::call<void>(0x0297e66cu, this, 0u);
            return;
        }
    }

    if (isCurrentChildNamed(this, kGetUp) || isCurrentChildNamed(this, kChanceGetUp)) {
        if (void* actor = castWizzrobeActor(rawPtr(mActor))) {
            if (virtualCall<u32>(actor, 0xe8u, 150u, 3u) != 0u &&
                !isCurrentChildNamed(this, kFrozen) && !isCurrentChildNamed(this, kChanceFrozen)) {
                botw::abi::call<void>(0x0297e684u, this, 0u);
                return;
            }
        }
    }

    child = vcallSelf<void*, 0xd4u>(this);
    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x101737b8u>());
    if (isChildFinishedOrFailed(child)) {
        if (isCurrentChildNamed(this, kDrown)) {
            botw::abi::call<void>(0x0294ba9cu, rawPtr(mActor), 0u);
            return;
        }
        if (isCurrentChildNamed(this, kGetUp) || isCurrentChildNamed(this, kChanceTime)) {
            botw::abi::call<void>(kActionSetFinished, this);
            return;
        }
        if (botw::abi::call<u32>(0x0297e79cu, this) != 0u) {
            botw::abi::call<void>(0x0297e824u, this, 0u);
            return;
        }
        void* actor = castWizzrobeActor(rawPtr(mActor));
        if (!actor) {
            return;
        }
        const f32 water_param =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(this, 0x20u)), 0x0u));
        if (!(water_param < zero) && (virtualCall<u32>(actor, 0xe8u, 150u, 7u) != 0u ||
                                      virtualCall<u32>(actor, 0xe8u, 150u, 8u) != 0u)) {
            botw::abi::call<void>(0x0297e824u, this, 0u);
            return;
        }
        if (virtualCall<u32>(actor, 0xe8u, 150u, 3u) != 0u) {
            botw::abi::call<void>(0x0297e854u, this, 0u);
            return;
        }
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(this, 0x24u)), 0x0u) == 0u) {
            const f32 front_y = static_cast<f32>(fieldAt<be<f32>>(rawPtr(mActor), 0x210u));
            const f32 abs_angle = std::fabs(botw::abi::call<f32>(0x04211088u, front_y));
            const f32 neg_eps = static_cast<f32>(botw::global_at<be<f32>, 0x10173824u>());
            const f32 pos_eps = static_cast<f32>(botw::global_at<be<f32>, 0x10173828u>());
            if (!(neg_eps > abs_angle) && !(abs_angle > pos_eps)) {
                botw::abi::call<void>(kActionSetFinished, this);
                return;
            }
        }
        botw::abi::call<void>(0x0297e90cu, this, 0u);
        return;
    }

    child = vcallSelf<void*, 0xd4u>(this);
    if (virtualCall<u32>(child, 0x0cu, 5u) == 0u) {
        return;
    }
    if ((isCurrentChildNamed(this, kFrozen) || isCurrentChildNamed(this, kGetUpFrozen) ||
         isCurrentChildNamed(this, kChanceFrozen)) &&
        botw::abi::call<u32>(0x0297e79cu, this) != 0u) {
        botw::abi::call<void>(0x0297e824u, this, 0u);
        return;
    }

    void* actor = castWizzrobeActor(rawPtr(mActor));
    if (!actor) {
        return;
    }
    const f32 water_param =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(this, 0x20u)), 0x0u));
    if (!(water_param < zero) &&
        (virtualCall<u32>(actor, 0xe8u, 150u, 7u) != 0u ||
         virtualCall<u32>(actor, 0xe8u, 150u, 8u) != 0u) &&
        !isCurrentChildNamed(this, kDrown)) {
        botw::abi::call<void>(0x0297e824u, this, 0u);
        return;
    }
    if (virtualCall<u32>(actor, 0xe8u, 150u, 3u) != 0u && !isCurrentChildNamed(this, kFrozen) &&
        !isCurrentChildNamed(this, kGetUpFrozen) && !isCurrentChildNamed(this, kChanceFrozen)) {
        botw::abi::call<void>(0x0297e854u, this, 0u);
    }
}

bool WizzrobeBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2e0u, 0x1048e2e4u, 0x10173738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10173728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10173718u>>(type);
}

BOTW_EXPORT(0x0297e5e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0297e944, &WizzrobeBlownOff::calc_);
BOTW_EXPORT(0x0297f680, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0297f6bc, &aiPostLeave);
BOTW_EXPORT(0x0297f6c8, &WizzrobeBlownOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
