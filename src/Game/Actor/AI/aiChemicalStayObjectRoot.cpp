// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChemicalStayObjectRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

#include <cstring>

namespace uking::ai {

namespace {

struct ChemActorVtableView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
};
BOTW_CHECK_OFFSET(ChemActorVtableView, mVtable, 0xe8);

struct ChemBodySubView {
    BOTW_PAD(0x0, 0x19c);
    be<u32> mFlags19C;
};
BOTW_CHECK_OFFSET(ChemBodySubView, mFlags19C, 0x19c);

struct ChemBodyView {
    BOTW_PAD(0x0, 0x14);
    gptr<ChemBodySubView> mSub14;
    BOTW_PAD(0x18, 0x70);
    u8 mState88;
};
BOTW_CHECK_OFFSET(ChemBodyView, mSub14, 0x14);
BOTW_CHECK_OFFSET(ChemBodyView, mState88, 0x88);

u8 readRawBool(const be<bool>* ptr) {
    u8 v = 0u;
    std::memcpy(&v, ptr, sizeof(v));
    return v;
}

const char* guestCString(u32 addr, const char* fallback) {
#if BOTW_GUEST_LAYOUT
    (void)fallback;
    return botw::guest_to_host<const char>(addr);
#else
    (void)addr;
    return fallback;
#endif
}

} // namespace

void ChemicalStayObjectRoot::calc_() {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100d9ab0u));
    if (botw::abi::call<s32>(0x037b82e8u, this, key.ptr()) == 0)
        return;

    auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (vcallSelf<s32, 0x2cu>(child) != 0) {
        botw::abi::call<void>(0x037b8284u, this, guestCString(0x100d9ab8u, "End"),
                              static_cast<ksys::act::ai::InlineParamPack*>(nullptr));
    }

    if (readRawBool(mIsCheckDelete_s) != 0u && vcallSelf<s32, 0x114u>(this) != 0) {
        botw::abi::call<void>(0x037b8284u, this, guestCString(0x100d9ac8u, "Delete"),
                              static_cast<ksys::act::ai::InlineParamPack*>(nullptr));
    }

#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ChemActorVtableView*>(static_cast<ksys::act::Actor*>(mActor));
    const u32 fn = *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0x30cu);
    if (auto* body = botw::abi::call<ChemBodyView*>(fn, actor); body != nullptr) {
        if (body->mState88 == 2u)
            mChemFlags = static_cast<u8>(mChemFlags | 0x1u);
        else
            mChemFlags = static_cast<u8>(mChemFlags & ~0x1u);

        if ((static_cast<u32>(body->mSub14->mFlags19C) & 0x8000u) != 0u)
            mChemFlags = static_cast<u8>(mChemFlags | 0x2u);
        else
            mChemFlags = static_cast<u8>(mChemFlags & ~0x2u);
    }
#endif
}

void ChemicalStayObjectRoot::loadParams_() { getStaticParam(&mIsCheckDelete_s, "IsCheckDelete"); }

bool ChemicalStayObjectRoot::init_(sead::Heap* heap) { return true; }

void ChemicalStayObjectRoot::leave_() {}

bool ChemicalStayObjectRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7b8u, 0x1048b7bcu, 0x100d9a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d9a88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d9a78u>>(type);
}

BOTW_EXPORT(0x0253dafc, &ChemicalStayObjectRoot::loadParams_);

BOTW_EXPORT(0x0253d930, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0253d984, &ChemicalStayObjectRoot::init_);
BOTW_EXPORT(0x0253d99c, &ChemicalStayObjectRoot::calc_);
BOTW_EXPORT(0x0253daf8, &ChemicalStayObjectRoot::leave_);
BOTW_EXPORT(0x0253dc5c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0253dca4, &ChemicalStayObjectRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
