#pragma once

#include "samp-plugin.hpp"

namespace SampAmx
{
void setFunctionTable(void* table) noexcept;
bool available() noexcept;

int getAddr(AMX* amx, cell address, cell** physicalAddress) noexcept;
int getString(char* destination, const cell* source, int useWchar, std::size_t size) noexcept;
int strLen(const cell* source, int* length) noexcept;
int registerNatives(AMX* amx, const AMX_NATIVE_INFO* natives, int count) noexcept;
}
