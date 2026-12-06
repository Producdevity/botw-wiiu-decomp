#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"

typedef int s32;

typedef float f32;

extern "C" void fn_0210da9c(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_10022620;

extern "C" s32 data_10022624;

extern "C" void fn_021081b8(void* object) {
    fn_0210da9c(object);
    fn_037946f0(object, (s32)&data_10022624, 1, 0, 0, data_10022620);
}

extern "C" void fn_0210daa4(void* object);

extern "C" void fn_02108208(void* object);

extern "C" void fn_0210826c(void* object) {
    __schedule_barrier();
    fn_0210daa4(object);
    fn_02108208(object);
}

extern "C" void fn_020f464c(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10022628;

namespace {
struct MemberPairBinder {
    char unknown_0[0x78];
    char member_78[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_021082a0(void* object) {
    Pair pair;

    fn_020f464c(object);
    pair.second = &data_10263910;
    pair.first = &data_10022628;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_78, &pair.first);
}

namespace {
struct InferredInner {
    float value;
};

struct InferredObject {
    unsigned char unknown_0[120];
    InferredInner* inner;
};
} // namespace

extern "C" float fn_02108eb0(const InferredObject* object) { return object->inner->value; }

extern "C" bool fn_0210914c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02109158(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02109164(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02109170(void* p) { return false; }

extern "C" bool fn_02109178(void* p) { return false; }

extern "C" bool fn_02109180(void* p) { return true; }

extern "C" bool fn_02109188(void* p) { return false; }

extern "C" bool fn_02109190(void* p) { return false; }

extern "C" bool fn_02109198(void* p) { return true; }

extern "C" void* fn_021091a4(void*, void*) { return 0; }

extern "C" int fn_021091ac(const void*) { return 0; }

extern "C" bool fn_021091b4(void* p) { return true; }

extern "C" void* fn_021091bc(const void*) { return 0; }

extern "C" bool fn_021091c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021091d8(void*) {}

extern "C" void* fn_021091dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021091e4(void*, const void*) { return true; }

extern "C" float fn_021091ec(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }
