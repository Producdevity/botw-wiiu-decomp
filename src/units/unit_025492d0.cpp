#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025479d4(void*, const void*);

extern "C" unsigned char data_100dbc28[];

extern "C" void* fn_02548ff8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(148);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025479d4(storage, a);
    *(const void**)((char*)storage + 12) = data_100dbc28;
    *(unsigned*)((char*)storage + 140) = 0;
    *(unsigned*)((char*)storage + 144) = 0;
    return storage;
}

extern "C" void fn_02547afc(void* object, unsigned flags);

extern "C" void fn_02549068(void* object, unsigned flags) {
    teardown::destroy<fn_02547afc, 0, 0>(object, flags);
}

extern "C" void fn_025492b0(void* p, unsigned* q) {
    const unsigned* s = *(const unsigned**)((char*)p + 144);
    q[0] = s[0];
    q[1] = s[1];
    q[2] = s[2];
}

extern "C" unsigned data_104d027c;

extern "C" float data_104d0280;

extern "C" float data_104d0284;

extern "C" unsigned data_104d0288;

extern "C" const float data_100dbc20;

extern "C" const float data_100dbc24;

extern "C" void fn_025492d0() {
    data_104d027c = 0;
    data_104d0280 = data_100dbc20;
    data_104d0284 = data_100dbc24;
    data_104d0288 = 0x8004efu;
}

extern "C" bool fn_02549310(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02549354(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02549360(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0254936c(void*) { return false; }

extern "C" bool fn_02549374(void*) { return false; }

extern "C" bool fn_0254937c(void* p) { return true; }

extern "C" bool fn_02549384(void* p) { return false; }

extern "C" bool fn_0254938c(void* p) { return false; }

extern "C" bool fn_02549394(void*) { return true; }

extern "C" void fn_0254939c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0254953c(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02549544(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02549564(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0254956c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b868, data_1048b86c, data_100dbbec, Pointer,
                            data_1048b85c, data_1048b858, data_100dbbdc, Pointer, data_10485ed8,
                            data_10486e88, data_100dbbcc, Pointer, data_10485ed0, data_10486d38,
                            data_100dbbbc);

extern "C" bool fn_02549578(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
