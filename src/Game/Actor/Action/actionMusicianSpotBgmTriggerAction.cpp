#include "Game/Actor/Action/actionMusicianSpotBgmTriggerAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct BgmTriggerView {
    BOTW_PAD(0x00, 0x2c0);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(BgmTriggerView, mFlags, 0x2c0);

} // namespace

bool MusicianSpotBgmTriggerAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe1cu, 0x10494060u, 0x102d23e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fe18u, 0x1049405cu, 0x102d23d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d23c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d23b4u>>(type);
}

bool MusicianSpotBgmTriggerAction::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0350e070u, this, heap);
}

void MusicianSpotBgmTriggerAction::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0350e33cu, this, params);
    auto* trigger = reinterpret_cast<BgmTriggerView*>(detail::ptrOf(mBgmTrigger));
    if (trigger != nullptr)
        trigger->mFlags = static_cast<u32>(trigger->mFlags) | 0x400u;
}

void MusicianSpotBgmTriggerAction::calc_() { botw::abi::tail_call<void>(0x0350e384u, this); }
void MusicianSpotBgmTriggerAction::leave_() { botw::abi::tail_call<void>(0x0350e388u, this); }
void MusicianSpotBgmTriggerAction::loadParams_() { botw::abi::tail_call<void>(0x0350e3d0u, this); }

BOTW_EXPORT(0x035048d8, &MusicianSpotBgmTriggerAction::init_);
BOTW_EXPORT(0x035048dc, &MusicianSpotBgmTriggerAction::enter_);
BOTW_EXPORT(0x03504920, &MusicianSpotBgmTriggerAction::calc_);
BOTW_EXPORT(0x03504924, &MusicianSpotBgmTriggerAction::leave_);
BOTW_EXPORT(0x03504928, &MusicianSpotBgmTriggerAction::loadParams_);
BOTW_EXPORT(0x03504884, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0350dfd4u>);
BOTW_EXPORT(0x03504a0c, &MusicianSpotBgmTriggerAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x03504820,
            &constructActionWithPad<MusicianSpotBgmTriggerAction, 0x102d23fcu, 0x0350defcu, 0x18u>);

} // namespace uking::action
