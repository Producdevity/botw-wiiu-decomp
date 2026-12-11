// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFldObjDlcHeroMapRelief.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ReliefGameDataMgrView {
    BOTW_PAD(0x00, 0x710);
    gptr<gptr<void>> mFlagBuffer{};
    be<u8> mFlagMode{};
};
BOTW_CHECK_OFFSET(ReliefGameDataMgrView, mFlagBuffer, 0x710);
BOTW_CHECK_OFFSET(ReliefGameDataMgrView, mFlagMode, 0x714);

} // namespace

bool FldObjDlcHeroMapRelief::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf94u, 0x1048bf98u, 0x100f7188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f7178u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f7168u>>(type);
}

bool FldObjDlcHeroMapRelief::init_(sead::Heap* heap) { return true; }

void FldObjDlcHeroMapRelief::enter_(ksys::act::ai::InlineParamPack* params) {}

void FldObjDlcHeroMapRelief::calc_() {
    auto* gdm = rawPtr(botw::global_at<gptr<ReliefGameDataMgrView>, 0x1046d5b0u>());
    if (!gdm)
        return;

    botw::GuestLocal<be<u8>> is_open(0u);
    botw::GuestLocal<be<u8>> is_clear(0u);
    if (mOpenFlag_m.cstr()[0] != '\0') {
        botw::abi::call<void>(0x0320fa14u, rawPtr(*gdm->mFlagBuffer), is_open.ptr(), &mOpenFlag_m,
                              static_cast<u32>(gdm->mFlagMode), 1u);
    }
    if (mClearFlag_m.cstr()[0] != '\0') {
        botw::abi::call<void>(0x0320fa14u, rawPtr(*gdm->mFlagBuffer), is_clear.ptr(), &mClearFlag_m,
                              static_cast<u32>(gdm->mFlagMode), 1u);
    }
    if (*is_clear != 0u) {
        aiChangeChildRaw(this, rodataStr<0x100f7198u>("\343\202\257\343\203\252\343\202\242"));
    } else if (*is_open != 0u) {
        aiChangeChildRaw(
            this, rodataStr<0x100f71b4u>("\343\202\252\343\203\274\343\203\227\343\203\263"));
    } else {
        aiChangeChildRaw(
            this, rodataStr<0x100f71a4u>("\343\202\257\343\203\255\343\203\274\343\202\272"));
    }
}

void FldObjDlcHeroMapRelief::leave_() {}

void FldObjDlcHeroMapRelief::loadParams_() {
    getMapUnitParam(&mOpenFlag_m, "OpenFlag");
    getMapUnitParam(&mClearFlag_m, "ClearFlag");
}

BOTW_EXPORT(0x026156b8, &FldObjDlcHeroMapRelief::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0261540c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02615460, &FldObjDlcHeroMapRelief::init_);
BOTW_EXPORT(0x02615468, &FldObjDlcHeroMapRelief::enter_);
BOTW_EXPORT(0x0261546c, &FldObjDlcHeroMapRelief::calc_);
BOTW_EXPORT(0x0261556c, &FldObjDlcHeroMapRelief::leave_);
BOTW_EXPORT(0x02615570, &FldObjDlcHeroMapRelief::loadParams_);

} // namespace uking::ai
