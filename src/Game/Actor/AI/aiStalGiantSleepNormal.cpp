#include "Game/Actor/AI/aiStalGiantSleepNormal.h"

#include <bit>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void acquireGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
#else
    (void)lock_addr;
#endif
}

void releaseGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
#else
    (void)lock_addr;
#endif
}

bool isCurrentChildGuest(ksys::act::ai::Ai* self, u32 guest_str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(guest_str_addr));
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

struct ModelSubView {
    BOTW_PAD(0x00, 0x34);
    u8 flag34{};
};
BOTW_CHECK_OFFSET(ModelSubView, flag34, 0x34);

struct ModelCtrlView {
    BOTW_PAD(0x00, 0x1c4);
    gptr<ModelSubView> sub{};
};
BOTW_CHECK_OFFSET(ModelCtrlView, sub, 0x1c4);

struct ActorStateView {
    BOTW_PAD(0x00, 0xac);
    be<s32> state{};
};
BOTW_CHECK_OFFSET(ActorStateView, state, 0xac);

struct StalGiantActorView {
    BOTW_PAD(0x00, 0x38c);
    gptr<ModelCtrlView> modelCtrl{};
    gptr<ActorStateView> stateCtrl{};
};
BOTW_CHECK_OFFSET(StalGiantActorView, modelCtrl, 0x38c);
BOTW_CHECK_OFFSET(StalGiantActorView, stateCtrl, 0x390);

} // namespace

StalGiantSleepNormal* StalGiantSleepNormal::construct(StalGiantSleepNormal* self,
                                                      const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<StalGiantSleepNormal*>(kOperatorNew, 0x84u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1015e528u);
    self->mWakeRadius_s = nullptr;
    fieldAt<be<u32>>(self, 0x24u) = 0u;
    fieldAt<be<u32>>(self, 0x28u) = 0u;
    fieldAt<sead::Vector3f>(self, 0x2cu) = botw::global_at<sead::Vector3f, 0x10549dd0u>();

    fieldAt<be<u32>>(self, 0x58u) = 0x1015e3ecu;
    botw::abi::call<void>(0x0378dca0u, &fieldAt<u8>(self, 0x38u));
    fieldAt<be<u32>>(self, 0x44u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x48u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x4cu) = 0u;
    fieldAt<be<u32>>(self, 0x50u) = 0u;
    fieldAt<u8>(self, 0x54u) = 0u;
    fieldAt<be<u32>>(self, 0x58u) = 0x1015e43cu;

    botw::abi::call<void>(0x0378dca0u, &fieldAt<u8>(self, 0x5cu));
    fieldAt<be<u32>>(self, 0x68u) = 0u;
    fieldAt<be<u32>>(self, 0x6cu) = 0u;
    self->mSavedFlag70 = 0u;
    self->mSavedFlag71 = 0u;
    self->mFlag72 = 0u;
    fieldAt<gptr<ksys::act::Actor>>(self, 0x74u) = self->mActor;
    self->mField78 = 0.0f;
    self->mField7c = 0.0f;
    self->mField80 = 0.0f;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void StalGiantSleepNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x028f9bc4u, this);
    const f32 radius = *rawPtr(mWakeRadius_s);
    mField7c = radius;
    mField78 = radius;
    mField80 = -1.0f;
    mFlag72 = 0;

    auto* actor = reinterpret_cast<StalGiantActorView*>(rawPtr(mActor));
    if (auto* modelCtrl = rawPtr(actor->modelCtrl)) {
        mSavedFlag70 = botw::abi::call<u8>(0x0317f544u, modelCtrl);
        u8 flag71 = 0;
        if (auto* sub = rawPtr(modelCtrl->sub)) {
            if (sub->flag34 != 0)
                flag71 = 1;
        }
        mSavedFlag71 = flag71;
        botw::abi::call<void>(0x0317f638u, modelCtrl);
    }

    auto* curActor = reinterpret_cast<StalGiantActorView*>(rawPtr(mActor));
    if (static_cast<s32>(rawPtr(curActor->stateCtrl)->state) == 5)
        botw::abi::call<void>(0x028f9db0u, this);
    else
        botw::abi::call<void>(0x028f9d20u, this);
}

bool StalGiantSleepNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc64u, 0x1048dc68u, 0x1015e3bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015e3acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015e39cu>>(type);
}

