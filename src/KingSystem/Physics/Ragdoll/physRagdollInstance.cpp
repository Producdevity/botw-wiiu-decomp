// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/Ragdoll/physRagdollInstance.h"

#include "prim/seadSafeString.h"

namespace ksys::phys {

namespace {
#if BOTW_GUEST_LAYOUT
constexpr u32 kGetModelBoneIndex = 0x03821b08u;
constexpr u32 kGetBoneName = 0x03821b64u;
constexpr u32 kFormatBoneName = 0x038140fcu;
constexpr u32 kGetBoneIndexByName = 0x03812870u;
constexpr u32 kFormatStrGuestAddr = 0x10321db8u;
#endif
} // namespace

void* RagdollInstance::getRagdollParam() const {
    if (mRagdollController != nullptr)
        return static_cast<u8*>(mRagdollController) + 0x14;
    return static_cast<void*>(mRagdollParam);
}

s32 RagdollInstance::getBoneIndexByModelKey() const {
#if BOTW_GUEST_LAYOUT
    void* param = getRagdollParam();
    const s32 bone_idx = botw::abi::call<s32>(kGetModelBoneIndex, param);
    void* param2 = getRagdollParam();
    const char* name = botw::abi::call<const char*>(kGetBoneName, param2, bone_idx);
    if (!name)
        return -1;

    struct NameBuf {
        char data[0x100];
    };
    botw::GuestLocal<NameBuf> formatted;
    botw::abi::call<void>(kFormatBoneName, formatted.ptr(),
                          botw::guest_to_host<const char>(kFormatStrGuestAddr), name);
    return botw::abi::call<s32>(kGetBoneIndexByName, this, formatted.ptr());
#else
    return -1;
#endif
}

BOTW_EXPORT(0x038124d8, &RagdollInstance::getRagdollParam);
BOTW_EXPORT(0x038129e0, &RagdollInstance::getBoneIndexByModelKey);

} // namespace ksys::phys
