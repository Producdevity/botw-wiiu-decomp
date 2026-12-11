// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys {

class VideoRecorder {
  public:
    static constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
    static constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
    static constexpr u32 kSubmitVideoPath = 0x03ae0b18u;
    static constexpr u32 kVideoMgrInstance = 0x1047ec48u;

    void recordFrame(const char* suffix);

    BOTW_PAD(0x00, 0x1c);
    sead::SafeString mBaseName;
};
BOTW_CHECK_OFFSET(VideoRecorder, mBaseName, 0x1c);

void VideoRecorder::recordFrame(const char* suffix) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::FixedSafeString<256>> path(sead::SafeString::NoInitTag{});
    path->mStringTop = path->mBuffer;
    path->mVtable = gptr<const void>::from_raw(0x10263950u);
    path->mBufferSize = 256;
    botw::abi::call<void>(kBufferedSafeStringInit, path.ptr());
    path->mBuffer[0] = static_cast<char>(*botw::guest_to_host<const u8>(0x10263a00u));
    path->mVtable = gptr<const void>::from_raw(0x102fc588u);

    mBaseName.callAssureTermination();
    botw::abi::call<s32>(kBufferedSafeStringFormat, path.ptr(),
                         botw::guest_to_host<const char>(0x102fc738u), mBaseName.mStringTop.get(),
                         suffix);

    void* mgr = botw::guest_to_host<gptr<void>>(kVideoMgrInstance)->get();
    botw::abi::call<void>(kSubmitVideoPath, mgr, 1, 1, path.ptr(), 0);
#else
    (void)suffix;
#endif
}

BOTW_EXPORT(0x0361eae4, &VideoRecorder::recordFrame);

} // namespace ksys
