#ifndef MODELHELPER_H
#define MODELHELPER_H

#include <string>
#include <orz/utils/log.h>
#include <orz/io/jug/jug.h>
#include <hidden/BovarLockFunction.h>


/**
 * @param modelfile the model file path, support json, sta, csta type model file.
 * @return return the model's jub object
*/
orz::jug get_model_jug(const char * modelfile) {
    return BovarLock_GetModelJug(modelfile);
}

/**
 * @param in the input stream, support json, sta, csta type model input stream.
 * @return return the model's jub object
*/
orz::jug get_model_jug(orz::InputStream * in) {
    return BovarLock_GetModelJug(in);
}

 
#endif
