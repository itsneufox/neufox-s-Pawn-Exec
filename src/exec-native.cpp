#include "exec-native.hpp"

#include "samp-amx.hpp"

#include <Server/Components/Pawn/pawn.hpp>

#include <cstdlib>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace
{
// The pointers are observers owned by open.mp's Pawn component. They exist
// only between the matching onAmxLoad/onAmxUnload callbacks.
std::unordered_map<AMX*, IPawnScript*> openMpScripts;

IPawnScript* openMpScriptFor(AMX* amx) noexcept
{
	const auto iterator = openMpScripts.find(amx);
	return iterator == openMpScripts.end() ? nullptr : iterator->second;
}

std::optional<std::string> readCommand(AMX* amx, cell address)
{
	IPawnScript* script = openMpScriptFor(amx);
	cell* source = nullptr;
	int error = AMX_ERR_NONE;

	if (script)
	{
		error = script->GetAddr(address, &source);
	}
	else
	{
		error = SampAmx::getAddr(amx, address, &source);
	}

	if (error != AMX_ERR_NONE || source == nullptr)
	{
		return std::nullopt;
	}

	int length = 0;
	if (script)
	{
		error = script->StrLen(source, &length);
	}
	else
	{
		error = SampAmx::strLen(source, &length);
	}

	if (error != AMX_ERR_NONE || length < 0)
	{
		return std::nullopt;
	}

	std::vector<char> buffer(static_cast<std::size_t>(length) + 1U, '\0');
	if (script)
	{
		error = script->GetString(buffer.data(), source, false, buffer.size());
	}
	else
	{
		error = SampAmx::getString(buffer.data(), source, 0, buffer.size());
	}

	if (error != AMX_ERR_NONE)
	{
		return std::nullopt;
	}

	return std::string(buffer.data());
}

cell executeCommand(const std::string& command) noexcept
{
	(void)std::system(command.c_str());
	// Keep the original native contract: exec returns a truthy value after
	// handing the command to the host shell.
	return 1;
}
}

namespace ExecNative
{
void registerOpenMpScript(IPawnScript& script)
{
	openMpScripts[script.GetAMX()] = &script;
}

void unregisterOpenMpScript(IPawnScript& script) noexcept
{
	openMpScripts.erase(script.GetAMX());
}
}

extern "C" cell AMX_NATIVE_CALL n_exec(AMX* amx, cell* params)
{
	if (amx == nullptr || params == nullptr || params[0] < static_cast<cell>(sizeof(cell)))
	{
		return 0;
	}

	try
	{
		const std::optional<std::string> command = readCommand(amx, params[1]);
		return command ? executeCommand(*command) : 0;
	}
	catch (...)
	{
		// Never let allocation or conversion failures cross the AMX ABI.
		return 0;
	}
}

extern "C" const AMX_NATIVE_INFO exec_natives[] = {
	{"exec", n_exec},
};
