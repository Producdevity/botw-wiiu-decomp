// Home transform of a dungeon part that moves. Verified against Wii U v208.
#pragma once

#include "Game/Actor/actorHelpers.h"

namespace uking::action {

/// Position and up direction that a dungeon part has in the placement data.
class DungeonHome {
  public:
    explicit DungeonHome(const ksys::act::Actor* actor) {
        constexpr u32 kCopyMtx = 0x03c6fe5cu;
        constexpr s32 kHomeMtx = 0x22c;
        const auto* home = detail::fieldPtr<const actor::Mtx34>(actor, kHomeMtx);
        *mPosition = actor::getTranslation(*home);
        botw::abi::call<void>(kCopyMtx, home, mMtx.ptr());
        mUp.x = (*mMtx)[0][1];
        mUp.y = (*mMtx)[1][1];
        mUp.z = (*mMtx)[2][1];
    }

    const sead::Vector3f& getPosition() { return *mPosition; }
    const sead::Vector3f& getUp() const { return mUp; }

    /// Position at a distance along the up direction.
    sead::Vector3f getPosition(f32 distance) {
        return {mPosition->x + mUp.x * distance, mPosition->y + mUp.y * distance,
                mPosition->z + mUp.z * distance};
    }

    /// Current position in a dungeon that has been moved as a whole.
    sead::Vector3f getMovedPosition(void* dungeon, void* part, u32 part_id) {
        constexpr u32 kGetPartMtx = 0x034d3e40u;
        constexpr u32 kMultiplyMtx = 0x03c6fe90u;
        const auto* part_mtx = botw::abi::call<const void*>(kGetPartMtx, dungeon, part, part_id);
        botw::GuestLocal<actor::Mtx34> moved;
        botw::abi::call<void>(kMultiplyMtx, part_mtx, mMtx.ptr(), moved.ptr());
        return actor::getTranslation(*moved);
    }

  private:
    botw::GuestLocal<sead::Vector3f> mPosition;
    botw::GuestLocal<actor::Mtx34> mMtx;
    sead::Vector3f mUp;
};

/// System that holds the transform of the dungeon, or null outside of dungeons.
inline void* getDungeonTransform() {
    constexpr u32 kSystemGroupMgr = 0x1047c3d8u;
    constexpr s32 kDungeonTransform = 0xf0;
    return detail::readPtr(detail::readGlobalPtr(kSystemGroupMgr), kDungeonTransform);
}

} // namespace uking::action
