// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKokkoMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void KokkoMove::leave_() {
    void* nav = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!nav || !obj)
        return;
    if (!detail::readBool(*mAvoidPlayer_s)) {
        botw::abi::call<void>(0x03471628u, nav);
    }
    botw::abi::call<void>(0x0344a2b8u, obj, 1.0f);
    botw::abi::call<void>(0x0344a2c8u, obj, 0.0f);
    botw::abi::call<void>(0x03448b44u, obj, 0.0f);
}

void KokkoMove::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAngularSpeed_s, "AngularSpeed");
    getStaticParam(&mNavMeshGoalDistanceTolerance_s, "NavMeshGoalDistanceTolerance");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mIsCancelRequestedPathFirst_s, "IsCancelRequestedPathFirst");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mAvoidPlayer_s, "AvoidPlayer");
    getStaticParam(&mUseLocalSteering_s, "UseLocalSteering");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool KokkoMove::init_(sead::Heap* heap) { return true; }

bool KokkoMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489844u, 0x10489840u, 0x100758e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100758d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100758c4u>>(type);
}

BOTW_EXPORT(0x022c6f54, &KokkoMove::leave_);
BOTW_EXPORT(0x022c7020, &KokkoMove::loadParams_);

BOTW_EXPORT(0x022c5eb8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c5f0c, &KokkoMove::init_);
BOTW_EXPORT(0x022c756c, &KokkoMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
