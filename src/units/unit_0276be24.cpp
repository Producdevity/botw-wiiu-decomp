#include "botw/virtual_child_forwarding.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0276a778(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" int fn_0276a984(void*);

extern "C" void fn_0276ab60(void*);

extern "C" void fn_030ea2e0(void*);

extern "C" void fn_0276ac54(void* object) {
    if (fn_0276a984(object) != 0) {
        fn_030ea2e0(object);
    }
    fn_0276ab60(object);
}

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_0276a7b4(void*);

extern "C" int fn_0276ad94(void*);

extern "C" u8 fn_0276af10(void* object) {
    s32 result = 0;
    if ((fn_0276a7b4(object) != 0) && (fn_0276ad94(object) != 0)) {
        result = 1;
    }
    return result;
}

extern "C" int fn_0276af68(void*);

extern "C" u8 fn_0276b060(void* object) {
    s32 result = 0;
    if ((fn_0276af68(object) != 0) && (fn_0276ad94(object) != 0)) {
        result = 1;
    }
    return result;
}

extern "C" const float data_1012933c;

extern "C" bool fn_0276b470(void* p) { return !(*(float*)((char*)p + 68) > data_1012933c); }

extern "C" bool fn_0276c04c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0276c090(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0276c204(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0276c210(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0276c21c(void* p) { return false; }

extern "C" bool fn_0276c224(void* p) { return false; }

extern "C" bool fn_0276c22c(void* p) { return true; }

extern "C" bool fn_0276c234(void* p) { return true; }

extern "C" bool fn_0276c23c(void* p) { return false; }

extern "C" bool fn_0276c244(void* p) { return false; }

extern "C" bool fn_0276c24c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0276c540(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0276c548(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0276c568(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0276c570(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ccc8, data_1048ccc4, data_10129288, Token,
                            data_10485ed8, data_10486e88, data_10129250, Token, data_10485ed0,
                            data_10486d38, data_10129240);

extern "C" bool fn_0276c57c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
