#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025d7af0(void*, const void*);

extern "C" unsigned char data_100cd0e4[];

extern "C" void* fn_024e8664(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(168);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025d7af0(storage, a);
    *(const void**)((char*)storage + 12) = data_100cd0e4;
    *(unsigned*)((char*)storage + 164) = 0;
    return storage;
}

extern "C" int fn_024e88a4(void* object);

extern "C" void fn_024e894c(void* object);

extern "C" void fn_025d9580(void* object, void* other);

extern "C" void fn_024e89fc(void* object, void* other) {
    if (fn_024e88a4(object) != 0) {
        fn_024e894c(object);
        return;
    }
    fn_025d9580(object, other);
}

typedef int s32;

extern "C" void fn_025daecc(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100cd0d0;

namespace {
struct SubobjectOwner {
    char unknown_0[0xA4];
    char member;
};
} // namespace

extern "C" void fn_024e8c78(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_025daecc(object);
    registration.second = &data_10263910;
    registration.first = &data_100cd0d0;
    fn_030e9be0(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_024e8d20(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024e8e94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024e8ea0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024e8eac(void*) { return false; }

extern "C" bool fn_024e8eb4(void*) { return false; }

extern "C" bool fn_024e8ebc(void* p) { return true; }

extern "C" bool fn_024e8ec4(void* p) { return false; }

extern "C" bool fn_024e8ecc(void* p) { return false; }

extern "C" bool fn_024e8ed4(void*) { return true; }

extern "C" void fn_024e8edc(void*) {}

extern "C" int fn_024e9038(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024e9040(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024e9060(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024e9068(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024e9074(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned fn_024e90b0(void* p) { return *(unsigned*)(*(char**)((char*)p + 40) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b3e8, data_1048b3ec, data_100cd068, Pointer,
                            data_1048b3d8, data_1048b3dc, data_100cd058, Pointer, data_10485ed8,
                            data_10486e88, data_100cd048, Pointer, data_10485ed0, data_10486d38,
                            data_100cd038);

extern "C" bool fn_024e90dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
