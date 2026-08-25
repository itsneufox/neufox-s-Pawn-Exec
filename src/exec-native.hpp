#pragma once

#include "samp-plugin.hpp"

struct IPawnComponent;

namespace ExecNative
{
void setOpenMpPawnComponent(IPawnComponent* pawn) noexcept;
}

extern "C" const AMX_NATIVE_INFO exec_natives[];
