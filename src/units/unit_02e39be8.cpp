#include "botw/runtime_tag_query.h"

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_02e389c0(const unsigned* value) { return *value; }

extern "C" void* fn_02e389c8(void* p) { return (char*)p + 516; }

extern "C" void* fn_02e389d0(void* p) { return (char*)p + 548; }

extern "C" unsigned data_104915c4;

extern "C" RuntimeTag data_104915c0;

extern "C" const RuntimeVTable data_10213ee0;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10213ee0; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104915c0;
    if (data_104915c4 == 0) {
        data_104915c4 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_02e389e4(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_037e7300(int);

extern "C" void fn_02e38dfc(int value) { fn_037e7300(value + 1192); }

namespace {
struct InferredObject {
    unsigned char unknown_0[20];
    unsigned int value;
};
} // namespace

extern "C" bool fn_02e399dc(const InferredObject* object) { return object->value != 0; }
