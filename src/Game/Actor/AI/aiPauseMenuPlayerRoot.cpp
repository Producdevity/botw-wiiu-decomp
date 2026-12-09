#include "Game/Actor/AI/aiPauseMenuPlayerRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool PauseMenuPlayerRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cfecu, 0x1048cff0u, 0x10136810u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10136800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101367f0u>>(type);
}

void PauseMenuPlayerRoot::calc_() {
    if (fieldAt<u8>(this, 0x20u) != 0) {
        aiChangeChildRaw(this, rodataStr<0x101368bcu>("抱え"));
        fieldAt<u8>(this, 0x20u) = 0;
    } else if (fieldAt<u8>(this, 0x21u) != 0) {
        aiChangeChildRaw(this, rodataStr<0x101368d0u>("アイテム"));
        fieldAt<u8>(this, 0x21u) = 0;
    }

    auto* child = vcallGetCurrentChild();
    bool need_select = false;
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x101368bcu>("抱え")) ||
            aiIsCurrentChildRaw(this, rodataStr<0x101368d0u>("アイテム"))) {
            need_select = true;
        }
    }

    if (need_select) {
        botw::abi::call<void>(0x027e6e38u, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x101368bcu>("抱え"))) {
        using PausePlayerType =
            sead::RuntimeTypeInfo::TypeNode<0x1048cfe4u, 0x1048cfe8u, 0x10136850u>;
        if (void* player =
                dynamicCast<PausePlayerType>(static_cast<ksys::act::Actor*>(mActor), 0xE8u)) {
            if (fieldAt<u8>(player, 0x838u) == 0)
                botw::abi::call<void>(0x027e6e38u, this);
        }
    }
}

BOTW_EXPORT(0x027e6ddc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e7030, &PauseMenuPlayerRoot::calc_);
BOTW_EXPORT(0x027e7790, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e77cc, &aiPostLeave);
BOTW_EXPORT(0x027e77d8, &PauseMenuPlayerRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
