// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/AI/aiRootAi.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiClassDef.h"

namespace ksys::act::ai {

namespace {

constexpr u32 kExternalVelocityFlag = 0x200u;

template <typename T, AIDefParamType Type, u32 DefaultAddr>
bool getParamOrDefault(const ParamPack& pack, gptr<T>* value, const sead::SafeString& key) {
    if (pack.getPtrGeneric<T, Type>(value, key))
        return true;
    *value = botw::global_ptr_at<T, DefaultAddr>();
    return false;
}

} // namespace

const char* getDefaultAiName(s32 root_idx) {
    constexpr s32 kNumNames = 2;
#if BOTW_GUEST_LAYOUT
    // The index is only checked against the upper bound.
    constexpr u32 kNames = 0x1046cd20u;
    if (root_idx < kNumNames) {
        const u32 offset = static_cast<u32>(root_idx) * static_cast<u32>(sizeof(gptr<const char>));
        return *botw::guest_to_host<gptr<const char>>(kNames + offset);
    }
    return botw::guest_to_host<const char>(0x102883b4u);
#else
    static constexpr const char* sNames[kNumNames] = {"DemoRootAI", "Root"};
    return root_idx >= 0 && root_idx < kNumNames ? sNames[root_idx] : "";
#endif
}

bool RootAi::isActorDeletedOrDeleting() const { return mActor->isDeletedOrDeleting(); }

bool RootAi::loadMapUnitParams(const AIDef& def, sead::Heap* heap) {
    return mMapUnitParams.load(mActor, def, heap, AIDefInstParamKind::MapUnit);
}

bool RootAi::loadAITreeParams(const AIDef& def, sead::Heap* heap) {
    return mAiTreeParams.load(mActor, def, heap, AIDefInstParamKind::AITree);
}

bool RootAi::getMapUnitParam(gptr<const be<s32>>* value, const sead::SafeString& key) const {
    return getParamOrDefault<const be<s32>, AIDefParamType::Int, 0x102881fcu>(mMapUnitParams, value,
                                                                              key);
}

bool RootAi::getMapUnitParam(gptr<const sead::Vector3f>* value, const sead::SafeString& key) const {
    return getParamOrDefault<const sead::Vector3f, AIDefParamType::Vec3, 0x10549dd0u>(
        mMapUnitParams, value, key);
}

bool RootAi::getMapUnitParam(gptr<const be<bool>>* value, const sead::SafeString& key) const {
    return getParamOrDefault<const be<bool>, AIDefParamType::Bool, 0x10288204u>(mMapUnitParams,
                                                                                value, key);
}

bool RootAi::getAITreeVariable(gptr<sead::SafeString>* value, const sead::SafeString& key) const {
    return getParamOrDefault<sead::SafeString, AIDefParamType::String, 0x1054b598u>(mAiTreeParams,
                                                                                    value, key);
}

bool RootAi::getAITreeVariable(gptr<be<s32>>* value, const sead::SafeString& key) const {
    return getParamOrDefault<be<s32>, AIDefParamType::Int, 0x1046cd28u>(mAiTreeParams, value, key);
}

bool RootAi::getAITreeVariable(gptr<be<f32>>* value, const sead::SafeString& key) const {
    return getParamOrDefault<be<f32>, AIDefParamType::Float, 0x1046cd30u>(mAiTreeParams, value,
                                                                          key);
}

bool RootAi::getAITreeVariable(gptr<sead::Vector3f>* value, const sead::SafeString& key) const {
    return getParamOrDefault<sead::Vector3f, AIDefParamType::Vec3, 0x1054b5e4u>(mAiTreeParams,
                                                                                value, key);
}

bool RootAi::getAITreeVariable(gptr<be<bool>>* value, const sead::SafeString& key) const {
    return getParamOrDefault<be<bool>, AIDefParamType::Bool, 0x1046cd38u>(mAiTreeParams, value,
                                                                          key);
}

bool RootAi::getAITreeVariable(gptr<gptr<void>>* value, const sead::SafeString& key) const {
    return getParamOrDefault<gptr<void>, AIDefParamType::AITreeVariablePointer, 0x1046cd34u>(
        mAiTreeParams, value, key);
}

bool RootAi::getAITreeVariable(gptr<be<u32>>* value, const sead::SafeString& key) const {
    return getParamOrDefault<be<u32>, AIDefParamType::UInt, 0x1046cd2cu>(mAiTreeParams, value, key);
}

void RootAi::setBehavior(Behavior* behavior) {
    behavior->onSet(getBehaviorList(behavior), &mPendingBehaviors);
}

void RootAi::resetBehavior(Behavior* behavior) {
    behavior->onReset(getBehaviorList(behavior), &mPendingBehaviors);
}

void RootAi::calcBehaviorList(Behavior* first) {
    for (Behavior* behavior = first; behavior; behavior = behavior->mNextActive)
        behavior->callCalc();
}

void RootAi::setExternalVelocity(const sead::Vector3f& velocity, const sead::Vector3f& vec,
                                 f32 value) {
    mFlags1.set(kExternalVelocityFlag);
    ParamPack::copyVariable(&mExternalVelocity, velocity);
    ParamPack::copyVariable(&_c0, vec);
    _cc = value;
}

BOTW_EXPORT(0x0315aeb8, &RootAi::isDemoRootAIActive);
BOTW_EXPORT(0x0315aec8, &RootAi::isActorDeletedOrDeleting);
BOTW_EXPORT(0x0315af04, &getDefaultAiName);
BOTW_EXPORT(0x0315af28, &RootAi::setExternalVelocity);
BOTW_EXPORT(0x0315b35c, &RootAi::loadMapUnitParams);
BOTW_EXPORT(0x0315b378, &RootAi::loadAITreeParams);

BOTW_EXPORT_OVERLOAD(0x0315b8f4,
                     bool (RootAi::*)(gptr<const be<s32>>*, const sead::SafeString&) const,
                     &RootAi::getMapUnitParam);
BOTW_EXPORT_OVERLOAD(0x0315b9d4,
                     bool (RootAi::*)(gptr<const sead::Vector3f>*, const sead::SafeString&) const,
                     &RootAi::getMapUnitParam);
BOTW_EXPORT_OVERLOAD(0x0315ba44,
                     bool (RootAi::*)(gptr<const be<bool>>*, const sead::SafeString&) const,
                     &RootAi::getMapUnitParam);
BOTW_EXPORT_OVERLOAD(0x0315bab4,
                     bool (RootAi::*)(gptr<sead::SafeString>*, const sead::SafeString&) const,
                     &RootAi::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x0315bb24, bool (RootAi::*)(gptr<be<s32>>*, const sead::SafeString&) const,
                     &RootAi::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x0315bb94, bool (RootAi::*)(gptr<be<f32>>*, const sead::SafeString&) const,
                     &RootAi::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x0315bc04,
                     bool (RootAi::*)(gptr<sead::Vector3f>*, const sead::SafeString&) const,
                     &RootAi::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x0315bc74, bool (RootAi::*)(gptr<be<bool>>*, const sead::SafeString&) const,
                     &RootAi::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x0315bce4, bool (RootAi::*)(gptr<gptr<void>>*, const sead::SafeString&) const,
                     &RootAi::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x0315bd54, bool (RootAi::*)(gptr<be<u32>>*, const sead::SafeString&) const,
                     &RootAi::getAITreeVariable);
// Second copies of the Vec3 and Bool variants; the Switch version has them as well.
BOTW_EXPORT_OVERLOAD(0x0315bdc4,
                     bool (RootAi::*)(gptr<sead::Vector3f>*, const sead::SafeString&) const,
                     &RootAi::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x0315be34, bool (RootAi::*)(gptr<be<bool>>*, const sead::SafeString&) const,
                     &RootAi::getAITreeVariable);

BOTW_EXPORT(0x0315bf3c, &RootAi::setBehavior);
BOTW_EXPORT(0x0315bf84, &RootAi::resetBehavior);
BOTW_EXPORT(0x0315bfcc, &RootAi::calcBehaviorList);

} // namespace ksys::act::ai
