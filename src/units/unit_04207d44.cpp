extern "C" unsigned fn_041fef8c(void* p) {
    if (*(unsigned*)((char*)p + 0) == 6)
        return *(unsigned*)((char*)p + 8);
    return 0;
}

extern "C" short fn_03f79c34(void*);

extern "C" short fn_0420166c(void* self) {
    short result = 1;
    void* object = self;
    if (fn_03f79c34(object) != 0) {
        result = fn_03f79c34(object);
    }
    return result;
}

extern "C" unsigned char fn_04207524(void* p) { return *((unsigned char*)p + 0); }

extern "C" int fn_042076e0(int left, int right) { return right < left ? right : left; }
