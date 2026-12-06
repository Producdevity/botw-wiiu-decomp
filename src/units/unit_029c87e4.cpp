#include "botw/ghs_intrinsics.h"

extern "C" void fn_029c91a4(void*);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_1017e0a8;

namespace {
struct SubobjectOwner {
    char unknown_0[0x20];
    char member_20[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029c86a0(void* object) {
    Pair pair;
    fn_029c91a4(object);
    pair.second = &data_10263910;
    pair.first = &data_1017e0a8;
    fn_030ff7a8(object, static_cast<SubobjectOwner*>(object)->member_20, &pair);
}

extern "C" void fn_029c8700(void* context);

extern "C" void fn_029c9218(void* context);

extern "C" void fn_029c875c(void* context) {
    __schedule_barrier();
    fn_029c8700(context);
    fn_029c9218(context);
}

extern "C" void fn_029c8794(void* context);

extern "C" void fn_029c9280(void* context);

extern "C" void fn_029c87b0(void* context) {
    __schedule_barrier();
    fn_029c8794(context);
    fn_029c9280(context);
}

extern "C" unsigned data_104f8474;

extern "C" float data_104f8478;

extern "C" float data_104f847c;

extern "C" unsigned data_104f8480;

extern "C" const float data_1017e0b8;

extern "C" const float data_1017e0bc;

extern "C" void fn_029c87e4() {
    data_104f8474 = 0;
    data_104f8478 = data_1017e0b8;
    data_104f847c = data_1017e0bc;
    data_104f8480 = 0x8004efu;
}

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_029c8824() { return data_10549fec; }

extern "C" void* fn_029c8830() { return data_10549fec; }

extern "C" bool fn_029c883c(void* p) { return false; }

extern "C" bool fn_029c8844(void* p) { return false; }

extern "C" bool fn_029c8850(void* p) { return true; }
