#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0254da84(void*, const void*);

extern "C" unsigned char data_100dcbc8[];

extern "C" void* fn_0254ea34(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(76);
        if (!storage)
            return storage;
    }
    fn_0254da84(storage, arg);
    *(const void**)((char*)storage + 12) = data_100dcbc8;
    return storage;
}

extern "C" bool fn_0254ea98(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_0254eaa4(void*) { return false; }

extern "C" bool fn_0254eaac(void*) { return false; }

extern "C" bool fn_0254eab4(void* p) { return true; }

extern "C" bool fn_0254eabc(void*, void*) { return true; }

extern "C" bool fn_0254eac4(void* p) { return false; }

extern "C" bool fn_0254eacc(void* p) { return false; }

extern "C" bool fn_0254ead4(void*) { return true; }

extern "C" void fn_0254eadc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0254eaec(const void* object) {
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

extern "C" void* fn_0254eaf4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0254eb14(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0254eb1c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b8b0, data_1048b8b4, data_100dcb9c, Pointer,
                            data_1048b8ac, data_1048b8a8, data_100dcb8c, Pointer, data_10485ed8,
                            data_10486e88, data_100dcb54, Pointer, data_10485ed0, data_10486d38,
                            data_100dcb44);

extern "C" bool fn_0254eb98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned char data_100dcbb8[];

extern "C" void* fn_0254ee50() { return data_100dcbb8; }

extern "C" unsigned char data_100dcbac[];

extern "C" void* fn_0254ee5c() { return data_100dcbac; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0254ef38(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0254ef8c(void* p) { return true; }

extern "C" bool fn_0254f1a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0254f1b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0254f1c0(void* p) { return false; }

extern "C" bool fn_0254f1c8(void* p) { return false; }

extern "C" bool fn_0254f1d0(void* p) { return true; }

extern "C" bool fn_0254f1d8(void* p) { return false; }

extern "C" bool fn_0254f1e0(void* p) { return false; }

extern "C" bool fn_0254f1e8(void* p) { return true; }

extern "C" int fn_0254f200(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0254f208(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0254f228(void*, const void*) { return false; }

extern "C" void fn_0254f230(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
