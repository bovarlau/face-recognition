#ifndef INC_BOVAR_LAN_LOCK_H
#define INC_BOVAR_LAN_LOCK_H

#ifndef BOVAR_LOCK_C_API
#ifdef _MSC_VER
#ifdef BOVAR_LOCK_EXPORTS
#define BOVAR_LOCK_API __declspec(dllexport)
#else
#define BOVAR_LOCK_API __declspec(dllimport)
#endif
#else
#define BOVAR_LOCK_API __attribute__ ((visibility("default")))
#endif

#define BOVAR_LOCK_C_API extern "C" BOVAR_LOCK_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

//BOVAR_LOCK_C_API void BovarLock_SetServerAddress(const char *ip, int port);
struct BovarLock_Function;
BOVAR_LOCK_C_API void BovarLock_call(BovarLock_Function *function);

#ifdef __cplusplus
}
#endif

#endif // INC_BOVAR_LAN_LOCK_H
