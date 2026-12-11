#include "Game/Actor/AI/aiGanonNormalRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ActorMgrView {
    BOTW_PAD(0x00, 0x10);
    gptr<void> mField10{};
};
BOTW_CHECK_OFFSET(ActorMgrView, mField10, 0x10);

} // namespace

bool GanonNormalRoot::init_(sead::Heap* heap) {
    (void)heap;
    auto reg = [&](u32 key_addr, u8* entry) {
        void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
        auto* actor_mgr = rawPtr(botw::global_at<gptr<ActorMgrView>, 0x10463f6cu>());
        void* key = nullptr;
#if BOTW_GUEST_LAYOUT
        key = botw::guest_to_host<gptr<void>>(key_addr)->get();
#else
        (void)key_addr;
#endif
        botw::abi::call<void>(0x037b5e8cu, mgr, key, rawPtr(actor_mgr->mField10), entry, 0u, 0u,
                              1u);
    };
    reg(0x10463234u, mEntry0);
    reg(0x10463228u, mEntry1);
    reg(0x10463230u, mEntry2);
    reg(0x1046322cu, mEntry3);
    return true;
}

bool GanonNormalRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c158u, 0x1048c15cu, 0x100fe540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fe530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fe520u>>(type);
}

BOTW_EXPORT(0x02643ccc, &GanonNormalRoot::init_);
BOTW_EXPORT(0x0264484c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02644888, &aiPostLeave);
BOTW_EXPORT(0x02644894, &GanonNormalRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
