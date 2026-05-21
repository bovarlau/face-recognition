#pragma once

#include <string>
#include <orz/utils/random.h>
#include <orz/io/jug/jug.h>
#include <orz/utils/log.h>
#include <orz/io/stream/stream.h>

struct BovarLock_Function
{
    int id;
    int serial_number = 0;	
    explicit BovarLock_Function(int id) : id(id) {}
    virtual ~BovarLock_Function() = default;
};

static inline int next_serial_number(int num)
{
    num += 0x12345678;
    num ^= 0xABCD1234;
    num += 0x56781234;
    num ^= 0x6789DCBA;
    num += 0x67891234;
    num ^= 0xBCDEABDA;
    return num;
}

static inline bool BovarLockSafe_call(BovarLock_Function *function)
{
    const int serial_number = orz::Random().next();
    function->serial_number = serial_number;
    BovarLock_call(function);
	
    return function->serial_number == next_serial_number(serial_number);
}

template <int FUNC_ID>
struct BovarLock_FunctionID : public BovarLock_Function
{
    BovarLock_FunctionID() : BovarLock_Function(FUNC_ID) {}
};

static const int BovarLock_VerifyLAN_ID = 0x1234;


struct BovarLock_VerifyLAN : public BovarLock_FunctionID<BovarLock_VerifyLAN_ID>
{
	BovarLock_VerifyLAN() : BovarLock_VerifyLAN(0) {}
	explicit BovarLock_VerifyLAN(int keyid)
		: in({keyid})
        , out({0})
    {}
    struct
    {
        int key_code;
    } in;
    struct
    {
        int errcode;
    } out;
};

static const int BovarLock_ErrorMessage_ID = 0x1470;
struct BovarLock_ErrorMessage : public BovarLock_FunctionID<BovarLock_ErrorMessage_ID>
{
    explicit BovarLock_ErrorMessage(int errcode)
		: in({ errcode }),
        out({ nullptr })
    {}
    struct
    {
        int errcode;
    } in;
    struct
    {
        const char *message;
    } out;
};


static const int BovarLock_VerifyLANParallel_ID = 0x1573;
struct BovarLock_VerifyLANParallel : public BovarLock_FunctionID<BovarLock_VerifyLANParallel_ID>
{
	BovarLock_VerifyLANParallel() : BovarLock_VerifyLANParallel(0) {  }
    explicit BovarLock_VerifyLANParallel(int keyid)
        : in({ keyid }),
        out({0})
    {}
    struct
    {
        int key_code;
    } in;
    struct
    {
        int errcode;
    } out;
};


static const int BovarLock_Verify_Key_Code_ID = 0x4564;
struct BovarLock_Verify_Key_Code : public BovarLock_FunctionID<BovarLock_Verify_Key_Code_ID>
{
	BovarLock_Verify_Key_Code() : BovarLock_Verify_Key_Code(0) {  }
    explicit BovarLock_Verify_Key_Code(const char * keycode)
        : in({ keycode }),
        out({0})
    {}
    struct
    {
        const char * key_code;
    } in;
    struct
    {
        int errcode;
    } out;
};


static const int BovarLock_Verify_GetModelJug_ID = 0x1235;
struct BovarLock_Verify_GetModelJug : public BovarLock_FunctionID<BovarLock_Verify_GetModelJug_ID>
{
	BovarLock_Verify_GetModelJug() : BovarLock_Verify_GetModelJug(0) {  }
    explicit BovarLock_Verify_GetModelJug(const char * modelfile)
        : in({ modelfile }),
        out({0, orz::jug()})
    {}
    struct
    {
        const char * file;
    } in;
    struct
    {
        int errcode;
        orz::jug modeljug;
    } out;
};



static const int BovarLock_Verify_GetModelJug_FromStream_ID = 0x1236;
struct BovarLock_Verify_GetModelJug_FromStream : public BovarLock_FunctionID<BovarLock_Verify_GetModelJug_FromStream_ID>
{
	BovarLock_Verify_GetModelJug_FromStream() : BovarLock_Verify_GetModelJug_FromStream(0) {  }
    explicit BovarLock_Verify_GetModelJug_FromStream(orz::InputStream* input)
        : in({ input }),
        out({0, orz::jug()})
    {}
    struct
    {
        orz::InputStream* stream;
    } in;
    struct
    {
        int errcode;
        orz::jug modeljug;
    } out;
};


orz::jug BovarLock_GetModelJug(const char * modelfile) {
    BovarLock_Verify_GetModelJug verify(modelfile);
    if (!BovarLockSafe_call(&verify))
    {
        orz::Log(orz::FATAL) << "call BovarLock_GetModelJug failed!" << orz::crash;
    }
    return verify.out.modeljug;
}

orz::jug BovarLock_GetModelJug(orz::InputStream* in) {
    BovarLock_Verify_GetModelJug_FromStream verify(in);
    if (!BovarLockSafe_call(&verify))
    {
        orz::Log(orz::FATAL) << "call BovarLock_GetModelJug failed!" << orz::crash;
    }

    return verify.out.modeljug;
}

