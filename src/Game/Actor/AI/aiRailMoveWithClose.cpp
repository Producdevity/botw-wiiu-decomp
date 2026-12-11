#include "Game/Actor/AI/aiRailMoveWithClose.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct SafeStringView {
    gptr<const char> cstr{};
    be<u32> vtable{};
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

struct RailActorPosView {
    BOTW_PAD(0x00, 0x204);
    be<f32> posX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> posY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> posZ{};
};
BOTW_CHECK_OFFSET(RailActorPosView, posX, 0x204);
BOTW_CHECK_OFFSET(RailActorPosView, posY, 0x214);
BOTW_CHECK_OFFSET(RailActorPosView, posZ, 0x224);

struct NavMgrView {
    BOTW_PAD(0x00, 0x24);
    gptr<void> queryObj{};
};
BOTW_CHECK_OFFSET(NavMgrView, queryObj, 0x24);

} // namespace

bool RailMoveWithClose::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02510960u, this, heap);
}

void RailMoveWithClose::calc_() {
    botw::abi::call<void>(0x02511378u, this);

    void* child = vcallSelf<void*, 0xd4u>(this);
    bool isCloseFinished = false;
    if (virtualCall<u32>(child, 0x0cu, 4) != 0 || virtualCall<u32>(child, 0x0cu, 3) != 0) {
        botw::GuestLocal<SafeStringView> childName;
        childName->vtable = 0x10263910u;
        childName->cstr = rodataStr<0x10145048u>("Close");
        if (botw::abi::call<u32>(0x037b82e8u, this, childName.ptr()) != 0)
            isCloseFinished = true;
    }

    if (!isCloseFinished)
        return;

    void* curChild = vcallSelf<void*, 0xd4u>(this);
    if (virtualCall<u32>(curChild, 0x0cu, 4) != 0) {
        botw::abi::call<void>(0x02511338u, this);
        return;
    }

    auto* actor = reinterpret_cast<RailActorPosView*>(rawPtr(mActor));
    botw::GuestLocal<sead::Vector3f> actorPos;
    actorPos->x = actor->posX;
    actorPos->y = actor->posY;
    actorPos->z = actor->posZ;

    auto* navMgr =
        reinterpret_cast<NavMgrView*>(rawPtr(botw::global_at<gptr<void>, 0x1046fe50u>()));
    void* queryObj = rawPtr(navMgr->queryObj);
    if (queryObj == nullptr || botw::abi::call<u32>(0x03483b50u, queryObj, actorPos.ptr()) != 0) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    botw::GuestLocal<sead::Vector3f> posCopy;
    posCopy->x = actorPos->x;
    posCopy->y = actorPos->y;
    posCopy->z = actorPos->z;

    botw::GuestLocal<be<f32>> outParam;
    *outParam = 0.0f;

    if (botw::abi::call<u32>(0x02511adcu, this, outParam.ptr(), posCopy.ptr(), actorPos.ptr()) != 0)
        botw::abi::call<void>(0x02510968u, this, static_cast<f32>(*outParam));

    botw::abi::call<void>(0x0284bc78u, this, posCopy.ptr(), actorPos.ptr());
}

void RailMoveWithClose::leave_() { botw::abi::call<void>(0x025117b8u, this); }

bool RailMoveWithClose::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c368u, 0x1048c36cu, 0x10144ff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486e8cu, 0x10486e90u, 0x10144fe4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10144fd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10144fc4u>>(type);
}

BOTW_EXPORT(0x0284bc1c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0251090cu>);
BOTW_EXPORT(0x0284bc70, &RailMoveWithClose::init_);
BOTW_EXPORT(0x0284bd88, &RailMoveWithClose::calc_);
BOTW_EXPORT(0x0284bf64, &RailMoveWithClose::leave_);
BOTW_EXPORT(0x0284c384, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0284c3c0, &aiPostLeave);
BOTW_EXPORT(0x0284c3d4, &RailMoveWithClose::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
