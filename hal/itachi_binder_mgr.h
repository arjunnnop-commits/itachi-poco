/* AServiceManager_* are NOT in the public NDK headers (binder_manager.h is platform-only).
 * Resolve the two functions we need from libbinder_ndk.so at runtime. (c) @yooitachiijod */
#ifndef ITACHI_BINDER_MGR_H
#define ITACHI_BINDER_MGR_H
#include <dlfcn.h>
#include <stddef.h>
#include <android/binder_ibinder.h>
#include <android/binder_status.h>

static inline void *itachi_bm_sym(const char *name) {
    static void *h;
    if (!h) h = dlopen("libbinder_ndk.so", RTLD_NOW);
    return h ? dlsym(h, name) : NULL;
}
static inline binder_exception_t itachi_AServiceManager_addService(AIBinder *b, const char *instance) {
    typedef binder_exception_t (*fn_t)(AIBinder *, const char *);
    static fn_t f;
    if (!f) f = (fn_t)itachi_bm_sym("AServiceManager_addService");
    return f ? f(b, instance) : EX_UNSUPPORTED_OPERATION;
}
static inline AIBinder *itachi_AServiceManager_checkService(const char *instance) {
    typedef AIBinder *(*fn_t)(const char *);
    static fn_t f;
    if (!f) f = (fn_t)itachi_bm_sym("AServiceManager_checkService");
    return f ? f(instance) : NULL;
}
#endif
