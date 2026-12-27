// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCEventWait.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct PairU32 {
    be<u32> first{};
    be<u32> second{};
};

void ensureNpcRtti() {
    if (detail::readGlobal<u32>(0x104868f4u) == 0u) {
        detail::writeGlobal<u32>(0x104868f8u, 0x100830d8u);
        detail::writeGlobal<u32>(0x104868f4u, 1u);
    }
}

s32 calcStringLength(const char* str, u8 null_ch) {
    s32 len = 0;
    while (detail::readField<u8>(str, len) != null_ch) {
        ++len;
        if (len > sead::SafeString::kMaxLength) {
            return 0;
        }
    }
    return len;
}

bool safeStringsEqual(const sead::SafeString& lhs, const sead::SafeString& rhs, u8 null_ch) {
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const char* const lhs_str = lhs.cstr();
    rhs.callAssureTermination();
    const char* const rhs_str = rhs.cstr();
    if (lhs_str == rhs_str) {
        return true;
    }
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        const u8 lc = detail::readField<u8>(lhs_str, i);
        const u8 rc = detail::readField<u8>(rhs_str, i);
        if (lc != rc) {
            return false;
        }
        if (lc == null_ch) {
            return true;
        }
    }
    return false;
}

} // namespace

bool NPCEventWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cf8u, 0x10489cfcu, 0x10083040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10083030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10083020u>>(type);
}

void NPCEventWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const auto* cur_as = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
    botw::GuestLocal<sead::SafeString> cur_name(cur_as->cstr());
    botw::GuestLocal<sead::SafeString> wait_name(sead::SafeString::fromGuestAddr(0x100832e4u));

    const u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
    if (safeStringsEqual(*cur_name, *wait_name, null_ch)) {
        ensureNpcRtti();
        void* actor = detail::ptrOf(mActor);
        if (actor != nullptr &&
            detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104868f8u)) != 0u) {
            detail::writeField<u32>(actor, 0xb94, 0u);
        }
    } else {
        botw::GuestLocal<sead::SafeString> talk_name(sead::SafeString::fromGuestAddr(0x100832f0u));
        if (safeStringsEqual(*cur_name, *talk_name, null_ch)) {
            ensureNpcRtti();
            void* actor = detail::ptrOf(mActor);
            if (actor != nullptr &&
                detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104868f8u)) != 0u) {
                detail::writeField<u32>(actor, 0xb94, 1u);
            }
        }
    }

    if (botw::abi::call<s32>(0x02b40c58u, detail::ptrOf(mActor)) != 0) {
        botw::GuestLocal<PairU32> pred{};
        pred->first = detail::readGlobal<u32>(0x10083018u);
        pred->second = detail::readGlobal<u32>(0x1008301cu);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x16u,
                                 0u, 0u, 0u, pred.ptr(), 1u) == 0u) {
            botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10083300u), 0u, 0u, 0u,
                                  detail::readGlobal<f32>(0x100832d8u));
        }
    }

    const char* slot_str = botw::abi::call<const char*>(
        0x03712fd0u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x37u, 1u);
    botw::GuestLocal<sead::SafeString> src_ss(slot_str);
    src_ss->callAssureTermination();
    const char* src_for_copy = src_ss->cstr();
    if (mPrevASName.mStringTop != src_ss->mStringTop) {
        src_ss->callAssureTermination();
        const u8 term_ch = detail::readGlobal<u8>(0x10263a00u);
        const char* src = src_ss->cstr();
        s32 len = calcStringLength(src, term_ch);
        const s32 cap = static_cast<s32>(mPrevASName.mBufferSize);
        if (len >= cap) {
            len = static_cast<s32>(static_cast<u32>(cap) - 1u);
        }
        auto* dst = const_cast<char*>(mPrevASName.cstr());
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(0x0200bfccu, dst, src_for_copy, static_cast<u32>(len), 0u);
#else
        if (len > 0) {
            std::memmove(dst, src_for_copy, static_cast<size_t>(len));
        }
#endif
        detail::writeField<u8>(dst, len, term_ch);
    }

    botw::GuestLocal<sead::SafeString> wait_ss(sead::SafeString::fromGuestAddr(0x100832dcu));
    botw::abi::call<void>(0x0370ee34u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x37u,
                          wait_ss.ptr(), 1u);

    if (void* ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c)) {
        botw::abi::call<void>(0x03467dbcu, ctrl);
    }

    detail::writeField<u32>(this, 0x10, detail::readGlobal<u32>(0x100832d4u));
}

void NPCEventWait::calc_() {
    botw::GuestLocal<sead::SafeString> target_ss(sead::SafeString::fromGuestAddr(0x1008331cu));
    const auto* cur_as = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);

    if (cur_as->isEqual(*target_ss)) {
        if (botw::abi::call<s32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0) {
            botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10083314u), 0u, 0u, 0u,
                                  detail::readGlobal<f32>(0x100832d8u));
        }
    } else if (botw::abi::call<s32>(0x02b40c58u, detail::ptrOf(mActor)) != 0) {
        botw::GuestLocal<PairU32> pred{};
        pred->first = detail::readGlobal<u32>(0x10083018u);
        pred->second = detail::readGlobal<u32>(0x1008301cu);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x16u,
                                 0u, 0u, 0u, pred.ptr(), 1u) == 0u) {
            botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10083314u), 0u, 0u, 0u,
                                  detail::readGlobal<f32>(0x100832d8u));
        }
    }

    void* motion_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    const f32 step = detail::readGlobal<f32>(0x1008330cu);
    if (motion_ctrl != nullptr) {
        botw::abi::call<void>(0x0330970cu, detail::readPtr(detail::ptrOf(mActor), 0x394),
                              motion_ctrl, step);
    }

    if (!(static_cast<f32>(mTimer) < detail::readGlobal<f32>(0x10083310u))) {
        void* mgr = detail::readGlobalPtr<void>(0x1046d3acu);
        if (detail::readField<u32>(mgr, 0x175b0) == 0u) {
            detail::setFailed(this);
        }
    }
    mTimer = static_cast<f32>(mTimer) + step;
}

void NPCEventWait::leave_() {
    botw::abi::call<void>(0x030e9a60u, this, 5u);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::call<void>(0x0370ee34u, val_1, 0x37u, detail::fieldPtr(this, 0x14), 0x1u);
}

BOTW_EXPORT(0x02314030, &NPCEventWait::enter_);
BOTW_EXPORT(0x02314410, &NPCEventWait::calc_);
BOTW_EXPORT(0x0231461c, &NPCEventWait::leave_);
BOTW_EXPORT(0x02313fd4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02314e34, &NPCEventWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
