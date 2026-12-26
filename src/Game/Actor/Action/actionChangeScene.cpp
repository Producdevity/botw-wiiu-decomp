// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeScene.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ChangeScene::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487bc4u, 0x10487bc8u, 0x1002a3a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487bbcu, 0x10487bc0u, 0x1002a390u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002a380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002a370u>>(type);
}

bool ChangeScene::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021399c4u, this, heap);
}
void ChangeScene::leave_() { botw::abi::tail_call<void>(0x021399f0u, this); }

void ChangeScene::loadParams_() {
    botw::abi::call<void>(0x021399f4u, this);
    getDynamicParam(&mFadeType_d, "FadeType");
    getDynamicParam(&mWarpDestMapName_d, "WarpDestMapName");
    getDynamicParam(&mWarpDestPosName_d, "WarpDestPosName");
}

void ChangeScene::calc_() {
    botw::abi::call<void>(0x021399ecu, this);
    u8 val_1 = detail::readField<u8>(this, 0x3c);
    if (val_1 != 0) {
        return;
    }
    auto* gval_2 = detail::readGlobalPtr(0x1046ff74u);
    u32 res_3 = botw::abi::call<u32>(0x034edfa8u, gval_2);
    if (res_3 == 0) {
        return;
    }
    botw::abi::call<void>(0x02139db8u, this, detail::fieldPtr(this, 0x2c),
                          detail::fieldPtr(this, 0x34));
    u32 val_4 = detail::readField<u32>(this, 0x24);
    botw::abi::call<void>(0x0338c5fcu, detail::fieldPtr(this, 0x2c), detail::fieldPtr(this, 0x34),
                          val_4, 0u);
    detail::writeField<u8>(this, 0x3c, static_cast<u8>(1u));
}

void ChangeScene::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kEventMgr = 0x1046d3acu;
    constexpr u32 kSkipFade = 0x20u;
    constexpr u32 kIsFadedOut = 0x40u;
    constexpr u32 kLastFadeType = 2;
    botw::abi::call<void>(0x021399ccu, this, params);
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u)
        return;
    const auto* event_mgr = detail::readGlobalPtr(kEventMgr);
    if ((detail::readField<u32>(event_mgr, 0x175d0) & kSkipFade) != 0u) {
        detail::setFinished(this);
        return;
    }
    if ((detail::readField<u32>(event_mgr, 0x174fc) & kIsFadedOut) != 0u) {
        botw::abi::call<void>(0x02c34544u);
        return;
    }
    const auto fade_type = static_cast<u32>(static_cast<s32>(*mFadeType_d));
    if (fade_type <= kLastFadeType) {
        botw::GuestLocal<be<u32>> type(fade_type);
        botw::abi::call<void>(0x02c345acu, type.ptr());
    }
    mIsWarpRequested = 0;
}

BOTW_EXPORT(0x021387cc, &ChangeScene::calc_);
BOTW_EXPORT(0x02138698, &ChangeScene::init_);
BOTW_EXPORT(0x02138844, &ChangeScene::leave_);
BOTW_EXPORT(0x02138848, &ChangeScene::loadParams_);
BOTW_EXPORT(0x02138644, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02139970u>);
BOTW_EXPORT(0x02139788, &ChangeScene::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0213869c, &ChangeScene::enter_);

} // namespace uking::action
