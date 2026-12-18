// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameterIO.h"

namespace sead {
class Heap;
}

namespace ksys::res {
struct Handle {
    BOTW_PAD(0x00, 0x30);
};
BOTW_CHECK_SIZE(Handle, 0x30);

struct LoadRequest {
    BOTW_PAD(0x00, 0x08);
    sead::SafeString mRequester;
    BOTW_PAD(0x10, 0x40);
};
BOTW_CHECK_SIZE(LoadRequest, 0x50);
} // namespace ksys::res

namespace ksys::phys {

class RagdollControllerKeyList;

struct GroupFilter {
    BOTW_PAD(0x00, 0x100);
    be<s32> mLayerFirst;
    be<s32> mLayerLast;
};
BOTW_CHECK_OFFSET(GroupFilter, mLayerFirst, 0x100);
BOTW_CHECK_OFFSET(GroupFilter, mLayerLast, 0x104);

struct LayerTable : public agl::utl::IParameterObj {
    agl::utl::Parameter<s32> layer_values[32];
    gptr<GroupFilter> filter;
    be<s32> layer;
    be<s32> num_layers;
};
BOTW_CHECK_SIZE(LayerTable, 0x228);
BOTW_CHECK_OFFSET(LayerTable, filter, 0x21c);
BOTW_CHECK_OFFSET(LayerTable, layer, 0x220);
BOTW_CHECK_OFFSET(LayerTable, num_layers, 0x224);

struct CharacterControllerTable : public agl::utl::IParameterObj {
    agl::utl::Parameter<f32> params[36];
};
BOTW_CHECK_SIZE(CharacterControllerTable, 0x25c);

class SystemData {
  public:
    static constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
    static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
    static constexpr u32 kHandleCtor = 0x037e5ec0u;
    static constexpr u32 kHandleLoad = 0x037e6210u;
    static constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
    static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    static constexpr u32 kContactLayerToText = 0x0332ec90u;
    static constexpr u32 kCharCtrlParamToText = 0x0332f278u;
    static constexpr u32 kApplyLayerTableArchive = 0x038dc57cu;
    static constexpr u32 kApplyCharCtrlTableArchive = 0x038dce28u;
    static constexpr u32 kGetGlobalLock = 0x030ac724u;
    static constexpr u32 kCriticalSectionLock = 0x030bb668u;
    static constexpr u32 kCriticalSectionUnlock = 0x030bb69cu;
    static constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
    static constexpr u32 kMemMove = 0x04004fd0u;
    static constexpr u32 kRegisterDtor = 0x0420ce6cu;
    static constexpr u32 kInitStaticName = 0x030ac648u;

    template <typename Table, s32 Count> struct Tables {
        Table mTables[Count];
        agl::utl::ParameterList mParamList;
        agl::utl::IParameterIO mParamIO;
        gptr<res::Handle> mResHandle;
    };

    using LayerMatrix = Tables<LayerTable, 32>;
    BOTW_CHECK_SIZE(LayerMatrix, 0x46b4);
    BOTW_CHECK_OFFSET(LayerMatrix, mParamList, 0x4500);
    BOTW_CHECK_OFFSET(LayerMatrix, mParamIO, 0x4524);
    BOTW_CHECK_OFFSET(LayerMatrix, mResHandle, 0x46b0);

    using CharCtrlTables = Tables<CharacterControllerTable, 1>;
    BOTW_CHECK_SIZE(CharCtrlTables, 0x410);
    BOTW_CHECK_OFFSET(CharCtrlTables, mResHandle, 0x40c);

    void loadLayerTable(sead::Heap* heap, GroupFilter* filter, s32 type);
    void loadCharacterCtrlTable(sead::Heap* heap);
    void loadRagdollCtrlKeyList(sead::Heap* heap);

    void* loadLayerTableRes(const LayerMatrix& matrix, s32 type);
    void* loadMaterialTableRes();
    void* loadSubMaterialTableRes();
    void* loadContactInfoTableRes(s32 type);
    void* loadCharacterCtrlTableRes();

    LayerMatrix mLayerMatrices[2];
    gptr<res::Handle> mMaterialTableHandle;
    gptr<res::Handle> mSubMaterialTableHandle;
    gptr<res::Handle> mContactInfoTableHandles[2];
    CharCtrlTables mCharacterCtrlTable;
    gptr<RagdollControllerKeyList> mRagdollCtrlKeyList;
    gptr<res::Handle> mRagdollCtrlKeyListHandle;
};
BOTW_CHECK_OFFSET(SystemData, mMaterialTableHandle, 0x8d68);
BOTW_CHECK_OFFSET(SystemData, mSubMaterialTableHandle, 0x8d6c);
BOTW_CHECK_OFFSET(SystemData, mContactInfoTableHandles, 0x8d70);
BOTW_CHECK_OFFSET(SystemData, mCharacterCtrlTable, 0x8d78);
BOTW_CHECK_OFFSET(SystemData, mRagdollCtrlKeyList, 0x9188);
BOTW_CHECK_OFFSET(SystemData, mRagdollCtrlKeyListHandle, 0x918c);

} // namespace ksys::phys
