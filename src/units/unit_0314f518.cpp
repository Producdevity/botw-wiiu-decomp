extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0314f1dc(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_0314f208(void* p) { return false; }

extern "C" bool fn_0314f210(void* p) { return false; }

extern "C" bool fn_0314f21c(void* p) { return true; }

extern "C" bool fn_0314f224(void* p) { return true; }

extern "C" void* fn_0314f230(void* context) {
    if (!context)
        context = fn_0308e578(16);
    return context;
}
