#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02851ab8(void*, const void*);

extern "C" unsigned char data_10145dd0[];

extern "C" void* fn_0284f174(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_02851ab8(storage, arg);
    *(const void**)((char*)storage + 12) = data_10145dd0;
    return storage;
}

extern "C" void fn_02851b44(void* object, unsigned flags);

extern "C" void fn_0284f1d8(void* object, unsigned flags) {
    teardown::destroy<fn_02851b44, 0, 0>(object, flags);
}

extern "C" bool fn_0284f334(void*) { return false; }

extern "C" bool fn_0284f33c(void*) { return false; }

extern "C" bool fn_0284f344(void* p) { return true; }

extern "C" bool fn_0284f34c(void* p) { return false; }

extern "C" bool fn_0284f354(void* p) { return false; }

extern "C" bool fn_0284f35c(void*) { return true; }

extern "C" void fn_0284f364(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0284f374(const void* object) {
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

extern "C" void* fn_0284f37c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0284f39c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0284f3a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d670, data_1048d674, data_10145db8, Pointer,
                            data_1048b250, data_1048b24c, data_10145da8, Pointer, data_1048b248,
                            data_1048b244, data_10145d98, Token, data_10485ed8, data_10486e88,
                            data_10145d88, Token, data_10485ed0, data_10486d38, data_10145d78);

extern "C" bool fn_0284f478(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
