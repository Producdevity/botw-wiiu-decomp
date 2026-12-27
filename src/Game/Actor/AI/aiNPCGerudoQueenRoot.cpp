// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCGerudoQueenRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void NPCGerudoQueenRoot::calc_() {
    botw::abi::call<void>(0x027ba8d0u, this);
    u8* actor = reinterpret_cast<u8*>(rawPtr(mActor));
    u8* sub404 = rawPtr(fieldAt<gptr<u8>>(actor, 0x404u));
    if (sub404 == nullptr) {
        return;
    }

    const u8 nul = static_cast<u8>(botw::global_at<be<u8>, 0x10263a00u>());
    if (botw::abi::call<u32>(0x02e1cc84u, botw::global_ptr_at<u8, 0x104e4d40u>(), 0u) != 0u) {
        const auto* str50 = reinterpret_cast<const sead::SafeString*>(sub404 + 0x50u);

        botw::GuestLocal<sead::SafeString> str_a(sead::SafeString::fromGuestAddr(0x1012ebe0u));
        if (str50->isEqual(*str_a) && *rawPtr(fieldAt<gptr<u8>>(sub404, 0x60u)) == nul) {
            botw::abi::call<void>(0x02e1cb18u, 1u, botw::global_ptr_at<u8, 0x104e4d50u>(), 0u);
        }

        botw::GuestLocal<sead::SafeString> str_b(sead::SafeString::fromGuestAddr(0x1012ebe8u));
        if (str50->isEqual(*str_b) && *rawPtr(fieldAt<gptr<u8>>(sub404, 0x60u)) != nul) {
            botw::abi::call<void>(0x02e1cb18u, 0u, botw::global_ptr_at<u8, 0x104e4d50u>(), 0u);
            botw::abi::call<void>(0x02e1cb18u, 1u, botw::global_ptr_at<u8, 0x104e4d58u>(), 0u);
        }

        bool not_any = false;
        if (!str50->isEqual(*str_a) && !str50->isEqual(*str_b)) {
            botw::GuestLocal<sead::SafeString> str_c(sead::SafeString::fromGuestAddr(0x1012ebf0u));
            if (!str50->isEqual(*str_c)) {
                not_any = true;
            }
        }
        if (not_any) {
            if (botw::abi::call<u32>(0x02e1cc84u, botw::global_ptr_at<u8, 0x104e4d50u>(), 0u) !=
                0u) {
                botw::abi::call<void>(0x02e1cb18u, 0u, botw::global_ptr_at<u8, 0x104e4d50u>(), 0u);
            }
            if (botw::abi::call<u32>(0x02e1cc84u, botw::global_ptr_at<u8, 0x104e4d58u>(), 0u) !=
                0u) {
                botw::abi::call<void>(0x02e1cb18u, 0u, botw::global_ptr_at<u8, 0x104e4d58u>(), 0u);
            }
        }
    }

    botw::GuestLocal<sead::SafeString> tag(botw::global_at<sead::SafeString, 0x1012eb98u>());
    if (botw::abi::call<u32>(0x0370f324u, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)), 1u, 0u,
                             0u, 0u, tag.ptr(), 1u) != 0u) {
        botw::abi::call<void>(0x0339c020u, rawPtr(mActor), 0u);
        mIsSoundSet = 1u;
    } else if (static_cast<u8>(mIsSoundSet) != 0u) {
        botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));
    }

    const auto* cur_as = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)), 0u, 0u);
    botw::GuestLocal<sead::SafeString> cur_as_copy;
    cur_as_copy->mStringTop = cur_as->mStringTop;

    bool match_as = false;
    if (*rawPtr(fieldAt<gptr<u8>>(sub404, 0x60u)) == nul) {
        botw::GuestLocal<sead::SafeString> as_a(sead::SafeString::fromGuestAddr(0x1012ebf8u));
        if (cur_as_copy->isEqual(*as_a)) {
            match_as = true;
        } else {
            botw::GuestLocal<sead::SafeString> as_b(sead::SafeString::fromGuestAddr(0x1012ec08u));
            if (cur_as_copy->isEqual(*as_b)) {
                match_as = true;
            }
        }
    }
    if (match_as) {
        botw::abi::call<void>(0x0339c020u, rawPtr(mActor), 0u);
    }
}

void NPCGerudoQueenRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getMapUnitParam(&mIsOnHelmet_m, "IsOnHelmet");
}

bool NPCGerudoQueenRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce48u, 0x1048ce4cu, 0x1012ebd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x1012ebc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012ebb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012eba0u>>(type);
}

BOTW_EXPORT(0x027a0068, &NPCGerudoQueenRoot::calc_);
BOTW_EXPORT(0x027a0738, &NPCGerudoQueenRoot::loadParams_);

BOTW_EXPORT(0x027a086c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027a0910, &NPCGerudoQueenRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
