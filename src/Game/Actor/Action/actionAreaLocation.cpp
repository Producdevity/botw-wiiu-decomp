// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaLocation.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void initFixedSafeString256FromGuest(void* base, s32 offset, u32 src_rodata_addr) {
    void* str = detail::addOffset(base, offset);
    detail::writeField<u32>(str, 0x0, detail::guestAddrOf(detail::addOffset(str, 0x0c)));
    detail::writeGuestPtr(str, 0x4, 0x10263950u);
    detail::writeField<u32>(str, 0x8, 0x100u);
    botw::abi::call<void>(0x030b0fbcu, str);
    detail::writeGuestPtr(str, 0x4, 0x1001c270u);

#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> src_str(sead::SafeString::NoInitTag{});
    src_str->mStringTop = gptr<const char>::from_raw(src_rodata_addr);
    src_str->mVtable = gptr<const void>::from_raw(0x10263910u);

    const u32 dst_raw = detail::readField<u32>(str, 0x0);
    src_str->callAssureTermination();
    const u32 src_raw = src_str->mStringTop.raw();
    if (dst_raw != src_raw) {
        src_str->callAssureTermination();
        const char* scan = src_str->mStringTop;
        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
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
        botw::abi::call<void>(0x0200bfccu, detail::globalPtr(dst_raw), detail::globalPtr(src_raw),
                              static_cast<u32>(length), 0u);
        detail::writeField<u8>(detail::globalPtr(dst_raw), length, nul);
    }
#else
    (void)src_rodata_addr;
#endif

    detail::writeGuestPtr(str, 0x4, 0x1001c2a0u);
}

} // namespace

AreaLocation* AreaLocation::construct(AreaLocation* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AreaLocation*>(detail::allocObject(0x158u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1001c34cu);

    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeField<u8>(self, 0x1c, 0u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    void* sub = detail::addOffset(self, 0x20);
    detail::writeField<u32>(sub, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(sub, 0x4, 0x08000082u);
    detail::writeField<u8>(sub, 0x8, 0u);
    detail::writeGuestPtr(sub, 0x0c, 0x1001c2f0u);
    detail::writeField<u8>(sub, 0x10, 1u);
    initFixedSafeString256FromGuest(sub, 0x14, 0x1001c24cu);
    detail::writeField<u32>(sub, 0x120, 0xffffffffu);
    detail::writeField<u32>(sub, 0x124, 0xffffffffu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(sub, 0x128));
    detail::writeField<u32>(sub, 0x134, 0u);
    return self;
}

bool AreaLocation::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048765cu, 0x10487660u, 0x1001c308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001c260u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001c250u>>(type);
}

void AreaLocation::loadParams_() {
    getMapUnitParam(&mLocationPriority_m, "LocationPriority");
    getMapUnitParam(&mMessageID_m, "MessageID");
}

void AreaLocation::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x020df5b8u, this, params);
}
void AreaLocation::calc_() { botw::abi::tail_call<void>(0x020df5b8u, this); }

BOTW_EXPORT(0x020df00c, &AreaLocation::construct);
BOTW_EXPORT(0x020df66c, &AreaLocation::enter_);
BOTW_EXPORT(0x020df670, &AreaLocation::calc_);
BOTW_EXPORT(0x020dfc44, &AreaLocation::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020df730, &AreaLocation::loadParams_);

} // namespace uking::action
