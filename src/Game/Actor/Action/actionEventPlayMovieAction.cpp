// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayMovieAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void initMovieNameString(void* base, s32 offset, u32 src_rodata_addr) {
    void* str = detail::addOffset(base, offset);
    detail::writeField<u32>(str, 0x0, detail::guestAddrOf(detail::addOffset(str, 0x0c)));
    detail::writeGuestPtr(str, 0x4, 0x10263950u);
    detail::writeField<u32>(str, 0x8, 0x20u);
    botw::abi::call<void>(0x030b0fbcu, str);
    detail::writeGuestPtr(str, 0x4, 0x102a5b9cu);

#if BOTW_GUEST_LAYOUT
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    const u32 dst_raw = detail::readField<u32>(str, 0x0);
    detail::writeField<u8>(detail::globalPtr(dst_raw), 0, nul);
    detail::writeGuestPtr(str, 0x4, 0x102a5bccu);

    botw::GuestLocal<sead::SafeString> src_str(sead::SafeString::NoInitTag{});
    src_str->mStringTop = gptr<const char>::from_raw(src_rodata_addr);
    src_str->mVtable = gptr<const void>::from_raw(0x10263910u);

    src_str->callAssureTermination();
    const u32 src_raw = src_str->mStringTop.raw();
    if (dst_raw != src_raw) {
        src_str->callAssureTermination();
        const char* scan = src_str->mStringTop;
        s32 length = 0;
        while (static_cast<u8>(*scan) != nul) {
            ++length;
            ++scan;
            if (length > 0x80000) {
                length = 0;
                break;
            }
        }
        const s32 buf_size = detail::readField<s32>(str, 0x8);
        if (length >= buf_size)
            length = buf_size - 1;
        botw::abi::call<void>(0x04004fd0u, detail::globalPtr(dst_raw), detail::globalPtr(src_raw),
                              static_cast<u32>(length), 0u);
        detail::writeField<u8>(detail::globalPtr(dst_raw), length, nul);
    }
#else
    (void)src_rodata_addr;
    detail::writeGuestPtr(str, 0x4, 0x102a5bccu);
#endif
}

} // namespace

EventPlayMovieAction* EventPlayMovieAction::construct(EventPlayMovieAction* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = static_cast<EventPlayMovieAction*>(detail::allocObject(0x60u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x102a5c34u);

    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x102a5b7cu);
    initMovieNameString(self, 0x1c, 0x102a5c1cu);

    for (u32 i = 0; i < 6u; ++i) {
        detail::writeField<u32>(self, 0x48 + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x102a5c04u + i * 4u));
    }
    return self;
}

void EventPlayMovieAction::loadParams_() { getDynamicParam(&mFileName_d, "FileName"); }

bool EventPlayMovieAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd90u, 0x10492c98u, 0x102a5b8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a5b6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a5b5cu>>(type);
}

void EventPlayMovieAction::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    detail::setFinished(this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x032b62b0, &EventPlayMovieAction::construct);
BOTW_EXPORT(0x032b6568, &EventPlayMovieAction::calc_);
BOTW_EXPORT(0x032b6508, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b65dc, &EventPlayMovieAction::loadParams_);
BOTW_EXPORT(0x032b699c, &EventPlayMovieAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
