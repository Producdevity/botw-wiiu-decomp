#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0289d338(void*, const void*);

extern "C" unsigned char data_1015f67c[];

extern "C" void* fn_02900a2c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(112);
        if (!storage)
            return storage;
    }
    fn_0289d338(storage, arg);
    *(const void**)((char*)storage + 12) = data_1015f67c;
    return storage;
}

extern "C" void fn_0289d3e0(void* object, unsigned flags);

extern "C" void fn_02900a90(void* object, unsigned flags) {
    teardown::destroy<fn_0289d3e0, 0, 0>(object, flags);
}

extern "C" unsigned data_104f0164;

extern "C" float data_104f0168;

extern "C" float data_104f016c;

extern "C" unsigned data_104f0170;

extern "C" const float data_1015f674;

extern "C" const float data_1015f678;

extern "C" void fn_02900c04() {
    data_104f0164 = 0;
    data_104f0168 = data_1015f674;
    data_104f016c = data_1015f678;
    data_104f0170 = 0x8004efu;
}

extern "C" bool fn_02900c44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02900c50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02900c5c(void*) { return false; }

extern "C" bool fn_02900c64(void*) { return false; }

extern "C" bool fn_02900c6c(void* p) { return true; }

extern "C" bool fn_02900c74(void* p) { return false; }

extern "C" bool fn_02900c7c(void* p) { return false; }

extern "C" bool fn_02900c84(void*) { return true; }

extern "C" void fn_02900c8c(void*) {}

extern "C" int fn_02900c9c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02900ca4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02900cc4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02900ccc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02900cd8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_02900d14(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_02900d1c(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048dcb4, data_1048dcb8, data_1015f664, Pointer,
                            data_1048c65c, data_1048c660, data_1015f654, Pointer, data_1048b288,
                            data_1048b284, data_1015f644, Token, data_10485ed8, data_10486e88,
                            data_1015f634, Token, data_10485ed0, data_10486d38, data_1015f624);

extern "C" bool fn_02900d54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
