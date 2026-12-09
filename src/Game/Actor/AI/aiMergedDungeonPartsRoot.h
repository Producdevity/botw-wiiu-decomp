// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MergedDungeonPartsRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const sead::Vector3f> mTransFieldBodyGroup00_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup00_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup01_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup01_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup02_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup02_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup03_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup03_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup04_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup04_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup05_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup05_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup06_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup06_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup07_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup07_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup08_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup08_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup09_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup09_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup10_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup10_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup11_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup11_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup12_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup12_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup13_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup13_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup14_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup14_m{};
    gptr<const sead::Vector3f> mTransFieldBodyGroup15_m{};
    gptr<const sead::Vector3f> mRotateFieldBodyGroup15_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup00_m, 0x20);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup00_m, 0x24);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup01_m, 0x28);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup01_m, 0x2c);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup02_m, 0x30);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup02_m, 0x34);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup03_m, 0x38);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup03_m, 0x3c);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup04_m, 0x40);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup04_m, 0x44);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup05_m, 0x48);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup05_m, 0x4c);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup06_m, 0x50);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup06_m, 0x54);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup07_m, 0x58);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup07_m, 0x5c);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup08_m, 0x60);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup08_m, 0x64);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup09_m, 0x68);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup09_m, 0x6c);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup10_m, 0x70);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup10_m, 0x74);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup11_m, 0x78);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup11_m, 0x7c);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup12_m, 0x80);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup12_m, 0x84);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup13_m, 0x88);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup13_m, 0x8c);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup14_m, 0x90);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup14_m, 0x94);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mTransFieldBodyGroup15_m, 0x98);
        BOTW_CHECK_OFFSET(MergedDungeonPartsRoot, mRotateFieldBodyGroup15_m, 0x9c);
    }
};
BOTW_CHECK_SIZE(MergedDungeonPartsRoot, 0xa0);

} // namespace uking::ai