void StalGiantSleepNormal::calc_() {
    auto* child = vcallGetCurrentChild();

    if (detail::readField<u8>(this, 0x54) != 0u) {
        if (!isCurrentChildGuest(this, 0x1015e4a4u) &&
            botw::abi::call<u32>(0x028f9ed4u, this) == 0u) {
            auto* const actor = rawPtr(mActor);
            void* const link_slot = botw::abi::call<void*>(0x0294e3b8u, actor);
            if (link_slot != nullptr && botw::abi::call<u32>(0x0378da88u, link_slot) == 0u) {
                botw::GuestLocal<detail::LocalStorage<0xc>> link_buf{};
                detail::writeField<u8>(link_buf.ptr(), 0x0, 0u);
                detail::writeField<u32>(link_buf.ptr(), 0x4, 0u);
                detail::writeField<u8>(link_buf.ptr(), 0x8, 0u);

                const s32 link_id = detail::readField<s32>(this, 0x60);
                if (link_id == -1) {
                    botw::abi::call<void>(0x031f9dc0u, link_buf.ptr(), nullptr);
                    botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
                } else {
                    void* const mgr_id = detail::readPtr(this, 0x5c);
                    void* const lock = botw::abi::call<void*>(0x0378d87cu, mgr_id);
                    const u8 gen = detail::readField<u8>(this, 0x64);
                    void* resolved =
                        botw::abi::call<void*>(0x0378d8dcu, mgr_id, link_id, static_cast<u32>(gen));
                    u32 acquired = 0u;
                    if (resolved != nullptr) {
                        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                            detail::writeGlobal<u32>(0x10485cd8u, 1u);
                            detail::writeGlobal<u32>(0x10485cdcu, 0x1015e3ccu);
                        }
                        if (detail::vcallAt<u32>(resolved, 0xe8, 0x0c,
                                                 botw::global_ptr_at<u8, 0x10485cdcu>()) == 0u) {
                            resolved = nullptr;
                        }
                        acquired = botw::abi::call<u32>(0x031f9dc0u, link_buf.ptr(), resolved);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                    if (acquired != 0u) {
                        void* const sub = botw::abi::call<void*>(0x030e3a9cu, link_buf.ptr());
                        botw::abi::call<void>(0x0294e1d0u, actor, detail::fieldPtr(this, 0x5c), sub,
                                              nullptr);
                    }
                    botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
                }
            }
        }
        detail::writeField<u8>(this, 0x54, 0u);
        botw::abi::call<void>(0x0378da14u, detail::fieldPtr(this, 0x38));
        detail::vcallAt<void>(detail::fieldPtr(this, 0x38), 0x20, 0x1c);
    }

    const f32 threshold = detail::readGlobal<f32>(0x1015e4a0u);
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (isCurrentChildGuest(this, 0x1015e4bcu)) {
            if (static_cast<u8>(mFlag72) == 0u || static_cast<f32>(mField78) > threshold) {
                if (botw::abi::call<u32>(0x028f9ed4u, this) == 0u)
                    botw::abi::call<void>(0x028f9d20u, this);
                else
                    botw::abi::call<void>(0x028f9f84u, this);
                return;
            }
            botw::abi::call<void>(0x028f9edcu, this);
            return;
        }
        if (isCurrentChildGuest(this, 0x1015e4c8u)) {
            botw::abi::call<void>(0x028f9edcu, this);
            return;
        }
        if (isCurrentChildGuest(this, 0x1015e4acu)) {
            if (detail::readField<u8>(detail::readPtr(this, 0x28), 0x0) != 0u) {
                botw::abi::call<void>(0x028f9f94u, this);
                return;
            }
            setFinished();
            return;
        }
        if (isCurrentChildGuest(this, 0x1015e4a4u)) {
            botw::abi::call<void>(0x0378a374u, rawPtr(mActor), 0u);
            return;
        }
        setFinished();
        return;
    }

    if (aiIsChildChangeable(child)) {
        isCurrentChildGuest(this, 0x1015e4c8u);
        if (isCurrentChildGuest(this, 0x1015e4bcu)) {
            if (botw::abi::call<u32>(0x028f9ed4u, this) != 0u) {
                botw::abi::call<void>(0x028f9f84u, this);
                return;
            }
            if (botw::abi::call<u32>(0x028fa1f8u, this) != 0u) {
                if (detail::readField<u8>(detail::readPtr(this, 0x28), 0x0) != 0u)
                    botw::abi::call<void>(0x028f9f94u, this);
                else
                    botw::abi::call<void>(0x028f9edcu, this);
            }
        } else if (isCurrentChildGuest(this, 0x1015e4c8u)) {
            if (static_cast<u8>(mFlag72) == 0u || static_cast<f32>(mField78) > threshold) {
                if (botw::abi::call<u32>(0x028fa1f8u, this) != 0u)
                    mFlag72 = 1u;
            } else {
                botw::abi::call<void>(0x028f9edcu, this);
            }
        }
    }

    if (isCurrentChildGuest(this, 0x1015e4c8u)) {
        if (botw::abi::call<u32>(0x028f9ed4u, this) != 0u) {
            botw::abi::call<void>(0x028f9edcu, this);
        } else if (static_cast<u8>(mFlag72) == 0u) {
            return;
        } else if (static_cast<f32>(mField78) <= threshold) {
            botw::abi::call<void>(0x028f9edcu, this);
        }
    }

    if (static_cast<u8>(mFlag72) != 0u)
        botw::abi::call<void>(0x03125264u, &mField74);
}

bool StalGiantSleepNormal::handleMessage_(const ksys::Message& msg) {
    if (isCurrentChildGuest(this, 0x1015e514u) || detail::readField<u8>(this, 0x54) != 0u)
        return false;

    if (msgType(msg) != 0x080000b8u)
        return false;

    void* const data = msgData(msg);
    if (data == nullptr)
        return false;

    void* const lock_addr = detail::addOffset(data, 0x0c);
    acquireGuestSpinLock(lock_addr);
    botw::abi::call<void>(0x0378dc60u, detail::fieldPtr(this, 0x5c), data);
    botw::abi::call<void>(0x04005140u);
    releaseGuestSpinLock(lock_addr);

    detail::writeField<u8>(this, 0x54, 1u);
    const void* const sender = msgSender(msg);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 word = detail::readField<u32>(sender, static_cast<s32>(i * 4u));
        detail::writeField<u32>(this, static_cast<s32>(0x44u + i * 4u), word);
    }
    return true;
}

BOTW_EXPORT(0x028f98b8, &StalGiantSleepNormal::construct);
BOTW_EXPORT(0x028f9df4, &StalGiantSleepNormal::enter_);
BOTW_EXPORT(0x028fa2dc, &StalGiantSleepNormal::calc_);
BOTW_EXPORT(0x028faee4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028faf20, &aiPostLeave);
BOTW_EXPORT(0x028faf30, &StalGiantSleepNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028fab00, &StalGiantSleepNormal::handleMessage_);

} // namespace uking::ai
