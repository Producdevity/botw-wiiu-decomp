#include "Game/Actor/AI/aiSeqNextMessage.h"

namespace uking::ai {

bool SeqNextMessage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d950u, 0x1048d954u, 0x1014ff58u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x1014ff28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014ff18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014ff08u>>(type);
}

BOTW_EXPORT(0x02892c9c, &aiPostLeave);
BOTW_EXPORT(0x02892da4, &SeqNextMessage::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
