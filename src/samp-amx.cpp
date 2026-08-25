#include "samp-amx.hpp"

#include <cstddef>

namespace
{
void* functionTable = nullptr;

template <typename Return, typename... Args>
Return invoke(std::size_t index, Args... args) noexcept
{
	using Function = Return (AMXAPI*)(Args...);
	if (!functionTable)
	{
		return Return {};
	}

	const auto function = reinterpret_cast<Function*>(functionTable)[index];
	return function ? function(args...) : Return {};
}
}

namespace SampAmx
{
void setFunctionTable(void* table) noexcept
{
	functionTable = table;
}

bool available() noexcept
{
	return functionTable != nullptr;
}

int getAddr(AMX* amx, cell address, cell** physicalAddress) noexcept
{
	return invoke<int>(PLUGIN_AMX_EXPORT_GetAddr, amx, address, physicalAddress);
}

int getString(char* destination, const cell* source, int useWchar, std::size_t size) noexcept
{
	return invoke<int>(PLUGIN_AMX_EXPORT_GetString, destination, source, useWchar, size);
}

int strLen(const cell* source, int* length) noexcept
{
	return invoke<int>(PLUGIN_AMX_EXPORT_StrLen, source, length);
}

int registerNatives(AMX* amx, const AMX_NATIVE_INFO* natives, int count) noexcept
{
	return invoke<int>(PLUGIN_AMX_EXPORT_Register, amx, natives, count);
}
}
