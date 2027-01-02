// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "resource/seadArchiveRes.h"

#include "botw/abi.h"

namespace sead {

ArchiveRes::ArchiveRes() {
    mEnable = 0;
    setVtable(kVtable);
}

void ArchiveRes::doCreate_(u8* buffer, u32, Heap*) {
    mEnable = callVirtual<u8>(kVtPrepareArchive, buffer);
}

bool ArchiveRes::isExistFileImpl_(const SafeString& path) {
    return callVirtual<s32>(kVtConvertPathToEntryID, &path) != -1;
}

BOTW_EXPORT(0x030b6c94, &ArchiveRes::doCreate_);
BOTW_EXPORT(0x030b6cd0, &ArchiveRes::isExistFileImpl_);

} // namespace sead
