// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoonNameTag.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct MoonWorldMgrView {
    BOTW_PAD(0x00, 0x45c);
    be<u32> mCount45C{};
    BOTW_PAD(0x460, 0x04);
    gptr<gptr<void>> mList464{};
};
BOTW_CHECK_OFFSET(MoonWorldMgrView, mCount45C, 0x45c);
BOTW_CHECK_OFFSET(MoonWorldMgrView, mList464, 0x464);

u32 queryCurrentMoonType(void* actor) {
    virtualCall<void>(actor, 0xe8u, 106u);
    auto* mgr = rawPtr(botw::global_at<gptr<MoonWorldMgrView>, 0x1047be88u>());
    void* arg = static_cast<u32>(mgr->mCount45C) != 0u ? rawPtr(*mgr->mList464) : nullptr;
    return botw::abi::call<u32>(0x0365e34cu, arg);
}

} // namespace

bool MoonNameTag::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccbcu, 0x1048ccc0u, 0x101290e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101290d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101290c8u>>(type);
}

bool MoonNameTag::init_(sead::Heap* heap) { return true; }

void MoonNameTag::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u32 cur_type = queryCurrentMoonType(rawPtr(mActor));
    const bool match = cur_type == static_cast<u32>(static_cast<s32>(*mMoonNameType_m));
    const char* child = match ? rodataStr<0x101290f8u>("\343\202\252\343\203\263")
                              : rodataStr<0x10129100u>("\343\202\252\343\203\225");
    aiChangeChildRaw(this, child);
}

void MoonNameTag::calc_() {
    const u32 cur_type = queryCurrentMoonType(rawPtr(mActor));
    const char* off_name = rodataStr<0x10129108u>("\343\202\252\343\203\225");
    const char* on_name = rodataStr<0x10129110u>("\343\202\252\343\203\263");
    if (cur_type == static_cast<u32>(static_cast<s32>(*mMoonNameType_m))) {
        if (aiIsCurrentChildRaw(this, off_name)) {
            aiChangeChildRaw(this, on_name);
        }
    } else {
        if (aiIsCurrentChildRaw(this, on_name)) {
            aiChangeChildRaw(this, off_name);
        }
    }
}

void MoonNameTag::leave_() {}

void MoonNameTag::loadParams_() { getMapUnitParam(&mMoonNameType_m, "MoonNameType"); }

BOTW_EXPORT(0x0276a580, &MoonNameTag::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0276a28c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0276a2e0, &MoonNameTag::init_);
BOTW_EXPORT(0x0276a2e8, &MoonNameTag::enter_);
BOTW_EXPORT(0x0276a374, &MoonNameTag::calc_);
BOTW_EXPORT(0x0276a468, &MoonNameTag::leave_);
BOTW_EXPORT(0x0276a46c, &MoonNameTag::loadParams_);

BOTW_EXPORT(0x0276a220, (&constructAiZero<MoonNameTag, kAiCtor, 0x10129130u>));

} // namespace uking::ai
