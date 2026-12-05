#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1016be74[];

extern "C" void* fn_0293f5a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1016be74;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0293f614(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0293f668(void*, void*) { return true; }

extern "C" void fn_0293f69c(void*) {}

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" unsigned char data_1016be50[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0293f6a0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016be50;
    }
    fn_030ea23c(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104f2bc4;

extern "C" float data_104f2bc8;

extern "C" float data_104f2bcc;

extern "C" unsigned data_104f2bd0;

extern "C" const float data_1016be6c;

extern "C" const float data_1016be70;

extern "C" void fn_0293f6e0() {
    data_104f2bc4 = 0;
    data_104f2bc8 = data_1016be6c;
    data_104f2bcc = data_1016be70;
    data_104f2bd0 = 0x8004efu;
}

extern "C" bool fn_0293f720(void*) { return false; }

extern "C" bool fn_0293f728(void*) { return false; }

extern "C" bool fn_0293f730(void* p) { return true; }

extern "C" bool fn_0293f738(void* p) { return false; }

extern "C" bool fn_0293f740(void* p) { return false; }

extern "C" bool fn_0293f748(void*) { return true; }

extern "C" void fn_0293f750(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0293f760(const void* object) {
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

extern "C" void* fn_0293f768(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0293f788(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0293f790(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e0c8, data_1048e0cc, data_1016be1c, Token,
                            data_10485ed8, data_10486e88, data_1016be0c, Token, data_10485ed0,
                            data_10486d38, data_1016bdfc);

extern "C" bool fn_0293f79c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
