// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetChallengeIcon.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

bool isEqualSafeString(const sead::SafeString& lhs, const sead::SafeString& rhs, u8 nul) {
    detail::vcallAt<void>(&lhs, 0x04, 0x1c);
    detail::vcallAt<void>(&lhs, 0x04, 0x1c);
    const char* a = lhs.cstr();
    detail::vcallAt<void>(&rhs, 0x04, 0x1c);
    const char* b = rhs.cstr();
    if (a == b)
        return true;
    if (!a || !b)
        return false;

    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

} // namespace

bool SetChallengeIcon::oneShot_() {
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    if (static_cast<u8>(mChallengeName_d.cstr()[0]) == nul) {
        botw::abi::call<void>(0x03077dc4u, 0u);
        return true;
    }

    void* mgr = detail::readGlobalPtr(0x1046ff38u);
    if (!mgr)
        return true;

    u32 count = detail::readField<u32>(mgr, 0x7c);
    if (static_cast<s32>(count) <= 0)
        return true;

    u32 idx = 0;
    u32 remaining = count;
    while (remaining != 0u) {
        void* buf = detail::readPtr(mgr, 0x84);
        void* entry = (idx < count) ? detail::readPtr(buf, static_cast<s32>(idx * 4u))
                                    : detail::readPtr(buf, 0);
        const auto* entry_name = detail::fieldPtr<sead::SafeString>(entry, 0x30);
        if (isEqualSafeString(mChallengeName_d, *entry_name, nul)) {
            void* matched =
                (idx < detail::readField<u32>(mgr, 0x7c))
                    ? detail::readPtr(detail::readPtr(mgr, 0x84), static_cast<s32>(idx * 4u))
                    : nullptr;
            botw::abi::call<void>(0x03077dc4u, matched);
            return true;
        }
        --remaining;
        ++idx;
        count = detail::readField<u32>(mgr, 0x7c);
    }
    return true;
}

void SetChallengeIcon::loadParams_() { getDynamicParam(&mChallengeName_d, "ChallengeName"); }

bool SetChallengeIcon::init_(sead::Heap* heap) { return true; }

bool SetChallengeIcon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a47cu, 0x1048a480u, 0x10099d74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10099d64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10099d54u>>(type);
}

BOTW_EXPORT(0x0239ec7c, &SetChallengeIcon::oneShot_);
BOTW_EXPORT(0x0239edcc, &SetChallengeIcon::loadParams_);

BOTW_EXPORT(0x0239ec28, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239edc4, &SetChallengeIcon::init_);
BOTW_EXPORT(0x0239f3a4, &SetChallengeIcon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
