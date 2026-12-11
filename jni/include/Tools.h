#pragma once

#include <string>
#include <*/evp.h>
#include <*/pem.h>
#include <*/rsa.h>
#include <*/err.h>
#include <*/md5.h>

namespace Tools
{
    std::string CalcMD5(std::string s);
    std::string CalcSHA256(std::string s);
}
