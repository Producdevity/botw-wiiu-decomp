#include "Game/Actor/AI/aiStalGiantSleepNormal.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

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

BOTW_EXPORT(0x028f98b8, &StalGiantSleepNormal::construct);
BOTW_EXPORT(0x028f9df4, &StalGiantSleepNormal::enter_);
BOTW_EXPORT(0x028faee4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028faf20, &aiPostLeave);
BOTW_EXPORT(0x028faf30, &StalGiantSleepNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
