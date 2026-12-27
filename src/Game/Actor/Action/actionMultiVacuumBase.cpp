// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMultiVacuumBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct PrintFormatterBuf {
    u8 mData[0x20]{};
};
BOTW_CHECK_SIZE(PrintFormatterBuf, 0x20);

struct PrintFormatterView {
    BOTW_PAD(0x00, 0x04);
    gptr<void> mOutput{};
};
BOTW_CHECK_OFFSET(PrintFormatterView, mOutput, 0x04);

struct FormatSpecBuf {
    char mData[0x20]{};
};
BOTW_CHECK_SIZE(FormatSpecBuf, 0x20);

[[maybe_unused]] void formatVacuumBoneName(void* dst_buffered_str, s32 idx) {
    botw::GuestLocal<PrintFormatterBuf> fmt_buf;
    botw::GuestLocal<FormatSpecBuf> spec_buf;
    botw::GuestLocal<be<s32>> idx_val;
    auto* fmt = botw::abi::call<void*>(0x030afd4cu, fmt_buf.ptr(), dst_buffered_str);
    auto* fmt_view =
        botw::abi::call<PrintFormatterView*>(0x030afc14u, fmt, detail::globalPtr(0x1007eae8u));
    *idx_val = idx;
    if (botw::abi::call<s32>(0x030af5b4u, fmt_view, spec_buf.ptr()) != 0) {
        const char* spec = spec_buf->mData[0] != '\0' ? spec_buf->mData : nullptr;
        botw::abi::call<void>(0x030b06f8u, idx_val.ptr(), spec, detail::ptrOf(fmt_view->mOutput));
    }
    botw::abi::call<void>(0x030af868u, fmt_view);
    botw::abi::call<void>(0x030af204u, fmt_buf->mData + 0x14, 0);
}

} // namespace

bool MultiVacuumBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b84u, 0x10489b80u, 0x1007eaa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007e9b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007e9a8u>>(type);
}

bool MultiVacuumBase::init_(sead::Heap* heap) {
    botw::GuestLocal<sead::SafeString> default_name;
#if BOTW_GUEST_LAYOUT
    default_name->mStringTop = gptr<const char>::from_raw(0x1007eaf8u);
    default_name->mVtable = gptr<const void>::from_raw(0x10263910u);
#else
    default_name->mStringTop = "Vacuum0";
#endif
    detail::vcallAt<void>(default_name.ptr(), 0x04, 0x1c);
    char* dst = detail::ptrOf(mVacuumBoneBuf);
    const char* src = detail::ptrOf(default_name->mStringTop);
    if (dst != src) {
        detail::vcallAt<void>(default_name.ptr(), 0x04, 0x1c);
        const char* p = detail::ptrOf(default_name->mStringTop);
        const u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
        s32 len = 0;
        if (static_cast<u8>(p[0]) != null_ch) {
            while (true) {
                ++len;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
                ++p;
                if (static_cast<u8>(*p) == null_ch)
                    break;
            }
        }
        const s32 cap = static_cast<s32>(mVacuumBoneBufSize);
        if (!(len < cap))
            len = cap - 1;
        botw::abi::call<void>(0x0200bfccu, dst, src, static_cast<u32>(len), 0);
        detail::writeField<u8>(dst, len, null_ch);
    }

    if (!botw::abi::call<bool>(0x02b7d14cu, detail::fieldPtr(this, 0x5c), heap,
                               detail::fieldPtr(this, 0xb4))) {
        return false;
    }

    if (!botw::abi::call<bool>(0x02b7d724u, detail::fieldPtr(this, 0x98), heap, 30,
                               detail::ptrOf(mActor))) {
        return false;
    }

    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x1007ead8u);
    }
    auto* actor = detail::ptrOf(mActor);
    if (!actor || detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) == 0u) {
        return true;
    }

    botw::GuestLocal<sead::FixedSafeString<32>> bone_name;
    bone_name->mStringTop = bone_name->mBuffer;
#if BOTW_GUEST_LAYOUT
    bone_name->mVtable = gptr<const void>::from_raw(0x10263950u);
#endif
    bone_name->mBufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, bone_name.ptr());
    bone_name->mBuffer[0] = static_cast<char>(detail::readGlobal<u8>(0x10263a00u));
#if BOTW_GUEST_LAYOUT
    bone_name->mVtable = gptr<const void>::from_raw(0x1007e9f8u);
#endif

    for (s32 i = 0; i < static_cast<s32>(*detail::ptrOf(mVacuumNum_s)); ++i) {
        formatVacuumBoneName(bone_name.ptr(), i);
        if (!botw::abi::call<bool>(0x03126af4u, detail::fieldPtr(actor, 0xbf0), bone_name.ptr(),
                                   heap)) {
            return false;
        }
    }
    return true;
}

void MultiVacuumBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (static_cast<s32>(*detail::ptrOf(mChangeableTiming_s)) == 0) {
        mFlags.set(Flag_Changeable);
    } else {
        mFlags.reset(Flag_Changeable);
    }
    mFlag115 = 0;
    mFlag114 = 0;
    detail::writeField<u32>(this, 0x118, detail::readField<u32>(detail::ptrOf(mTime_s), 0));
    detail::writeField<u32>(this, 0xa4, detail::readField<u32>(detail::ptrOf(mBaseWeight_s), 0));
    detail::writeField<u32>(this, 0xa0, detail::readField<u32>(detail::ptrOf(mTargetSpeed_s), 0));
    detail::writeField<u32>(this, 0x9c, detail::readField<u32>(detail::ptrOf(mTargetAccRate_s), 0));
    botw::abi::call<void>(0x0378da14u, detail::fieldPtr(this, 0x80));
    detail::writeField<u32>(this, 0x94, 0u);
    mField100 = 0;

    if (0 < static_cast<s32>(*detail::ptrOf(mVacuumNum_s))) {
        for (s32 i = 0;;) {
            formatVacuumBoneName(detail::fieldPtr(this, 0xb4), i);
            if (botw::abi::call<u32>(0x02b7d22cu, detail::fieldPtr(this, 0x5c)) != 0u) {
                break;
            }
            i = static_cast<s32>(mField100) + 1;
            mField100 = i;
            if (!(i < static_cast<s32>(*detail::ptrOf(mVacuumNum_s)))) {
                break;
            }
        }
    }

    mState = 0;
    mStartAS_s.callAssureTermination();
    botw::abi::call<void>(0x037946f0u, this, detail::ptrOf(mStartAS_s.mStringTop), 0u, 0u, 0u,
                          detail::readGlobal<f32>(0x1007eb00u));
}

