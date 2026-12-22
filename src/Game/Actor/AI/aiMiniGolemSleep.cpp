#include "Game/Actor/AI/aiMiniGolemSleep.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

MiniGolemSleep* MiniGolemSleep::construct(MiniGolemSleep* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<MiniGolemSleep*>(kOperatorNew, 0x98u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028e7ec0u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10128d30u);
    fieldAt<be<u32>>(self, 0x3cu) = 0u;

    fieldAt<be<u32>>(self, 0x60u) = 0x10128c64u;
    botw::abi::call<void>(0x0378dca0u, &fieldAt<u8>(self, 0x40u));
    fieldAt<be<u32>>(self, 0x4cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x50u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x54u) = 0u;
    fieldAt<be<u32>>(self, 0x58u) = 0u;
    fieldAt<u8>(self, 0x5cu) = 0u;
    fieldAt<be<u32>>(self, 0x60u) = 0x101acf10u;

    botw::abi::call<void>(0x0378dca0u, &fieldAt<u8>(self, 0x64u));
    botw::abi::call<void>(0x0378dca0u, &fieldAt<u8>(self, 0x70u));
    fieldAt<be<u32>>(self, 0x7cu) = 0x7fffffffu;
    fieldAt<be<u32>>(self, 0x80u) = 0u;
    fieldAt<sead::Vector3f>(self, 0x84u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<u8>(self, 0x90u) = 0u;
    fieldAt<be<u32>>(self, 0x94u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool MiniGolemSleep::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028e7fd8u, this, heap);
}

bool MiniGolemSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc9cu, 0x1048cca0u, 0x10128c84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c218u, 0x1048c21cu, 0x10128c44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10128c34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10128c24u>>(type);
}

BOTW_EXPORT(0x02769260, &MiniGolemSleep::construct);
BOTW_EXPORT(0x027694c8, &MiniGolemSleep::init_);
BOTW_EXPORT(0x02769a7c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02769ab8, &aiPostLeave);
BOTW_EXPORT(0x02769c20, &MiniGolemSleep::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
