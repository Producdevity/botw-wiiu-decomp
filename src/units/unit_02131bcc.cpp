#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021318e8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

extern "C" void fn_02181538(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10028f5c;

namespace {
struct MemberPairBinder {
    char unknown_0[0x20];
    char member_20[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02131b78(void* object) {
    Pair pair;

    fn_02181538(object);
    pair.second = &data_10263910;
    pair.first = &data_10028f5c;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_20, &pair.first);
}

extern "C" unsigned data_104a0e48;

extern "C" float data_104a0e4c;

extern "C" float data_104a0e50;

extern "C" unsigned data_104a0e54;

extern "C" const float data_10028f70;

extern "C" const float data_10028f74;

extern "C" void fn_02131bcc() {
    data_104a0e48 = 0;
    data_104a0e4c = data_10028f70;
    data_104a0e50 = data_10028f74;
    data_104a0e54 = 0x8004efu;
}

extern "C" bool fn_02131c0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02131c18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02131c24(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02131c30(void* p) { return false; }

extern "C" bool fn_02131c38(void* p) { return false; }

extern "C" bool fn_02131c40(void* p) { return true; }

extern "C" bool fn_02131c48(void* p) { return false; }

extern "C" bool fn_02131c50(void* p) { return false; }

extern "C" bool fn_02131c58(void* p) { return true; }

extern "C" void* fn_02131c64(void*, void*) { return 0; }

extern "C" int fn_02131c6c(const void*) { return 0; }

extern "C" bool fn_02131c74(void* p) { return true; }

extern "C" void* fn_02131c7c(const void*) { return 0; }

extern "C" bool fn_02131c84(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02131c98(void*) {}

extern "C" void* fn_02131c9c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02131ca4(void*, const void*) { return true; }