void MultiVacuumBase::calc_() {
    const u32 state = static_cast<u32>(static_cast<s32>(mState));
    const f32 as_blend = detail::readGlobal<f32>(0x1007eb00u);
    if (state == 0u) {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) == 0u) {
            return;
        }
        mLoopAS_s.callAssureTermination();
        botw::abi::call<void>(0x037946f0u, this, detail::ptrOf(mLoopAS_s.mStringTop), 0u, 0u, 0u,
                              as_blend);
        mState = 1;
        detail::writeField<u32>(this, 0x110, detail::readGlobal<u32>(0x1007eb18u));
        const u32 timer_init = detail::readGlobal<u32>(0x1007eaf4u);
        detail::writeField<u32>(this, 0x108, timer_init);
        detail::writeField<u32>(this, 0x10c, timer_init);
        const s32 timing = static_cast<s32>(*detail::ptrOf(mChangeableTiming_s));
        if (timing == 0 || timing == 1) {
            mFlags.set(Flag_Changeable);
        } else {
            mFlags.reset(Flag_Changeable);
        }
        return;
    }

    if (state == 1u) {
        botw::abi::call<void>(0x02302924u, this);
        if (static_cast<s32>(mField100) < static_cast<s32>(*detail::ptrOf(mVacuumNum_s))) {
            if (botw::abi::call<u32>(0x02302f14u, this) == 0u ||
                (botw::abi::call<u32>(0x02b7d22cu, detail::fieldPtr(this, 0x5c)) == 0u &&
                 botw::abi::call<u32>(0x02b7d284u, detail::fieldPtr(this, 0x5c)) == 0u)) {
                botw::abi::call<void>(0x037924b4u, &mTimer108);
                return;
            }
        }
        if (static_cast<u8>(detail::ptrOf(mEndAS_s.mStringTop)[0]) ==
            detail::readGlobal<u8>(0x10263a00u)) {
            setFinished();
        } else {
            mEndAS_s.callAssureTermination();
            botw::abi::call<void>(0x037946f0u, this, detail::ptrOf(mEndAS_s.mStringTop), 0u, 0u, 0u,
                                  as_blend);
        }
        if (static_cast<s32>(*detail::ptrOf(mChangeableTiming_s)) == 0) {
            mFlags.set(Flag_Changeable);
        } else {
            mFlags.reset(Flag_Changeable);
        }
        mState = 2;
        return;
    }

    if (state == 2u) {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
            setFinished();
        }
    }
}

void MultiVacuumBase::leave_() {
#if BOTW_NATIVE_LAYOUT
    const char* src = "Vacuum0";
#else
    const char* src = reinterpret_cast<const char*>(detail::globalPtr(0x1007eb1cu));
#endif
    char* dst = detail::ptrOf(mVacuumBoneBuf);
    if (dst == src) {
        return;
    }
    s32 len = 7;
    s32 cap = static_cast<s32>(mVacuumBoneBufSize);
    if (!(len < cap)) {
        len = cap - 1;
    }
    botw::abi::call<void>(0x0200bfccu, dst, src, static_cast<u32>(len), 0);
#if BOTW_NATIVE_LAYOUT
    dst[len] = '\0';
#else
    *botw::gptr<char>::from_raw(mVacuumBoneBuf.raw() + static_cast<u32>(len)).get() = '\0';
#endif
}

void MultiVacuumBase::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mAddTimeVacuuming_s, "AddTimeVacuuming");
    getStaticParam(&mAddTimeNearVacuuming_s, "AddTimeNearVacuuming");
    getStaticParam(&mVacuumNum_s, "VacuumNum");
    getStaticParam(&mChangeableTiming_s, "ChangeableTiming");
    getStaticParam(&mEndDist_s, "EndDist");
    getStaticParam(&mMaxDist_s, "MaxDist");
    getStaticParam(&mTargetAccRate_s, "TargetAccRate");
    getStaticParam(&mTargetSpeed_s, "TargetSpeed");
    getStaticParam(&mBaseWeight_s, "BaseWeight");
    getStaticParam(&mVacuumAngle_s, "VacuumAngle");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mStartAS_s, "StartAS");
    getStaticParam(&mLoopAS_s, "LoopAS");
    getStaticParam(&mEndAS_s, "EndAS");
    getStaticParam(&mVacuumPosOffset_s, "VacuumPosOffset");
}

BOTW_EXPORT(0x02303b9c, &MultiVacuumBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023024d8, &MultiVacuumBase::init_);
BOTW_EXPORT(0x0230274c, &MultiVacuumBase::enter_);
BOTW_EXPORT(0x02302f58, &MultiVacuumBase::calc_);
BOTW_EXPORT(0x02303220, &MultiVacuumBase::leave_);
BOTW_EXPORT(0x02303300, &MultiVacuumBase::loadParams_);

} // namespace uking::action
