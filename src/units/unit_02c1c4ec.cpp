extern "C" void* fn_02c1962c(void* context);

extern "C" void* fn_02c13674(void* context, int index);

extern "C" void* fn_02c1974c(void* context, int index) {
    void* component = fn_02c1962c(context);
    if (component)
        return fn_02c13674(component, index);
    return component;
}

extern "C" int fn_02c13344(void* context);

extern "C" int fn_02c197d4(void* context) {
    void* component = fn_02c1962c(context);
    if (component)
        return fn_02c13344(component);
    return 0;
}

extern "C" void* fn_02c198d8(void* context) {
    void* component = fn_02c1962c(context);
    if (component)
        return *reinterpret_cast<void**>(static_cast<char*>(component) + 56);
    return component;
}

extern "C" void* fn_02c1363c(void* context, int index);

extern "C" void* fn_02c19904(void* context, int index) {
    void* component = fn_02c1962c(context);
    if (component)
        return fn_02c1363c(component, index);
    return component;
}

extern "C" int fn_02c13328(void* context);

extern "C" int fn_02c1998c(void* context) {
    void* component = fn_02c1962c(context);
    if (component)
        return fn_02c13328(component);
    return 0;
}

extern "C" void* fn_02c199c0(void* context) {
    void* component = fn_02c1962c(context);
    if (component)
        return *reinterpret_cast<void**>(static_cast<char*>(component) + 32);
    return component;
}

extern "C" bool fn_03485c18(const void*);

extern "C" void fn_03485f68(void*);

extern "C" unsigned int fn_03486c10(const void*);

extern "C" void fn_02c19bfc(void* object) {
    if (object != 0 && (fn_03485c18(object) != 0 || fn_03486c10(object) != 0)) {
        fn_03485f68(object);
    }
}

extern "C" void fn_03485e4c(void*);

struct InferredObject;

extern "C" unsigned int fn_03486c1c(const void*);

extern "C" void fn_02c1a3bc(struct InferredObject* object) {
    if (object != 0 && (fn_03485c18(object) == 0 || fn_03486c1c(object) != 0)) {
        fn_03485e4c(object);
    }
}

extern "C" void fn_02c1a534(struct InferredObject* object) {
    if (object != 0 && (fn_03485c18(object) != 0 || fn_03486c10(object) != 0)) {
        fn_03485f68(object);
    }
}

extern "C" int fn_02c1b21c(int value) {
    if (value == 2 || value == 3) {
        return 1;
    }
    return 0;
}

extern "C" bool fn_0378da88(void*);

extern "C" bool fn_0378dacc(void*, void*);

extern "C" void* fn_02c11ffc(void*, int);

struct Opaque_fn_02c1b27c {
    unsigned char unknown_0[1204];
    unsigned char slot[1];
};

extern "C" bool fn_02c1b27c(Opaque_fn_02c1b27c* object, void* key) {
    if (fn_0378da88(object->slot)) {
        char* entry = (char*)fn_02c11ffc(key, 0);
        if (fn_0378dacc(object->slot, entry + 24)) {
            return true;
        }
    }
    return false;
}

namespace {
struct PredicateVtableTarget {
    unsigned char unknown_0[0xE8];
    void* const* vtable;
};

typedef int (*Predicate)();
} // namespace

extern "C" unsigned char fn_02c1b300(void* object) {
    int result = 0;
    if (object != 0 && reinterpret_cast<Predicate>(
                           static_cast<PredicateVtableTarget*>(object)->vtable[253])() != 0) {
        result = 1;
    }
    return result;
}

extern "C" void* fn_02c1b18c();

extern "C" void* fn_02c12024(void* context, int index);

extern "C" void* fn_02c1b350(void* context, int index) {
    void* component = fn_02c1b18c();
    if (component)
        return fn_02c12024(component, index);
    return component;
}

extern "C" int fn_02c11f9c(void* context);

extern "C" int fn_02c1b418(void* context) {
    void* component = fn_02c1b18c();
    if (component)
        return fn_02c11f9c(component);
    return 0;
}

extern "C" void* fn_02c196bc(void* context);

extern "C" void* fn_02c13360(void* context, int index);

extern "C" void* fn_02c1b484(void* context, int index) {
    void* component = fn_02c196bc(context);
    if (component)
        return fn_02c13360(component, index);
    return component;
}

extern "C" void* fn_02c133f0(void* context, int index);

extern "C" void* fn_02c1b4c0(void* context, int index) {
    void* component = fn_02c196bc(context);
    if (component)
        return fn_02c133f0(component, index);
    return component;
}

extern "C" void* fn_02c11fd4(void* context, int index);

extern "C" void* fn_02c1b650(void* context, int index) {
    void* component = fn_02c1b18c();
    if (component)
        return fn_02c11fd4(component, index);
    return component;
}

extern "C" int fn_02c11f14(void* context);

extern "C" int fn_02c1b68c(void* context) {
    void* component = fn_02c1b18c();
    if (component)
        return fn_02c11f14(component);
    return 0;
}

struct Opaque_02c11f30;

struct Opaque_fn_02c1b27c;

extern "C" bool fn_02c11f30(const Opaque_02c11f30* object);

extern "C" bool fn_02c1b27c(Opaque_fn_02c1b27c* object, void* key);

extern "C" int fn_02c1b6c0(void* table, void* key) {
    void* entry = fn_02c1b18c();
    if (entry == 0 || (key != 0 && fn_02c1b27c((Opaque_fn_02c1b27c*)table, entry) != 0)) {
        return 0;
    }
    return fn_02c11f30((const Opaque_02c11f30*)entry);
}

extern "C" void* fn_02c1b74c(void* context, int index) {
    void* component = fn_02c1b18c();
    if (component)
        return fn_02c11ffc(component, index);
    return component;
}

extern "C" int fn_02c11f58(void* context);

extern "C" int fn_02c1b788(void* context) {
    void* component = fn_02c1b18c();
    if (component)
        return fn_02c11f58(component);
    return 0;
}
