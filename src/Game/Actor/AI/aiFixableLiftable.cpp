// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFixableLiftable.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool touchesMovableBody(const ksys::phys::ContactPointInfo* info) {
    if (info == nullptr || info->isEmpty())
        return false;
    botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> it;
    botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> end;
    info->getBegin(it.ptr());
    info->getEnd(end.ptr());
    bool result = false;
    for (; it->mPoint != end->mPoint; ++*it) {
        const auto* body = detail::ptrOf((**it).mBody);
        if (body != nullptr && ksys::phys::getMotionType(body) == ksys::phys::MotionType_Dynamic)
            result = true;
    }
    return result;
}

} // namespace

void FixableLiftable::loadParams_() {
    getStaticParam(&mCancelFixedScale_s, "CancelFixedScale");
    getMapUnitParam(&mIsFixedPlace_m, "IsFixedPlace");
}

bool FixableLiftable::init_(sead::Heap* heap) { return true; }

void FixableLiftable::leave_() {}

bool FixableLiftable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf8cu, 0x1048bf90u, 0x100f6ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x100f6fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f6fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f6fc0u>>(type);
}

void FixableLiftable::calc_() {
    constexpr u32 kLiftableCalc = 0x028a4f60u;
    constexpr u32 kIsFixed = 0x02614decu;
    constexpr u32 kIsActorLifted = 0x02c19788u;
    constexpr u32 kSetMotionType = 0x03489294u;
    constexpr s32 kContactPointInfo = 0x64;
    constexpr s32 kActorScale = 0x274;
    botw::abi::call<void>(kLiftableCalc, this);
    auto* actor = uking::actor::actorView(mActor);
    auto* body = detail::ptrOf(actor->mMainBody);
    if (botw::abi::call<u32>(kIsFixed, this) == 0u)
        return;
    const bool is_touched = touchesMovableBody(
        detail::readPtr<const ksys::phys::ContactPointInfo>(body, kContactPointInfo));
    const f32 scale = detail::readField<f32>(actor, kActorScale);
    if (botw::abi::call<u32>(kIsActorLifted, actor) == 0u &&
        mFixedScale - scale < *mCancelFixedScale_s && !is_touched) {
        return;
    }
    botw::abi::call<void>(kSetMotionType, body, ksys::phys::MotionType_Dynamic);
}

BOTW_EXPORT(0x02614fc8, &FixableLiftable::loadParams_);

BOTW_EXPORT(0x02614d6c, &FixableLiftable::init_);
BOTW_EXPORT(0x02614fc4, &FixableLiftable::leave_);
BOTW_EXPORT(0x02615200, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0261524c, &FixableLiftable::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02614e5c, &FixableLiftable::calc_);

} // namespace uking::ai
