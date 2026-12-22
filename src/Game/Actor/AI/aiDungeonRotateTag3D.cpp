#include "Game/Actor/AI/aiDungeonRotateTag3D.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

DungeonRotateTag3D* DungeonRotateTag3D::construct(DungeonRotateTag3D* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<DungeonRotateTag3D*>(kOperatorNew,
                                                    static_cast<u32>(sizeof(DungeonRotateTag3D)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100e59b8u);
    detail::writeField<u32>(self, 0x20, 0u);
    for (s32 off = 0x24; off <= 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);

    detail::writeField<u32>(self, 0x40, 0u);
    const auto* mtx_ident = botw::global_ptr_at<const be<u32>, 0x10549864u>();
    for (s32 i = 0; i < 12; ++i)
        detail::writeField<u32>(self, 0x44 + i * 4, static_cast<u32>(mtx_ident[i]));
    for (s32 i = 0; i < 12; ++i)
        detail::writeField<u32>(self, 0x74 + i * 4, static_cast<u32>(mtx_ident[i]));

    const auto* vec_init = botw::global_ptr_at<const be<u32>, 0x10549dd0u>();
    for (s32 i = 0; i < 3; ++i)
        detail::writeField<u32>(self, 0xa4 + i * 4, static_cast<u32>(vec_init[i]));

    const u32 f_val = detail::readGlobal<u32>(0x100e58bcu);
    detail::writeField<u8>(self, 0xc1, 0u);
    detail::writeField<u32>(self, 0xbc, f_val);
    detail::writeField<u32>(self, 0xb0, 0xffffffffu);
    detail::writeField<u32>(self, 0xc8, 0u);
    detail::writeField<u32>(self, 0xcc, 0u);
    detail::writeField<u32>(self, 0xc4, f_val);
    detail::writeField<u32>(self, 0xb4, 0u);
    detail::writeField<u32>(self, 0xb8, f_val);
    detail::writeField<u8>(self, 0xc0, 0u);
    return self;
}

void DungeonRotateTag3D::leave_() {
    u8* handle = rawPtr(fieldAt<gptr<u8>>(this, 0xc8u));
    if (handle == nullptr)
        return;
    u8* obj = rawPtr(fieldAt<gptr<u8>>(handle, 0x0u));
    if (obj == nullptr)
        return;
    if (static_cast<u32>(fieldAt<be<u32>>(obj, 0x0cu)) !=
        static_cast<u32>(fieldAt<be<u32>>(handle, 0x04u))) {
        return;
    }

    u8* sub10 = rawPtr(fieldAt<gptr<u8>>(obj, 0x10u));
    u8* sub14 = rawPtr(fieldAt<gptr<u8>>(obj, 0x14u));
    const u32 val14 = static_cast<u32>(fieldAt<be<u32>>(sub14, 0x0u));
    const auto* tag = botw::global_ptr_at<const u8, 0x100e58f0u>();
    botw::abi::call<void>(0x03b9f470u, sub10, tag, val14);

    u8* obj2 = rawPtr(fieldAt<gptr<u8>>(handle, 0x0u));
    u8* sub14_2 = rawPtr(fieldAt<gptr<u8>>(obj2, 0x14u));
    const u32 val14_2 = static_cast<u32>(fieldAt<be<u32>>(sub14_2, 0x0u));
    botw::abi::call<void>(0x03ba12a8u, sub10, obj2, tag, val14_2);

    u8* obj3 = rawPtr(fieldAt<gptr<u8>>(handle, 0x0u));
    botw::abi::call<void>(0x03b95ad8u, obj3, -1);
}

bool DungeonRotateTag3D::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb60u, 0x1048bb64u, 0x100e58e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e58d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e58c0u>>(type);
}

BOTW_EXPORT(0x02586364, &DungeonRotateTag3D::construct);
BOTW_EXPORT(0x02586fe8, &DungeonRotateTag3D::leave_);
BOTW_EXPORT(0x025875c4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02587600, &aiPostLeave);
BOTW_EXPORT(0x0258760c, &DungeonRotateTag3D::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
