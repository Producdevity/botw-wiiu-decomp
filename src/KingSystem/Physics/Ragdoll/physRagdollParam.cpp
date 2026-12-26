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
    botw::GuestLocal<sead::SafeString> suffix(sead::SafeString::fromGuestAddr(kFileExtension));
    ragdoll_setup_file_stem.removeSuffix(*suffix);
#else
    const char* path = ragdoll_setup_file_path.mValue.cstr();
    if (!path)
        return;
    const char* slash = std::strrchr(path, '/');
    const char* base = slash ? slash + 1 : path;
    std::strncpy(ragdoll_setup_file_stem.mBuffer, base, 31);
    ragdoll_setup_file_stem.mBuffer[31] = '\0';
    ragdoll_setup_file_stem.removeSuffix(sead::SafeString(".hkrg"));
#endif
}

BOTW_EXPORT(0x03814620, &constructRagdollParam);
BOTW_EXPORT(0x03814890, &RagdollParam::postRead_);

} // namespace ksys::phys
