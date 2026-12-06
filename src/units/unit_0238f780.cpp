#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_0214042c(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

struct Opaque_0238dd94_Pair {
    unsigned char first[72];
    unsigned char second[4];

    void release() {
        fn_0378da14(second);
        fn_0378da14(first);
    }
};

struct Opaque_0238dd94 {
    unsigned char unknown_00[140];
    unsigned char handle[12];
    Opaque_0238dd94_Pair pair;
};

extern "C" void fn_0238dd94(Opaque_0238dd94* self, unsigned flags) {
    if (self) {
        if (&self->pair) {
            self->pair.release();
        }
        fn_0378da14(self->handle);
        fn_0214042c(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

struct Opaque_0238dfd4 {
    unsigned char unknown_00[140];
    unsigned char handle[104];
    unsigned char flag_a;
    unsigned char flag_b;
    unsigned char unknown_f6[34];
    unsigned char payload[12];
    unsigned char ready;
};
extern "C" void fn_0378da14(void* handle);

extern "C" void fn_02140484(void* object);

extern "C" void fn_0238de14(void* object, void* payload);

extern "C" void fn_0238dfd4(Opaque_0238dfd4* self) {
    fn_02140484(self);
    fn_0378da14(self->handle);
    self->flag_a = 0;
    self->flag_b = 0;
    self->ready = 1;
    fn_0238de14(self, self->payload);
}

extern "C" int fn_0238e744(void* object) {
    char* field = *(char**)object + 1079;
    unsigned char flag = *field;
    return flag != 0;
}

extern "C" void fn_021405e0(void*);

extern "C" void fn_0379884c(void*, void*);

namespace {
struct OwnerEntryContext {
    void* owner;
    char unknown_4[0x98 - 4];
    char entry[0x5C];
    unsigned char flag_f4;
};
} // namespace

extern "C" void fn_0238f574(void* object) {
    OwnerEntryContext* self = static_cast<OwnerEntryContext*>(object);
    if (self->flag_f4 != 0) {
        fn_0379884c(self->owner, self->entry);
    }
    fn_021405e0(self);
}

extern "C" unsigned char data_100969dc[];

extern "C" unsigned char data_100969fc[];

extern "C" unsigned char data_100969ec[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021405e4(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_0238f5bc(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_021405e4(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100969dc;
            fn_030e9aa8(self, (char*)self + 124, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100969fc;
        }
        fn_030e9b44(self, (char*)self + 132, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100969dc;
        key.string = (const char*)data_100969ec;
    }
    fn_030e9be0(self, (char*)self + 136, &key);
}

extern "C" bool fn_0238f9a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0238f9b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0238f9c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0238f9cc(void* p) { return false; }

extern "C" bool fn_0238f9d4(void* p) { return false; }

extern "C" bool fn_0238f9dc(void* p) { return true; }

extern "C" bool fn_0238f9e4(void* p) { return false; }

extern "C" bool fn_0238f9ec(void* p) { return false; }

extern "C" bool fn_0238f9f4(void* p) { return true; }

extern "C" void* fn_0238fa00(void*, void*) { return 0; }

extern "C" int fn_0238fa08(const void*) { return 0; }

extern "C" bool fn_0238fa10(void* p) { return true; }

extern "C" void* fn_0238fa18(const void*) { return 0; }

extern "C" bool fn_0238fa20(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0238fa34(void*) {}

extern "C" void* fn_0238fa38(const void*, unsigned int) { return 0; }

extern "C" bool fn_0238fa40(void*, const void*) { return true; }

extern "C" unsigned fn_0238fa48(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" unsigned fn_0238fa54(void* p) { return *(unsigned*)(*(char**)((char*)p + 28) + 0); }
