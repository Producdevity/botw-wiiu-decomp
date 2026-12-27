// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangePostureWithAS.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ChangePostureWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;

    const auto isPosture = [](const sead::SafeString& posture, u32 target_addr) -> bool {
        botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(target_addr));
        return posture.isEqual(*target);
    };
    const auto startAS = [this](u32 as_name_addr) {
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr<const char>(as_name_addr), 0u,
                              0u, 0u, detail::readGlobal<f32>(0x1002a1d4u));
    };

    void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
    const char* cur_name = botw::abi::call<const char*>(0x03712fd0u, as_list, 0x3bu, 1u);
    botw::GuestLocal<sead::SafeString> cur_posture(cur_name);

    if (isPosture(*cur_posture, 0x1002a1e4u)) {
        if (isPosture(mPosture_d, 0x1002a1e8u)) {
            startAS(0x1002a1f0u);
        } else if (isPosture(mPosture_d, 0x1002a210u)) {
            startAS(0x1002a23cu);
        } else if (isPosture(mPosture_d, 0x1002a1d8u)) {
            startAS(0x1002a21cu);
        } else {
            setFailed();
            return;
        }
    } else if (isPosture(*cur_posture, 0x1002a1e8u)) {
        if (isPosture(mPosture_d, 0x1002a1dcu)) {
            startAS(0x1002a200u);
        } else {
            setFailed();
            return;
        }
    } else if (isPosture(*cur_posture, 0x1002a210u)) {
        if (isPosture(mPosture_d, 0x1002a1dcu)) {
            startAS(0x1002a24cu);
        } else {
            setFailed();
            return;
        }
    } else if (isPosture(*cur_posture, 0x1002a1d8u)) {
        if (isPosture(mPosture_d, 0x1002a1dcu)) {
            startAS(0x1002a22cu);
        } else {
            setFailed();
            return;
        }
    } else {
        setFailed();
        return;
    }

    void* actor_as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
    botw::GuestLocal<sead::SafeString> out_posture(
        isPosture(mPosture_d, 0x1002a1dcu) ? sead::SafeString::fromGuestAddr(0x1002a1e4u)
                                           : sead::SafeString(mPosture_d.cstr()));
    botw::abi::call<void>(0x0370ee34u, actor_as_list, 0x3bu, out_posture.ptr(), 1u);
}

void ChangePostureWithAS::loadParams_() { getDynamicParam(&mPosture_d, "Posture"); }

bool ChangePostureWithAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487bb4u, 0x10487bb8u, 0x1002a1c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002a1b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002a1a4u>>(type);
}

BOTW_EXPORT(0x021377b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02137814, &ChangePostureWithAS::enter_);
BOTW_EXPORT(0x021380a4, &ChangePostureWithAS::loadParams_);
BOTW_EXPORT(0x021384b8, &ChangePostureWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
