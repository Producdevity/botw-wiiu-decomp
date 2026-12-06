#include "botw/pointer_array_accessors.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_024f0460(void*);

extern "C" int fn_025d7ca0(void*, void*);

extern "C" s32 fn_024f062c(void* object, void* value) {
    if (fn_025d7ca0(object, value) == 0) {
        return 0;
    }
    fn_024f0460(object);
    return 1;
}

extern "C" unsigned char data_100ce244[];

extern "C" unsigned char data_100ce258[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025daecc(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_024f0a28(void* self) {
    SafeString key;
    if (true) {
        fn_025daecc(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ce244;
        fn_030e9be0(self, (char*)self + 164, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ce258;
    }
    fn_030e9aa8(self, (char*)self + 168, &key);
}

extern "C" bool fn_024f0af8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024f0b60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024f0b6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024f0b78(void* p) { return false; }

extern "C" bool fn_024f0b80(void* p) { return false; }

extern "C" bool fn_024f0b88(void* p) { return true; }

extern "C" bool fn_024f0b90(void* p) { return false; }

extern "C" bool fn_024f0b98(void* p) { return false; }

extern "C" bool fn_024f0ba0(void* p) { return true; }

extern "C" int fn_024f0d04(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024f0d0c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024f0d2c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024f0d34(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024f0d40(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned fn_024f0d7c(void* p) { return *(unsigned*)(*(char**)((char*)p + 40) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b434, data_1048b430, data_100ce1dc, Pointer,
                            data_1048b3d8, data_1048b3dc, data_100ce1cc, Pointer, data_10485ed8,
                            data_10486e88, data_100ce1bc, Pointer, data_10485ed0, data_10486d38,
                            data_100ce1ac);

extern "C" bool fn_024f0da8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
