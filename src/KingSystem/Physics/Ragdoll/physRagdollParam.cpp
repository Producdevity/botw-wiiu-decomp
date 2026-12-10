// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/Ragdoll/physRagdollParam.h"

#include <cstring>

namespace ksys::phys {

namespace {

void initStrParam(agl::utl::Parameter<sead::SafeString>& param, const char* name,
                  agl::utl::IParameterObj* obj) {
#if BOTW_GUEST_LAYOUT
    param.mValue.mStringTop = gptr<const char>::from_raw(0x10263a00u);
    param.mValue.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
    param.mVtable = gptr<const void>::from_raw(RagdollParam::kParamStrVtable);
    botw::GuestLocal<sead::SafeString> ss_name(botw::guest_rodata_cstr(name));
    botw::GuestLocal<sead::SafeString> ss_meta(botw::guest_rodata_cstr(""));
    param.initializeListNode(*ss_name, *ss_name, *ss_meta, obj);
    botw::abi::call<void>(RagdollParam::kSafeStringAssign, &param.mValue,
                          botw::guest_to_host<const sead::SafeString>(0x10549fecu));
#else
    param.init("", name, name, "", obj);
#endif
}

#if BOTW_GUEST_LAYOUT
s32 calcSafeStringLength(const char* s, u8 nul) {
    if (static_cast<u8>(*s) == nul)
        return 0;
    s32 len = 0;
    while (true) {
        ++len;
        if (len > 0x80000)
            return 0;
        ++s;
        if (static_cast<u8>(*s) == nul)
            return len;
    }
}
#endif

} // namespace

RagdollParam* constructRagdollParam(RagdollParam* self) {
    if (!self) {
        self = botw::abi::call<RagdollParam*>(agl::utl::kOperatorNew,
                                              static_cast<u32>(sizeof(RagdollParam)));
        if (!self)
            return nullptr;
    }
    new (self) RagdollParam();
    return self;
}

RagdollParam::RagdollParam()
    : contact_point_info(), collision_info(), ragdoll_setup_file_path(),
      ragdoll_setup_file_stem(sead::SafeString::NoInitTag{}) {
#if BOTW_GUEST_LAYOUT
    mVtable = gptr<const void>::from_raw(kVtable);
#endif
    initStrParam(contact_point_info, "contact_point_info", this);
    initStrParam(collision_info, "collision_info", this);
    initStrParam(ragdoll_setup_file_path, "ragdoll_setup_file_path", this);
    ragdoll_setup_file_stem.mStringTop = ragdoll_setup_file_stem.mBuffer;
    ragdoll_setup_file_stem.mBufferSize = 32;
#if BOTW_GUEST_LAYOUT
    ragdoll_setup_file_stem.mVtable = gptr<const void>::from_raw(0x10263950u);
    botw::abi::call<void>(kBufferedAssureTerm, &ragdoll_setup_file_stem);
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    *const_cast<char*>(ragdoll_setup_file_stem.cstr()) = static_cast<char>(nul);
    ragdoll_setup_file_stem.mVtable = gptr<const void>::from_raw(kStemVtable);
#else
    ragdoll_setup_file_stem.mBuffer[0] = '\0';
#endif
}

void RagdollParam::postRead_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kPathGetFileName, &ragdoll_setup_file_stem,
                          &ragdoll_setup_file_path.mValue);
    botw::GuestLocal<sead::SafeString> suffix(botw::guest_rodata_cstr(".hkrg"));
    ragdoll_setup_file_stem.callAssureTermination();
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    const s32 stem_len = calcSafeStringLength(ragdoll_setup_file_stem.cstr(), nul);
    suffix->callAssureTermination();
    const s32 suffix_len = calcSafeStringLength(suffix->cstr(), nul);
    if (stem_len < suffix_len)
        return;

    const s32 start = stem_len - suffix_len;
    botw::GuestLocal<sead::SafeString> tail(ragdoll_setup_file_stem.cstr() + start);
    tail->callAssureTermination();
    tail->callAssureTermination();
    suffix->callAssureTermination();
    const char* lhs = tail->cstr();
    const char* rhs = suffix->cstr();
    if (lhs != rhs) {
        if (suffix_len <= 0)
            return;
        for (s32 i = 0; i < suffix_len; ++i) {
            const u8 c = static_cast<u8>(lhs[i]);
            if (c != static_cast<u8>(rhs[i]))
                return;
            if (c == nul)
                break;
        }
    }
    const_cast<char*>(ragdoll_setup_file_stem.cstr())[start] = static_cast<char>(nul);
#else
    const char* path = ragdoll_setup_file_path.mValue.cstr();
    if (!path)
        return;
    const char* slash = std::strrchr(path, '/');
    const char* base = slash ? slash + 1 : path;
    std::strncpy(ragdoll_setup_file_stem.mBuffer, base, 31);
    ragdoll_setup_file_stem.mBuffer[31] = '\0';
    const std::size_t len = std::strlen(ragdoll_setup_file_stem.mBuffer);
    if (len >= 5 && std::strcmp(ragdoll_setup_file_stem.mBuffer + len - 5, ".hkrg") == 0)
        ragdoll_setup_file_stem.mBuffer[len - 5] = '\0';
#endif
}

BOTW_EXPORT(0x03814620, &constructRagdollParam);

} // namespace ksys::phys
