extern "C" unsigned fn_03470638(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_03470640(void* p, int i) { return *(char**)((char*)p + 0) + i * 16; }

struct V {
    unsigned a, b, c;
};
extern "C" void fn_03470ff8(V* p, V* q) {
    unsigned t = p->a;
    p->a = q->a;
    q->a = t;
    unsigned u = p->b;
    p->b = q->b;
    q->b = u;
    unsigned w = p->c;
    p->c = q->c;
    q->c = w;
}

extern "C" void fn_0347102c(void* p, void* q) {
    unsigned t = *(unsigned*)((char*)p + 0);
    *(unsigned*)((char*)p + 0) = *(unsigned*)((char*)q + 0);
    *(unsigned*)((char*)q + 0) = t;
    unsigned u = *(unsigned*)((char*)p + 4);
    *(unsigned*)((char*)p + 4) = *(unsigned*)((char*)q + 4);
    *(unsigned*)((char*)q + 4) = u;
    unsigned w = *(unsigned*)((char*)p + 8);
    *(unsigned*)((char*)p + 8) = *(unsigned*)((char*)q + 8);
    *(unsigned*)((char*)q + 8) = w;
}

extern "C" void fn_03471260(void* p, void* q) {
    unsigned t = *(unsigned*)((char*)p + 0);
    *(unsigned*)((char*)p + 0) = *(unsigned*)((char*)q + 0);
    *(unsigned*)((char*)q + 0) = t;
    unsigned u = *(unsigned*)((char*)p + 4);
    *(unsigned*)((char*)p + 4) = *(unsigned*)((char*)q + 4);
    *(unsigned*)((char*)q + 4) = u;
    unsigned w = *(unsigned*)((char*)p + 8);
    *(unsigned*)((char*)p + 8) = *(unsigned*)((char*)q + 8);
    *(unsigned*)((char*)q + 8) = w;
}
