// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDungeonMoveTagCont.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct SafeStringView {
    gptr<const char> cstr{};
    be<u32> vtable{};
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

struct MoveTagActorView {
    BOTW_PAD(0x00, 0x22c);
    u8 mtx22c[0x30]{};
};
BOTW_CHECK_OFFSET(MoveTagActorView, mtx22c, 0x22c);

} // namespace

bool DungeonMoveTagCont::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb40u, 0x1048bb44u, 0x100e5260u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e5250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e5240u>>(type);
}

bool DungeonMoveTagCont::init_(sead::Heap* heap) { return true; }

void DungeonMoveTagCont::calc_() {
    auto* actor = reinterpret_cast<MoveTagActorView*>(rawPtr(mActor));
    void* child = vcallSelf<void*, 0xd4u>(this);

    if (virtualCall<u32>(child, 0x0cu, 4) != 0 || virtualCall<u32>(child, 0x0cu, 3) != 0) {
        botw::GuestLocal<SafeStringView> childName;
        childName->vtable = 0x10263910u;
        childName->cstr = rodataStr<0x100e52b0u>("Wait");
        if (botw::abi::call<u32>(0x037b82e8u, this, childName.ptr()) == 1u)
            return;

        if (mState == 2)
            mState = 1;
        else if (mState == 3)
            mState = 0;
        botw::abi::call<void>(0x02583cecu, this);
        return;
    }

    if (virtualCall<u32>(child, 0x0cu, 5) == 0 || mState == 3)
        return;

    if (botw::abi::call<u32>(0x0339a268u, actor) != 0) {
        mPrevSignal = 0;
        mState = 3;
        botw::abi::call<void>(0x02583d3cu, this,
                              static_cast<f32>(*rawPtr(mReturnDisFromCurrentPos_m)),
                              static_cast<f32>(*rawPtr(mReturnSpeedFromCurrentPos_m)));
        return;
    }

    const u32 sig = botw::abi::call<u32>(0x0339a0d0u, actor);
    if ((static_cast<u32>(mPrevSignal) ^ sig) == 0u)
        return;

    const u32 curSig = botw::abi::call<u32>(0x0339a0d0u, actor);
    const s8 prevState = mState;
    mPrevSignal = static_cast<u8>(curSig);
    if (prevState == 0) {
        botw::GuestLocal<sead::Vector3f> dir;
        mState = 2;
        botw::abi::call<void>(0x03c6fe5cu, actor->mtx22c, dir.ptr());
        botw::abi::call<void>(0x02583e44u, this, static_cast<f32>(*rawPtr(mMoveDis_m)));
    } else if (prevState == 2) {
        mState = 0;
        botw::abi::call<void>(0x02583cecu, this);
    }
}

void DungeonMoveTagCont::leave_() {}

void DungeonMoveTagCont::loadParams_() {
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mReturnDisFromCurrentPos_m, "ReturnDisFromCurrentPos");
    getMapUnitParam(&mReturnSpeedFromCurrentPos_m, "ReturnSpeedFromCurrentPos");
}

BOTW_EXPORT(0x025843e0, &DungeonMoveTagCont::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02583c90, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02583ce4, &DungeonMoveTagCont::init_);
BOTW_EXPORT(0x02583f08, &DungeonMoveTagCont::calc_);
BOTW_EXPORT(0x02584168, &DungeonMoveTagCont::leave_);
BOTW_EXPORT(0x0258416c, &DungeonMoveTagCont::loadParams_);

} // namespace uking::ai
