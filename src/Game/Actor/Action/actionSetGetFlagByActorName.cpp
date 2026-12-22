// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetGetFlagByActorName.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

[[maybe_unused]] s32 calcSafeStringLength(const char* s, u8 nul) {
    if (static_cast<u8>(s[0]) == nul) {
        return 0;
    }
    s32 len = 0;
    for (;;) {
        ++len;
        if (len > 0x80000) {
            return 0;
        }
        if (static_cast<u8>(s[len]) == nul) {
            return len;
        }
    }
}

[[maybe_unused]] bool isDelimiterChar(u8 ch, const sead::SafeString* delim, u8 nul) {
#if BOTW_GUEST_LAYOUT
    detail::vcallAt<void>(delim, 0x04, 0x1c);
    const char* p = delim->cstr();
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 d = static_cast<u8>(p[i]);
        if (d == nul) {
            return false;
        }
        if (d == ch) {
            return true;
        }
    }
    return false;
#else
    (void)ch;
    (void)delim;
    (void)nul;
    return false;
#endif
}

} // namespace

SetGetFlagByActorName* SetGetFlagByActorName::construct(SetGetFlagByActorName* self,
                                                        const InitArg* arg) {
    if (!self) {
        self = static_cast<SetGetFlagByActorName*>(detail::allocObject(0xa4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x023a3bb0u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1009b348u);
    detail::writeField<u32>(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x14, 0x10263910u);

    detail::writeField<u32>(self, 0x18, detail::guestAddrOf(detail::addOffset(self, 0x24)));
    detail::writeField<u32>(self, 0x1c, 0x10263950u);
    detail::writeField<s32>(self, 0x20, 0x80);
    botw::abi::call<void>(0x030b0fbcu, detail::addOffset(self, 0x18));
    detail::writeField<u32>(self, 0x1c, 0x1009b1ecu);
    detail::writeField<u8>(self, 0x24, detail::readGlobal<u8>(0x10263a00u));
    detail::writeField<u32>(self, 0x1c, 0x1009b21cu);
    return self;
}

bool SetGetFlagByActorName::oneShot_() {
#if BOTW_GUEST_LAYOUT
    const char* list_cstr = botw::abi::call<const char*>(0x02b7cf48u, this);

    botw::GuestLocal<sead::SafeString> list_str(sead::SafeString::NoInitTag{});
    list_str->mStringTop = list_cstr;
    list_str->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);

    botw::GuestLocal<sead::FixedSafeString<32>> token_buf(sead::SafeString::NoInitTag{});
    token_buf->mStringTop = token_buf->mBuffer;
    token_buf->mVtable = gptr<const void>::from_raw(0x10263950u);
    token_buf->mBufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, token_buf.ptr());
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    token_buf->mBuffer[0] = static_cast<char>(nul);
    token_buf->mVtable = gptr<const void>::from_raw(0x1009b284u);

    botw::GuestLocal<sead::SafeString> delim(sead::SafeString::NoInitTag{});
    delim->mStringTop = gptr<const char>::from_raw(0x1009b324u);
    delim->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);

    s32 it_index = 0;
    for (;;) {
        detail::vcallAt<void>(list_str.ptr(), 0x04, 0x1c);
        const s32 list_len = calcSafeStringLength(list_str->cstr(), nul);
        if (it_index == list_len + 1) {
            return false;
        }

        botw::GuestLocal<sead::SafeString> end_delim(sead::SafeString::NoInitTag{});
        end_delim->mStringTop = delim->mStringTop;
        end_delim->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);

        s32 end_index = it_index;
        detail::vcallAt<void>(list_str.ptr(), 0x04, 0x1c);
        const s32 cur_len = calcSafeStringLength(list_str->cstr(), nul);
        if (end_index >= 0 && end_index <= cur_len) {
            for (;;) {
                const u8 ch = static_cast<u8>(list_str->cstr()[end_index]);
                if (ch == nul || isDelimiterChar(ch, end_delim.ptr(), nul)) {
                    break;
                }
                ++end_index;
            }
            ++end_index;
        }

        s32 copy_len = end_index - it_index - 1;
        detail::vcallAt<void>(list_str.ptr(), 0x04, 0x1c);
        const s32 src_len = calcSafeStringLength(list_str->cstr(), nul);

        botw::GuestLocal<sead::SafeString> sub_src(sead::SafeString::NoInitTag{});
        sub_src->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
        if (it_index < 0 || it_index > src_len) {
            sub_src->mStringTop = detail::readGlobalPtr<const char>(0x10549fecu);
        } else {
            sub_src->mStringTop = list_str->cstr() + it_index;
        }
        detail::vcallAt<void>(sub_src.ptr(), 0x04, 0x1c);

        char* dst_ptr = const_cast<char*>(token_buf->mStringTop.get());
        const char* src_ptr = sub_src->cstr();
        if (dst_ptr != src_ptr) {
            if (copy_len < 0) {
                detail::vcallAt<void>(sub_src.ptr(), 0x04, 0x1c);
                copy_len = calcSafeStringLength(sub_src->cstr(), nul);
            }
            const s32 buf_size = static_cast<s32>(token_buf->mBufferSize);
            if (copy_len >= buf_size) {
                copy_len = buf_size - 1;
            }
            botw::abi::call<void>(0x04004fd0u, dst_ptr, src_ptr, copy_len, 0u);
            dst_ptr[copy_len] = static_cast<char>(nul);
        }

        if (botw::abi::call<u32>(0x033947ccu, &mActorName_d, token_buf.ptr()) != 0u) {
            return botw::abi::call<u32>(0x023a3c68u, this) != 0u;
        }

        detail::vcallAt<void>(list_str.ptr(), 0x04, 0x1c);
        const s32 adv_len = calcSafeStringLength(list_str->cstr(), nul);
        if (it_index >= 0 && it_index <= adv_len) {
            for (;;) {
                const u8 ch = static_cast<u8>(list_str->cstr()[it_index]);
                if (ch == nul || isDelimiterChar(ch, delim.ptr(), nul)) {
                    break;
                }
                ++it_index;
            }
            ++it_index;
        }
    }
#else
    return false;
#endif
}

bool SetGetFlagByActorName::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4e4u, 0x1048a4e8u, 0x1009b1dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a4ccu, 0x1048a4d0u, 0x1009b1ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009b1bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009b1acu>>(type);
}

bool SetGetFlagByActorName::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023a3f54u, this, heap);
}

void SetGetFlagByActorName::loadParams_() {
    botw::abi::call<void>(0x023a3f5cu, this);
    getDynamicParam(&mActorName_d, "ActorName");
}

BOTW_EXPORT(0x023a5020, &SetGetFlagByActorName::construct);
BOTW_EXPORT(0x023a51ac, &SetGetFlagByActorName::oneShot_);
BOTW_EXPORT(0x023a57b4, &SetGetFlagByActorName::loadParams_);
BOTW_EXPORT(0x023a57b0, &SetGetFlagByActorName::init_);
BOTW_EXPORT(0x023a5158, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023a3c14u>);
BOTW_EXPORT(0x023a5f84, &SetGetFlagByActorName::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
