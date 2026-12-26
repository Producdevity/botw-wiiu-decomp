// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAtOnWait.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct BodySet {
    BOTW_PAD(0x00, 0x0c);
    be<s32> mBodyNum;
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<void>> mBodies;

    void* getBody(s32 index) const {
        return static_cast<u32>(index) < static_cast<u32>(mBodyNum)
                   ? detail::ptrOf(detail::ptrOf(mBodies)[index])
                   : nullptr;
    }
};
BOTW_CHECK_OFFSET(BodySet, mBodyNum, 0x0c);
BOTW_CHECK_OFFSET(BodySet, mBodies, 0x14);

const BodySet* findAttackBodies(void* actor) {
    constexpr u32 kGetAttackSensorName = 0x02c1960cu;
    constexpr u32 kFindBodySet = 0x037a7ef0u;
    const auto* name = botw::abi::call<const sead::SafeString*>(kGetAttackSensorName);
    name->callAssureTermination();
    return botw::abi::call<const BodySet*>(kFindBodySet, actor, name->cstr());
}

} // namespace

void AtOnWait::loadParams_() { getStaticParam(&mAtkAttrType_s, "AtkAttrType"); }

bool AtOnWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d80u, 0x10486d84u, 0x1001e568u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001e558u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001e548u>>(type);
}

void AtOnWait::calc_() {
    constexpr u32 kSetTransform = 0x03489a80u;
    auto* actor = actor::actorView(mActor);
    const auto* bodies = findAttackBodies(actor);
    if (bodies == nullptr)
        return;
    const s32 num = bodies->mBodyNum;
    for (s32 i = 0; i < num; ++i) {
        if (auto* body = bodies->getBody(i)) {
            botw::abi::call<void>(kSetTransform, body, actor->mMtx,
                                  std::numeric_limits<f32>::epsilon());
        }
    }
}

BOTW_EXPORT(0x020f1fc4, &constructAction<AtOnWait, 0x1001e5a4u>);
BOTW_EXPORT(0x020f2374, &AtOnWait::loadParams_);
BOTW_EXPORT(0x020f24a8, &AtOnWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020f2564, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020f21f4, &AtOnWait::calc_);

} // namespace uking::action
