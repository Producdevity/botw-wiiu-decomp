// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/globals.h"

namespace ksys::phys {

enum MotionType : u32 {
    MotionType_Dynamic = 0,
    MotionType_Fixed = 1,
    MotionType_Keyframed = 2,
};

inline u32 getMotionType(const void* body) { return botw::abi::call<u32>(0x0348609cu, body); }

struct ContactPoint {
    static constexpr u8 kFlag_Disabled = 0x01;

    BOTW_PAD(0x00, 0x04);
    gptr<void> mBody;
    BOTW_PAD(0x08, 0x3c);
    u8 mFlags;
};
BOTW_CHECK_OFFSET(ContactPoint, mBody, 0x04);
BOTW_CHECK_OFFSET(ContactPoint, mFlags, 0x44);

class ContactPointInfo {
  public:
    /// Walks over the points that are not disabled.
    struct Iterator {
        gptr<gptr<ContactPoint>> mPoint;
        gptr<gptr<ContactPoint>> mPoints;
        gptr<gptr<ContactPoint>> mPointsEnd;
        gptr<gptr<ContactPoint>> mPointsStart;
        gptr<const void> mVtable;

        bool isAtEnd() const { return mPoint == mPointsEnd; }
        const ContactPoint& operator*() const { return **mPoint; }

        Iterator& operator++() {
            do {
                mPoint = &mPoint[1];
            } while (!isAtEnd() && ((*mPoint)->mFlags & ContactPoint::kFlag_Disabled) != 0);
            return *this;
        }
    };
    BOTW_CHECK_SIZE(Iterator, 0x14);

    bool isEmpty() const {
        if (mNumContactPoints == 0)
            return true;
        botw::GuestLocal<Iterator> it;
        getBegin(it.ptr());
        return it->isAtEnd();
    }

    void getBegin(Iterator* it) const {
        botw::abi::call<void>(0x034cefacu, it, &mPointBuffer, static_cast<u32>(mNumContactPoints));
    }

    void getEnd(Iterator* it) const {
        botw::abi::call<void>(0x034cf0b4u, it, &mPointBuffer, static_cast<u32>(mNumContactPoints),
                              1);
    }

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ContactPointInfo, mNumContactPoints, 0x08);
        BOTW_CHECK_OFFSET(ContactPointInfo, mPointBuffer, 0x34);
    }

    BOTW_PAD(0x00, 0x08);
    be<u32> mNumContactPoints;
    BOTW_PAD(0x0c, 0x28);
    be<u32> mPointBuffer;
};

} // namespace ksys::phys
