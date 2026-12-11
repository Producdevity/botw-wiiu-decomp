// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetTreasure.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct BufferedStringView {
    gptr<char> mBuf{};
    gptr<void> mVtable{};
    be<s32> mBufSize{};
};
BOTW_CHECK_OFFSET(BufferedStringView, mBufSize, 0x08);

} // namespace

bool SetTreasure::oneShot_() {
    auto* dst = reinterpret_cast<BufferedStringView*>(detail::ptrOf(mDropActorName_a));
    char* dst_buf = detail::ptrOf(dst->mBuf);
    detail::vcallAt<void>(&mActorName_d, 0x04, 0x1c);
    const char* src = mActorName_d.cstr();
    if (dst_buf == src) {
        return true;
    }

    detail::vcallAt<void>(&mActorName_d, 0x04, 0x1c);
    const char* p = mActorName_d.cstr();
    const u8 term = detail::readGlobal<u8>(0x10263a00u);
    s32 len = 0;
    while (static_cast<u8>(p[len]) != term) {
        ++len;
        if (len > 0x80000) {
            len = 0;
            break;
        }
    }

    const s32 cap = static_cast<s32>(dst->mBufSize);
    if (len >= cap) {
        len = cap - 1;
    }
    botw::abi::call<void>(0x04004fd0u, dst_buf, src, len, 0);
#if BOTW_NATIVE_LAYOUT
    dst_buf[len] = static_cast<char>(term);
#else
    *botw::gptr<u8>::from_raw(dst->mBuf.raw() + static_cast<u32>(len)).get() = term;
#endif
    return true;
}

bool SetTreasure::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a574u, 0x1048a578u, 0x1009c938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009c928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009c918u>>(type);
}

void SetTreasure::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getAITreeVariable(&mDropActorName_a, "DropActorName");
}

BOTW_EXPORT(0x023aa598, &SetTreasure::oneShot_);
BOTW_EXPORT(0x023aa674, &SetTreasure::loadParams_);
BOTW_EXPORT(0x023aa544, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023aaa98, &SetTreasure::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
