// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkFourFootActorLustGrass.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ActorView {
    BOTW_PAD(0x00, 0x330);
    gptr<void> mModelList{};
};
BOTW_CHECK_OFFSET(ActorView, mModelList, 0x330);

} // namespace

bool ForkFourFootActorLustGrass::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ad8u, 0x10488adcu, 0x10052c28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10052c18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10052c08u>>(type);
}

bool ForkFourFootActorLustGrass::init_(sead::Heap* /*heap*/) {
    auto* actor = reinterpret_cast<ActorView*>(detail::ptrOf(mActor));
    void* model_list = detail::ptrOf(actor->mModelList);
    if (model_list != nullptr) {
        sead::SafeString* names[4] = {&mNode1Name_s, &mNode2Name_s, &mNode3Name_s, &mNode4Name_s};
        for (s32 i = 0; i < 4; ++i) {
            botw::abi::call<void>(0x0398863cu, mBones[i].mData, model_list, names[i]);
        }
    }
    for (s32 i = 0; i < 4; ++i) {
        mBoneIndices[i] = -1;
    }
    return true;
}

void ForkFourFootActorLustGrass::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    for (s32 i = 0; i < 4; ++i)
        mNodeRadii[i] = static_cast<f32>(static_cast<f64>(static_cast<f32>(*mMinRadius_s)));
    mIsEnded = false;
    mFlags.set(Flag_Changeable);
}

void ForkFourFootActorLustGrass::leave_() {}

void ForkFourFootActorLustGrass::loadParams_() {
    getStaticParam(&mMaxRadius_s, "MaxRadius");
    getStaticParam(&mMinRadius_s, "MinRadius");
    getStaticParam(&mNode1Name_s, "Node1Name");
    getStaticParam(&mNode2Name_s, "Node2Name");
    getStaticParam(&mNode3Name_s, "Node3Name");
    getStaticParam(&mNode4Name_s, "Node4Name");
    getStaticParam(&mWorldOffset_s, "WorldOffset");
    getStaticParam(&mRadSpd_s, "RadSpd");
    getAITreeVariable(&mGanonBeastGrudgeMarkMgr_a, "GanonBeastGrudgeMarkMgr");
}

bool ForkFourFootActorLustGrass::hasUpdateForPreDeleteCb() { return true; }

bool ForkFourFootActorLustGrass::updateForPreDelete() {
    botw::abi::call<void>(0x02b85c0cu, detail::fieldPtr(this, 0x48));
    return true;
}

BOTW_EXPORT(0x02206698, &ForkFourFootActorLustGrass::init_);
BOTW_EXPORT(0x02206770, &ForkFourFootActorLustGrass::enter_);
BOTW_EXPORT(0x02206c98, &ForkFourFootActorLustGrass::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0220696c, &ForkFourFootActorLustGrass::leave_);
BOTW_EXPORT(0x02206970, &ForkFourFootActorLustGrass::loadParams_);
BOTW_EXPORT(0x02206d54, &ForkFourFootActorLustGrass::updateForPreDelete);

BOTW_EXPORT(0x02206d7c, &ForkFourFootActorLustGrass::hasUpdateForPreDeleteCb);

} // namespace uking::action
