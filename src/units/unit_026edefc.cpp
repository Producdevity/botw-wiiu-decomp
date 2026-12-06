#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026ed768(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026ed7bc(void* p) { return true; }

extern "C" unsigned char data_10118870[];

extern "C" unsigned char data_10118884[];

extern "C" unsigned char data_10118860[];

extern "C" unsigned char data_1011889c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_030ea0cc(void*, void*, void*);

struct KorokPotRootAI {
    unsigned char unknown_0[32];
    void* param0;
    void* param1;
    void* param2;
    void* param3;
};

extern "C" void fn_026ede48(KorokPotRootAI* self) {
    SafeString key;
    const void* vtable = &data_10263910;
    key.vtable = vtable;
    key.string = (const char*)data_10118870;
    if (true) {
        fn_030e9be0(self, &self->param0, &key);
        key.vtable = vtable;
        key.string = (const char*)data_10118884;
    }
    if (true) {
        fn_030e9be0(self, &self->param1, &key);
        key.vtable = vtable;
        key.string = (const char*)data_10118860;
    }
    if (true) {
        fn_030ea03c(self, &self->param2, &key);
        key.vtable = vtable;
        key.string = (const char*)data_1011889c;
    }
    fn_030ea0cc(self, &self->param3, &key);
}

extern "C" bool fn_026ee134(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026ee140(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026ee14c(void* p) { return false; }

extern "C" bool fn_026ee154(void* p) { return false; }

extern "C" bool fn_026ee15c(void* p) { return true; }

extern "C" bool fn_026ee164(void* p) { return false; }

extern "C" bool fn_026ee16c(void* p) { return false; }

extern "C" bool fn_026ee174(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026ee18c(const void* object) {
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

extern "C" void* fn_026ee194(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026ee1b4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026ee1bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c804, data_1048c808, data_1011883c, Token,
                            data_10485ed8, data_10486e88, data_1011882c, Token, data_10485ed0,
                            data_10486d38, data_1011881c);

extern "C" bool fn_026ee1c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
