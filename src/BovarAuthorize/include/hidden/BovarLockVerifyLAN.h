#pragma once

#include "BovarLANLock.h"
#include "BovarLockFunction.h"
#include <orz/utils/log.h>

static inline void VerifyLAN()
{
    BovarLock_VerifyLANParallel verify;

    if (!BovarLockSafe_call(&verify))
    {
        orz::Log(orz::FATAL) << "Lock module hijacked" << orz::crash;
    }

    if (verify.out.errcode != 0)
    {
        BovarLock_ErrorMessage error_message(verify.out.errcode);
        BovarLockSafe_call(&error_message);
        orz::Log(orz::FATAL) << "BovarLANLock failed(" << verify.out.errcode << "): " << error_message.out.message << orz::crash;
    }
}
