#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02d0559c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02d055f0(void*, void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101df350[];

extern "C" void* fn_02d055f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101df350;
    return storage;
}

extern "C" void fn_02d0565c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02d056b0(void*, void*) { return true; }

extern "C" void fn_02d056c0(void*) {}

extern "C" bool fn_02d056c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02d056d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02d056e0(void*) { return false; }

extern "C" bool fn_02d056e8(void*) { return false; }

extern "C" bool fn_02d056f0(void* p) { return true; }

extern "C" bool fn_02d056f8(void* p) { return false; }

extern "C" bool fn_02d05700(void* p) { return false; }

extern "C" bool fn_02d05708(void*) { return true; }

extern "C" void fn_02d05710(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02d05720(const void* object) {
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

extern "C" void* fn_02d05728(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02d05748(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02d05750(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490200, data_104911a8, data_101df340, Token,
                            data_10485ed8, data_10486e88, data_101df330, Token, data_10485ed0,
                            data_10486d38, data_101df320);

extern "C" bool fn_02d0575c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned char data_101df568[];

extern "C" void* fn_02d05818(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101df568;
    *(unsigned char*)((char*)storage + 32) = 0;
    *(unsigned char*)((char*)storage + 33) = 0;
    return storage;
}

extern "C" bool fn_02d06108(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02d06114(void*) { return false; }

extern "C" bool fn_02d0611c(void*) { return false; }

extern "C" bool fn_02d06124(void* p) { return true; }

extern "C" bool fn_02d0612c(void* p) { return false; }

extern "C" bool fn_02d06134(void* p) { return false; }

extern "C" bool fn_02d0613c(void*) { return true; }

extern "C" void fn_02d06144(void*) {}

extern "C" int fn_02d06154(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_02d0615c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02d0617c(void*, const void*) { return false; }

extern "C" void fn_02d06184(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
