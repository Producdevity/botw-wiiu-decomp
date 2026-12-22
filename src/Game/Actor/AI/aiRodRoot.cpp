#include "Game/Actor/AI/aiRodRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void RodRoot::destroy(RodRoot* self, u32 flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x0c, 0x1014ba5cu);
    if (u8* obj = rawPtr(fieldAt<gptr<u8>>(self, 0xacu)); obj != nullptr) {
        if (static_cast<u32>(fieldAt<be<u32>>(obj, 0x0cu)) ==
            static_cast<u32>(fieldAt<be<u32>>(self, 0xb0u))) {
            u8* sub10 = rawPtr(fieldAt<gptr<u8>>(obj, 0x10u));
            u8* sub14 = rawPtr(fieldAt<gptr<u8>>(obj, 0x14u));
            const u32 val14 = static_cast<u32>(fieldAt<be<u32>>(sub14, 0x0u));
            const auto* tag = botw::global_ptr_at<const u8, 0x1014b940u>();
            botw::abi::call<void>(0x03b9f470u, sub10, tag, val14);

            u8* obj2 = rawPtr(fieldAt<gptr<u8>>(self, 0xacu));
            u8* sub14_2 = rawPtr(fieldAt<gptr<u8>>(obj2, 0x14u));
            const u32 val14_2 = static_cast<u32>(fieldAt<be<u32>>(sub14_2, 0x0u));
            botw::abi::call<void>(0x03ba12a8u, sub10, obj2, tag, val14_2);

            u8* obj3 = rawPtr(fieldAt<gptr<u8>>(self, 0xacu));
            botw::abi::call<void>(0x03b95524u, obj3);
        }
    }

    if (reinterpret_cast<u8*>(self) + 0xc4u != nullptr) {
        botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0xd0u, 8u, 8u, 0x028789a4u,
                              0u, 0u);
        botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0xc8u);
    }

    botw::abi::call<void>(0x0327a840u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

bool RodRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7f0u, 0x1048d7f4u, 0x1014b8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b520u, 0x1048b524u, 0x1014b890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014b880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014b870u>>(type);
}

BOTW_EXPORT(0x02877050, &RodRoot::destroy);
BOTW_EXPORT(0x02878a38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02878a74, &aiPostLeave);
BOTW_EXPORT(0x02878b24, &RodRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
