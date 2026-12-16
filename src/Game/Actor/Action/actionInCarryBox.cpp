// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionInCarryBox.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SafeStringRaw {
    gptr<const u8> mTop{};
    gptr<void> mVtable{};
};
BOTW_CHECK_OFFSET(SafeStringRaw, mTop, 0x00);
BOTW_CHECK_OFFSET(SafeStringRaw, mVtable, 0x04);
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);

struct InCarryBoxSubView {
    BOTW_PAD(0x00, 0x10);
    be<u32> mFlags10;
};
BOTW_CHECK_OFFSET(InCarryBoxSubView, mFlags10, 0x10);

struct InCarryBoxActorView {
    BOTW_PAD(0x00, 0x04);
    SafeStringRaw mName;
    BOTW_PAD(0x0c, 0x3a4);
    gptr<InCarryBoxSubView> mSub3b0;
};
BOTW_CHECK_OFFSET(InCarryBoxActorView, mName, 0x04);
BOTW_CHECK_OFFSET(InCarryBoxActorView, mSub3b0, 0x3b0);

struct CarryEntryView {
    BOTW_PAD(0x00, 0x5ac);
    be<u32> mField5ac;
};
BOTW_CHECK_OFFSET(CarryEntryView, mField5ac, 0x5ac);

struct CarryMgrView {
    BOTW_PAD(0x00, 0x45c);
    be<u32> mCount45c;
    BOTW_PAD(0x460, 0x04);
    gptr<gptr<CarryEntryView>> mEntries464;
};
BOTW_CHECK_OFFSET(CarryMgrView, mCount45c, 0x45c);
BOTW_CHECK_OFFSET(CarryMgrView, mEntries464, 0x464);

} // namespace

void InCarryBox::loadParams_() { getAITreeVariable(&mIsInitFromCarryBox_a, "IsInitFromCarryBox"); }

bool InCarryBox::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487facu, 0x10487fb0u, 0x10071bccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10071bbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10071bacu>>(type);
}

void InCarryBox::calc_() {
    u32 val_1 = detail::readField<u32>(this, 0x14);
    if (val_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x18);
    if ((((val_2 & 1u) ^ 1u) & 0xffu) == 0u) {
        botw::abi::call<void>(0x02a0cc4cu, val_1, detail::ptrOf(mActor));
        detail::setFinished(this);
        return;
    }
    botw::abi::call<void>(0x02a0ddf0u, val_1, detail::ptrOf(mActor));
    u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c);
    if (res_3 == 0) {
        return;
    }
    botw::abi::call<void>(0x03196510u, res_3);
}

void InCarryBox::leave_() {
    auto* actor = reinterpret_cast<InCarryBoxActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x0379c1b4u, actor, 37u, 0u);
    if (auto* sub = detail::ptrOf(actor->mSub3b0)) {
        sub->mFlags10 = static_cast<u32>(sub->mFlags10) & ~0x40u;
    }

    botw::GuestLocal<SafeStringRaw> targetName;
    targetName->mTop = detail::globalPtr<const u8>(0x10071becu);
    targetName->mVtable = detail::globalPtr(0x10263910u);

    detail::vcallAt<void>(&actor->mName, 0x04, 0x1c);
    detail::vcallAt<void>(&actor->mName, 0x04, 0x1c);
    const u8* actorStr = detail::ptrOf(actor->mName.mTop);
    detail::vcallAt<void>(targetName.ptr(), 0x04, 0x1c);
    const u8* targetStr = detail::ptrOf(targetName->mTop);

    bool matched = (actorStr == targetStr);
    if (!matched) {
        const u8* lhs = detail::ptrOf(actor->mName.mTop);
        const u8* rhs = detail::ptrOf(targetName->mTop);
        const u8 nullChar = detail::readGlobal<u8>(0x10263a00u);
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 a = lhs[i];
            const u8 b = rhs[i];
            if (a != b) {
                break;
            }
            if (a == nullChar) {
                matched = true;
                break;
            }
        }
    }

    if (matched) {
        auto* defaultName = botw::abi::call<SafeStringRaw*>(0x033a4330u);
        detail::vcallAt<void>(defaultName, 0x04, 0x1c);
        if (auto* subObj =
                botw::abi::call<void*>(0x037a7f44u, actor, detail::ptrOf(defaultName->mTop),
                                       detail::globalPtr(0x10071bfcu))) {
            botw::abi::call<void>(0x03485f68u, subObj);
        }
    }

    if (auto* res = detail::vcallAt<void*>(actor, 0xe8, 0x30c)) {
        auto* mgr = detail::readGlobalPtr<CarryMgrView>(0x1047be88u);
        CarryEntryView* entry = nullptr;
        if (static_cast<u32>(mgr->mCount45c) > 8u) {
            entry = detail::ptrOf(detail::ptrOf(mgr->mEntries464)[8]);
        }
        botw::abi::call<void>(0x03196444u, res, static_cast<u32>(entry->mField5ac));
    }
}

BOTW_EXPORT(0x022a80b8, &InCarryBox::calc_);
BOTW_EXPORT(0x022a8148, &InCarryBox::leave_);
BOTW_EXPORT(0x022a7f10, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a82e0, &InCarryBox::loadParams_);
BOTW_EXPORT(0x022a8614, &InCarryBox::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
