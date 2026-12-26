// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCapturedActElectricParalyisis.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ASListView {
    struct Entry {
        BOTW_PAD(0x00, 0x18);
        be<s32> mBankNum;
    };
    BOTW_CHECK_OFFSET(Entry, mBankNum, 0x18);

    BOTW_PAD(0x00, 0x94);
    be<s32> mEntryNum;
    gptr<Entry> mEntries;

    s32 getBankNum() const { return mEntryNum > 0 ? static_cast<s32>(mEntries->mBankNum) : 0; }
};
BOTW_CHECK_OFFSET(ASListView, mEntryNum, 0x94);
BOTW_CHECK_OFFSET(ASListView, mEntries, 0x98);

void setAnimationRate(const gptr<ksys::act::Actor>& actor, f32 rate) {
    constexpr u32 kSetRate = 0x0370e720u;
    constexpr u32 kAnyFrame = 0x10028ee4u;
    const auto as_list = [&actor] {
        return static_cast<ASListView*>(detail::ptrOf(actor::actorView(actor)->mASList));
    };
    for (s32 bank = 0; bank < as_list()->getBankNum(); ++bank) {
        botw::GuestLocal<actor::MemberFunction> any_frame(
            *detail::globalPtr<const actor::MemberFunction>(kAnyFrame));
        botw::abi::call<void>(kSetRate, as_list(), 0, bank, any_frame.ptr(), rate);
    }
}

} // namespace

bool CapturedActElectricParalyisis::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b38u, 0x10487b3cu, 0x10028f3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b30u, 0x10487b34u, 0x10028f2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10028f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10028f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10028efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10028eecu>>(type);
}

bool CapturedActElectricParalyisis::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02181400u, this, heap);
}

void CapturedActElectricParalyisis::loadParams_() {
    botw::abi::call<void>(0x02181538u, this);
    getStaticParam(&mPauseDelayFrames_s, "PauseDelayFrames");
}

void CapturedActElectricParalyisis::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02181408u, this);
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mPauseDelayFrames_s), 0x0);
    if (!(fval_1 < 0.0f)) {
        detail::writeField<f32>(this, 0x24, fval_1);
        detail::writeField<f32>(this, 0x28, fval_1);
        detail::writeField<f32>(this, 0x2c, -1.0f);
        return;
    } else {
        detail::writeField<f32>(this, 0x2c, 0.0f);
        detail::writeField<f32>(this, 0x28, 1.0f);
        detail::writeField<f32>(this, 0x24, 1.0f);
        return;
    }
}

void CapturedActElectricParalyisis::calc_() {
    constexpr u32 kUpdateTimer = 0x037924b4u;
    constexpr u32 kElectricParalysisCalc = 0x02181480u;
    botw::abi::call<void>(kUpdateTimer, &mPauseTime);
    if (!(mPauseTime > std::numeric_limits<f32>::epsilon())) {
        setAnimationRate(mActor, 0.0f);
        mPauseTimeEnd = 0.0f;
        mPauseTimeStep = 1.0f;
        mPauseTime = 1.0f;
    }
    botw::abi::call<void>(kElectricParalysisCalc, this);
}

void CapturedActElectricParalyisis::leave_() {
    constexpr u32 kElectricParalysisLeave = 0x02181534u;
    setAnimationRate(mActor, 1.0f);
    botw::abi::call<void>(kElectricParalysisLeave, this);
}

BOTW_EXPORT(0x02131948, &CapturedActElectricParalyisis::enter_);
BOTW_EXPORT(0x02131b78, &CapturedActElectricParalyisis::loadParams_);
BOTW_EXPORT(0x02131944, &CapturedActElectricParalyisis::init_);
BOTW_EXPORT(0x02131cac, &CapturedActElectricParalyisis::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021319b8, &CapturedActElectricParalyisis::calc_);
BOTW_EXPORT(0x02131abc, &CapturedActElectricParalyisis::leave_);

} // namespace uking::action
