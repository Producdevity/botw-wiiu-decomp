#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_024e4d44(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100cc734[];

extern "C" void* fn_024e4d84(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100cc734;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024e4df0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_024e5028(void*) {}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_100cc720[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_024e502c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cc720;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104cc6f0;

extern "C" float data_104cc6f4;

extern "C" float data_104cc6f8;

extern "C" unsigned data_104cc6fc;

extern "C" const float data_100cc72c;

extern "C" const float data_100cc730;

extern "C" void fn_024e506c() {
    data_104cc6f0 = 0;
    data_104cc6f4 = data_100cc72c;
    data_104cc6f8 = data_100cc730;
    data_104cc6fc = 0x8004efu;
}

extern "C" bool fn_024e50ac(void*) { return false; }

extern "C" bool fn_024e50b4(void*) { return false; }

extern "C" bool fn_024e50bc(void* p) { return true; }

extern "C" bool fn_024e50c4(void*, void*) { return true; }

extern "C" bool fn_024e50cc(void* p) { return false; }

extern "C" bool fn_024e50d4(void* p) { return false; }

extern "C" bool fn_024e50dc(void*) { return true; }

extern "C" void fn_024e50e4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024e50f4(const void* object) {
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

extern "C" void* fn_024e50fc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024e511c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024e5124(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b3a0, data_1048b3a4, data_100cc6fc, Token,
                            data_10485ed8, data_10486e88, data_100cc6ec, Token, data_10485ed0,
                            data_10486d38, data_100cc6dc);

extern "C" bool fn_024e5130(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
