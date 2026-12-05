extern "C" unsigned fn_0429411c(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_042941a0(void* p) { *(int*)((char*)p + 0) = 7; }

extern "C" unsigned fn_04294234(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_04299fa8(void* p, const void* q) {
    *(unsigned*)((char*)p + 0) = *(const unsigned*)((const char*)q + 0);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_04299fb4(unsigned* context, unsigned value1) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = value1;
    }
    return context;
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0429a06c(const unsigned* value) { return *value; }

extern "C" unsigned* fn_0429a090(unsigned* context, unsigned value1) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = value1;
    }
    return context;
}

extern "C" void fn_0429a0d4(void* p, const void* q) {
    *(unsigned*)((char*)p + 0) = *(const unsigned*)((const char*)q + 0);
}

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" bool fn_0429a0e0(const InferredObject* object) { return object->value != 0; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0429c6cc(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0429c6d4(const unsigned* value) { return *value; }

extern "C" long long fn_042a12dc(void* object) { return *(long long*)object; }

extern "C" void fn_042a12e8(void* object, int value, int index, int count) {
    *(int*)((char*)object + 8) = index;
    *(int*)((char*)object + 12) = count;
}

extern "C" void fn_042a12f4(void* object, int value, int index, int count) {
    *(int*)object = index;
    *(int*)((char*)object + 4) = count;
}

extern "C" long long fn_042a1300(void* object) { return *(long long*)((char*)object + 8); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_042a130c(const unsigned* value) { return *value; }
