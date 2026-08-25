#pragma once

#include "samp-plugin.hpp"

struct IPawnScript;

namespace ExecNative
{
void registerOpenMpScript(IPawnScript& script);
void unregisterOpenMpScript(IPawnScript& script) noexcept;
}

extern "C" const AMX_NATIVE_INFO exec_natives[];
