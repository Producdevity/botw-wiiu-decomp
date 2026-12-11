#include "Game/Actor/AI/aiCarryBox.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"

namespace uking::ai {

namespace {

struct CarryEntryView {
    BOTW_PAD(0x0, 0x8);
    be<u32> mField8;
    BOTW_PAD(0xc, 0x28);
    u8 mSub34[0x4];
};
BOTW_CHECK_OFFSET(CarryEntryView, mField8, 0x8);
BOTW_CHECK_OFFSET(CarryEntryView, mSub34, 0x34);

struct CarrySub3A0View {
    BOTW_PAD(0x0, 0x3c);
    be<u32> mCount;
    BOTW_PAD(0x40, 0x4);
    gptr<gptr<CarryEntryView>> mEntries;
};
BOTW_CHECK_OFFSET(CarrySub3A0View, mCount, 0x3c);
BOTW_CHECK_OFFSET(CarrySub3A0View, mEntries, 0x44);

struct CarryActorView {
    BOTW_PAD(0x0, 0xf4);
    gptr<void> mFieldF4;
    BOTW_PAD(0xf8, 0x2a8);
    gptr<CarrySub3A0View> mSub3A0;
};
BOTW_CHECK_OFFSET(CarryActorView, mFieldF4, 0xf4);
BOTW_CHECK_OFFSET(CarryActorView, mSub3A0, 0x3a0);

struct CarryQueryOut {
    be<u32> mA;
    be<u32> mPad;
    be<u32> mB;
};
BOTW_CHECK_OFFSET(CarryQueryOut, mA, 0x0);
BOTW_CHECK_OFFSET(CarryQueryOut, mB, 0x8);

} // namespace

void CarryBox::calc_() {
    auto* actor = reinterpret_cast<CarryActorView*>(rawPtr(mActor));
    if (rawPtr(botw::global_at<gptr<void>, 0x104636b0u>()) == nullptr) {
        botw::abi::call<void>(0x0294ba9cu, actor, 0);
        return;
    }

    CarryEntryView* entry = nullptr;
    u32 flag = 0u;
    if (CarrySub3A0View* sub = actor->mSub3A0; sub != nullptr) {
        if (static_cast<u32>(sub->mCount) != 0u)
            entry = *sub->mEntries;
        if (entry != nullptr && static_cast<u32>(entry->mField8) != 0u) {
            botw::GuestLocal<CarryQueryOut> out;
            botw::abi::call<void>(0x034cefacu, out.ptr(), entry->mSub34,
                                  static_cast<u32>(entry->mField8));
            if (static_cast<u32>(out->mA) != static_cast<u32>(out->mB))
                flag = 1u;
        }
    }

    void* fieldF4 = actor->mFieldF4;
    if (fieldF4 == nullptr || entry == nullptr) {
        botw::abi::call<void>(0x0294ba9cu, actor, 0);
        return;
    }

    if (botw::abi::call<s32>(0x02a08768u, mSubObj54) != 0 ||
        botw::abi::call<s32>(0x02a086c8u, mSubObj54) != 0) {
        if (botw::abi::call<s32>(0x0378af6cu, actor) != 0)
            botw::abi::call<void>(0x0378b1f0u, actor, 0);
        return;
    }

    if (mModeFlag != 0u)
        botw::abi::call<void>(0x025368b8u, this, fieldF4, entry, flag);
    else
        botw::abi::call<void>(0x02536d58u, this, fieldF4, entry, flag);
}

void CarryBox::leave_() {
    if (auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x104636b0u>()))
        botw::abi::call<void>(0x02a0f7d0u, mgr, 5u, mSubObj54);
}

bool CarryBox::updateForPreDelete() { return callSubobject<0x54u, 0x02a0989cu, bool>(this); }

bool CarryBox::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b734u, 0x1048b738u, 0x100d8510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d8500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d84f0u>>(type);
}

BOTW_EXPORT(0x025379bc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025379f8, &aiPostLeave);
BOTW_EXPORT(0x02537a08, &CarryBox::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02537438, &CarryBox::calc_);
BOTW_EXPORT(0x025375a4, &CarryBox::leave_);
BOTW_EXPORT(0x025375c8, &CarryBox::updateForPreDelete);

} // namespace uking::ai
