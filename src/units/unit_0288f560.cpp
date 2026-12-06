#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_02898410(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_1014f29c;

namespace {
struct Triple {
    int first;
    int second;
    int third;
};

struct ListSlotOwner {
    char unknown_0[0xC];
    int* vtable;
    char unknown_10[0x1C];
    Triple list;
    unsigned char flag;
};
} // namespace

extern "C" void* fn_0288f09c(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x3C)) != 0) {
        fn_02898410(self, source);
        Triple* list = &static_cast<ListSlotOwner*>(self)->list;
        static_cast<ListSlotOwner*>(self)->vtable = &data_1014f29c;
        if (list != 0 || (list = (Triple*)fn_0308e578(sizeof(Triple))) != 0) {
            list->first = 0;
            list->second = 0;
            list->third = 0;
        }
        static_cast<ListSlotOwner*>(self)->flag = 0;
    }
    return self;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0288f12c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0288f5b4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0288f5f8(void* p) { return false; }

extern "C" bool fn_0288f600(void* p) { return false; }

extern "C" bool fn_0288f608(void* p) { return true; }

extern "C" bool fn_0288f610(void* p) { return true; }

extern "C" bool fn_0288f61c(void* p) { return false; }

extern "C" bool fn_0288f624(void* p) { return false; }

extern "C" bool fn_0288f62c(void* p) { return true; }

extern "C" int fn_0288f7c8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0288f7d0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0288f7f0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0288f7f8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0288f8f0(void* p) { return false; }

extern "C" bool fn_0288f8f8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d914, data_1048d910, data_1014f254, Pointer,
                            data_1048b1b4, data_1048b1b8, data_1014f244, Pointer, data_10485ed8,
                            data_10486e88, data_1014f234, Pointer, data_10485ed0, data_10486d38,
                            data_1014f224);

extern "C" bool fn_0288f900(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
