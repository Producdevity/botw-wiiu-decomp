#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_027b8364(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037988ac(void*, void*);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

extern "C" s32 data_1012d120;

namespace {
struct OwnerVtableContext {
    void* owner;
    char unknown_4[8];
    s32* vtable;
    char unknown_10[0x198];
    char member[1];
};
} // namespace

extern "C" void fn_0278ba5c(void* object, s32 flags) {
    if (object != 0) {
        void* member = static_cast<OwnerVtableContext*>(object)->member;
        static_cast<OwnerVtableContext*>(object)->vtable = &data_1012d120;
        fn_037988ac(static_cast<OwnerVtableContext*>(object)->owner, member);
        if (member != 0) {
            fn_039883bc((DualInterfaceObject*)((char*)member + 0x18), 2U);
        }
        fn_027b8364(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_0278c5b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0278c5bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0278c5c8(void* p) { return false; }

extern "C" bool fn_0278c5d0(void* p) { return true; }

extern "C" bool fn_0278c5d8(void* p) { return false; }

extern "C" bool fn_0278c5e0(void* p) { return true; }

extern "C" int fn_0278c5f4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0278c5fc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0278c61c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0278c624(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0278c630(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cdfc, data_1048ce00, data_1012d094, Pointer,
                            data_1048b4f8, data_1048b4fc, data_1012d054, Pointer, data_10485ed8,
                            data_10486e88, data_1012d044, Pointer, data_10485ed0, data_10486d38,
                            data_1012d034);

extern "C" bool fn_0278c638(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
