#include "Game/Actor/AI/aiCapturedActorRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void fillVec3(void* base, s32 offset, u32 val) {
    for (s32 i = 0; i < 3; ++i)
        detail::writeField<u32>(base, offset + i * 4, val);
}

} // namespace

CapturedActorRoot* CapturedActorRoot::construct(CapturedActorRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CapturedActorRoot*>(detail::allocObject(0xa0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100d8370u);

    void* sub20 = detail::addOffset(self, 0x20);
    botw::abi::call<void>(0x04211384u, sub20, 0x18u);
    detail::writeField<u32>(sub20, 0x00, 0u);
    detail::writeField<u32>(sub20, 0x04, 0u);
    detail::writePtr(sub20, 0x08, sub20);
    detail::writeField<u32>(sub20, 0x0c, 0u);
    detail::writeGuestPtr(sub20, 0x10, 0x100d8124u);

    for (s32 off = 0x38; off <= 0x5c; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x100d81bcu);
    fillVec3(self, 0x6c, f_val);
    fillVec3(self, 0x78, f_val);
    detail::writeField<u32>(self, 0x84, f_val);
    detail::writeField<u32>(self, 0x88, 0u);
    detail::writeField<u32>(self, 0x8c, 0u);
    fillVec3(self, 0x90, f_val);

    detail::writeField<u8>(self, 0x9c, 0u);
    detail::writeField<u8>(self, 0x9d, 0u);
    detail::writeField<u8>(self, 0x9e, 0u);
    return self;
}

bool CapturedActorRoot::init_(sead::Heap* heap) {
    virtualCall<void>(this, 0x0Cu, 8, heap);
    return true;
}

void CapturedActorRoot::leave_() {}

bool CapturedActorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b5c8u, 0x1048b5ccu, 0x100d8104u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d808cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d807cu>>(type);
}

BOTW_EXPORT(0x02534038, &CapturedActorRoot::construct);
BOTW_EXPORT(0x02534224, &CapturedActorRoot::init_);
BOTW_EXPORT(0x02534b38, &CapturedActorRoot::leave_);
BOTW_EXPORT(0x02536110, &CapturedActorRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025361d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
