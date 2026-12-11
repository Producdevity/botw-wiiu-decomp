// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwitchElectricOff.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct ElecSubView {
    BOTW_PAD(0x00, 0x44);
    be<f32> mCap44{};
    BOTW_PAD(0x48, 0x134);
    be<f32> mVol17c{};
};
BOTW_CHECK_OFFSET(ElecSubView, mCap44, 0x44);
BOTW_CHECK_OFFSET(ElecSubView, mVol17c, 0x17c);

struct SwitchElectricActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mCtrl394{};
};
BOTW_CHECK_OFFSET(SwitchElectricActorView, mCtrl394, 0x394);

struct SklAnmSlot {
    be<u32> m0{};
    be<u32> m4{};
};

} // namespace

void SwitchElectricOff::calc_() {
    auto* actor = reinterpret_cast<SwitchElectricActorView*>(detail::ptrOf(mActor));
    f32 ratio = 0.0f;
    if (auto* elec = detail::vcallAt<ElecSubView*>(actor, 0xe8, 0x30c)) {
        ratio = static_cast<f32>(elec->mVol17c) /
                (static_cast<f32>(*detail::ptrOf(mTargetVol_s)) / static_cast<f32>(elec->mCap44));
    }
    if (*reinterpret_cast<const u8*>(detail::ptrOf(mUseSklAnm_s)) != 0) {
        botw::GuestLocal<SklAnmSlot> getSlot;
        getSlot->m0 = 0x0000ffffu;
        getSlot->m4 = 0x03715f50u;
        const f32 cur = botw::abi::call<f32>(0x03712cfcu, detail::ptrOf(actor->mCtrl394), 1u, 0u,
                                             getSlot.ptr());
        f32 next = cur * ratio;
        if (next < 0.0f) {
            next = 0.0f;
        } else if (next > cur) {
            next = cur;
        }
        botw::GuestLocal<SklAnmSlot> setSlot;
        setSlot->m0 = 0x0000ffffu;
        setSlot->m4 = 0x03716258u;
        botw::abi::call<void>(0x0370e720u, detail::ptrOf(actor->mCtrl394), 1u, 0u, setSlot.ptr(),
                              next);
    }
}

void SwitchElectricOff::loadParams_() {
    getStaticParam(&mVolReq_s, "VolReq");
    getStaticParam(&mTargetVol_s, "TargetVol");
    getStaticParam(&mUseSklAnm_s, "UseSklAnm");
}

bool SwitchElectricOff::init_(sead::Heap* heap) { return true; }

void SwitchElectricOff::leave_() {}

bool SwitchElectricOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab04u, 0x1048ab08u, 0x100ae0e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ae0d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ae0c8u>>(type);
}

BOTW_EXPORT(0x02414bb0, &SwitchElectricOff::loadParams_);

BOTW_EXPORT(0x02414920, &constructAction<SwitchElectricOff, 0x100ae134u>);
BOTW_EXPORT(0x024149ac, &SwitchElectricOff::init_);
BOTW_EXPORT(0x02414a60, &SwitchElectricOff::calc_);
BOTW_EXPORT(0x02414bac, &SwitchElectricOff::leave_);
BOTW_EXPORT(0x02414d24, &SwitchElectricOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02414de0, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
