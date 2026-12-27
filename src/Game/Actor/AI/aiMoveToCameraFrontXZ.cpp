// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoveToCameraFrontXZ.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool MoveToCameraFrontXZ::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cd04u, 0x1048cd00u, 0x1012ac90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012ac80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012ac70u>>(type);
}

bool MoveToCameraFrontXZ::init_(sead::Heap* heap) { return true; }

void MoveToCameraFrontXZ::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    detail::writeField<u32>(this, 0x48, 0u);
    detail::writeField<u32>(this, 0x44, detail::readGlobal<u32>(0x1012aca0u));

    void* actor = detail::ptrOf(mActor);
    const u32 pos_x = detail::readField<u32>(actor, 0x204);
    const u32 pos_y = detail::readField<u32>(actor, 0x214);
    const u32 pos_z = detail::readField<u32>(actor, 0x224);

    botw::GuestLocal<sead::Vector3f> pos;
    detail::writeField<u32>(pos.ptr(), 0x00, pos_x);
    detail::writeField<u32>(pos.ptr(), 0x04, pos_y);
    detail::writeField<u32>(pos.ptr(), 0x08, pos_z);
    detail::writeField<u32>(this, 0x4c, pos_x);
    detail::writeField<u32>(this, 0x50, pos_y);
    detail::writeField<u32>(this, 0x54, pos_z);

    botw::abi::call<void>(0x0277a210u, this, detail::addOffset(this, 0x4c), pos.ptr());
    const f32 dist =
        botw::abi::call<f32>(0x0277a888u, this, pos.ptr(), detail::addOffset(this, 0x4c));
    const f32 avoid_dist = static_cast<f32>(*detail::ptrOf(mAvoidPlayerDist_s));
    const f32 margin = detail::readGlobal<f32>(0x1012acf4u);
    const f32 threshold = avoid_dist + margin;

    if (!(dist > threshold) &&
        botw::abi::call<u32>(0x0277a9a8u, this, pos.ptr(), detail::addOffset(this, 0x4c)) == 0u) {
        botw::abi::call<void>(0x0277ad18u, this, pos.ptr(), detail::addOffset(this, 0x4c));
        return;
    }
    botw::abi::call<void>(0x0277aa64u, this);
}

void MoveToCameraFrontXZ::leave_() {}

void MoveToCameraFrontXZ::loadParams_() {
    getStaticParam(&mReverseTimer_s, "ReverseTimer");
    getStaticParam(&mReverseCount_s, "ReverseCount");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mDistFromPlayer_s, "DistFromPlayer");
    getStaticParam(&mMinDistFromPlayer_s, "MinDistFromPlayer");
    getStaticParam(&mAvoidPlayerDist_s, "AvoidPlayerDist");
    getStaticParam(&mAddLineCheckNavRadius_s, "AddLineCheckNavRadius");
    getStaticParam(&mReachableRadius_s, "ReachableRadius");
    getStaticParam(&mIsSuccessByLineReachable_s, "IsSuccessByLineReachable");
}

BOTW_EXPORT(0x0277bfb4, &MoveToCameraFrontXZ::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0277a1b4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0277a208, &MoveToCameraFrontXZ::init_);
BOTW_EXPORT(0x0277add0, &MoveToCameraFrontXZ::enter_);
BOTW_EXPORT(0x0277bab4, &MoveToCameraFrontXZ::leave_);
BOTW_EXPORT(0x0277bab8, &MoveToCameraFrontXZ::loadParams_);

} // namespace uking::ai
