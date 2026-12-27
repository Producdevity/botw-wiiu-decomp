// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkFourFootActorLustGrass.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ActorView {
    BOTW_PAD(0x00, 0x330);
    gptr<void> mModelList{};
};
BOTW_CHECK_OFFSET(ActorView, mModelList, 0x330);

} // namespace

bool ForkFourFootActorLustGrass::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ad8u, 0x10488adcu, 0x10052c28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10052c18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10052c08u>>(type);
}

bool ForkFourFootActorLustGrass::init_(sead::Heap* /*heap*/) {
    auto* actor = reinterpret_cast<ActorView*>(detail::ptrOf(mActor));
    void* model_list = detail::ptrOf(actor->mModelList);
    if (model_list != nullptr) {
        sead::SafeString* names[4] = {&mNode1Name_s, &mNode2Name_s, &mNode3Name_s, &mNode4Name_s};
        for (s32 i = 0; i < 4; ++i) {
            botw::abi::call<void>(0x0398863cu, mBones[i].mData, model_list, names[i]);
        }
    }
    for (s32 i = 0; i < 4; ++i) {
        mBoneIndices[i] = -1;
    }
    return true;
}

void ForkFourFootActorLustGrass::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    for (s32 i = 0; i < 4; ++i)
        mNodeRadii[i] = static_cast<f32>(static_cast<f64>(static_cast<f32>(*mMinRadius_s)));
    mIsEnded = false;
    mFlags.set(Flag_Changeable);
}

void ForkFourFootActorLustGrass::calc_() {
    detail::writeField<u8>(this, 0xf0, 0u);
    botw::GuestLocal<std::array<be<u32>, 3>> pos{};
    const auto* world_offset = detail::ptrOf(mWorldOffset_s);
    (*pos)[0] = detail::readField<u32>(world_offset, 0x00);
    (*pos)[1] = detail::readField<u32>(world_offset, 0x04);
    (*pos)[2] = detail::readField<u32>(world_offset, 0x08);

    void* actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x03c6fe08u, detail::fieldPtr(actor, 0x1f8), pos.ptr()->data(),
                          pos.ptr()->data());

    actor = detail::ptrOf(mActor);
    if (detail::readPtr(actor, 0x330) == nullptr)
        return;

    botw::GuestLocal<std::array<u8, 0x104>> node_names{};
    botw::abi::call<void>(0x0200c00cu, node_names.ptr()->data(), 16u, 16u, 0x02206c14u);

    botw::GuestLocal<std::array<be<u32>, 2>> pmf{};
    (*pmf)[0] = detail::readGlobal<u32>(0x10052c00u);
    (*pmf)[1] = detail::readGlobal<u32>(0x10052c04u);

    void* node_mgr = detail::readPtr(detail::ptrOf(mActor), 0x394);
    const u32 ok = botw::abi::call<u32>(0x0370f40cu, node_mgr, node_names.ptr()->data(), 6u, 0u, 0u,
                                        pmf.ptr()->data(), 1u);
    if (ok != 0u) {
        const u8 empty_ch = detail::readGlobal<u8>(0x10263a00u);
        u8* base_elem = node_names.ptr()->data();
        s32 count = detail::readField<s32>(base_elem, 0x100);
        for (s32 i = 0; i < count; ++i) {
            void* elem0_str = detail::readPtr(base_elem, 0x00);
            if (detail::readField<u8>(elem0_str, 0) == empty_ch) {
                const u8 flags = detail::readField<u8>(this, 0xf0);
                detail::writeField<u8>(this, 0xf0, static_cast<u8>(flags | 1u));
            } else {
                u8* elem = (static_cast<u32>(i) < 16u) ? (base_elem + static_cast<u32>(i) * 16u)
                                                       : base_elem;
                detail::vcallAt<void>(elem, 0x04, 0x1c);
                void* str = detail::readPtr(elem, 0x00);
                s32 len = 0;
                if (detail::readField<u8>(str, 0) != empty_ch) {
                    while (true) {
                        ++len;
                        if (len > sead::SafeString::kMaxLength)
                            break;
                        if (detail::readField<u8>(str, len) == empty_ch)
                            break;
                    }
                }
                if (len < 0)
                    str = detail::globalPtr<u8>(0x10263a00u);
                const u8 ch = detail::readField<u8>(str, 0);
                const u32 shift = (static_cast<u32>(ch) - 48u) & 0x3fu;
                const u32 bit = (shift < 32u) ? (1u << shift) : 0u;
                const u8 flags = detail::readField<u8>(this, 0xf0);
                detail::writeField<u8>(this, 0xf0, static_cast<u8>(flags | bit));
                count = detail::readField<s32>(base_elem, 0x100);
            }
        }
    }

    botw::abi::call<void>(0x0200bfecu, node_names.ptr()->data(), 16u, 16u, 0x02206c84u, 0u, 0u);
}

void ForkFourFootActorLustGrass::leave_() {}

void ForkFourFootActorLustGrass::loadParams_() {
    getStaticParam(&mMaxRadius_s, "MaxRadius");
    getStaticParam(&mMinRadius_s, "MinRadius");
    getStaticParam(&mNode1Name_s, "Node1Name");
    getStaticParam(&mNode2Name_s, "Node2Name");
    getStaticParam(&mNode3Name_s, "Node3Name");
    getStaticParam(&mNode4Name_s, "Node4Name");
    getStaticParam(&mWorldOffset_s, "WorldOffset");
    getStaticParam(&mRadSpd_s, "RadSpd");
    getAITreeVariable(&mGanonBeastGrudgeMarkMgr_a, "GanonBeastGrudgeMarkMgr");
}

bool ForkFourFootActorLustGrass::hasUpdateForPreDeleteCb() { return true; }

bool ForkFourFootActorLustGrass::updateForPreDelete() {
    botw::abi::call<void>(0x02b85c0cu, detail::fieldPtr(this, 0x48));
    return true;
}

BOTW_EXPORT(0x02206698, &ForkFourFootActorLustGrass::init_);
BOTW_EXPORT(0x02206770, &ForkFourFootActorLustGrass::enter_);
BOTW_EXPORT(0x022067a4, &ForkFourFootActorLustGrass::calc_);
BOTW_EXPORT(0x02206c98, &ForkFourFootActorLustGrass::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0220696c, &ForkFourFootActorLustGrass::leave_);
BOTW_EXPORT(0x02206970, &ForkFourFootActorLustGrass::loadParams_);
BOTW_EXPORT(0x02206d54, &ForkFourFootActorLustGrass::updateForPreDelete);

BOTW_EXPORT(0x02206d7c, &ForkFourFootActorLustGrass::hasUpdateForPreDeleteCb);

} // namespace uking::action
