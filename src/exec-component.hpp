#pragma once

#include <sdk.hpp>
#include <Server/Components/Pawn/pawn.hpp>

class ExecComponent final : public IComponent, public PawnEventHandler
{
private:
	IPawnComponent* pawn_ = nullptr;
	inline static ExecComponent* instance_ = nullptr;

public:
	PROVIDE_UID(0x4E45584645584543);

	StringView componentName() const override;
	SemanticVersion componentVersion() const override;

	void onLoad(ICore* core) override;
	void onInit(IComponentList* components) override;
	void onFree(IComponent* component) override;
	void free() override;
	void reset() override;

	void onAmxLoad(IPawnScript& script) override;
	void onAmxUnload(IPawnScript& script) override;

	static ExecComponent* getInstance();
	~ExecComponent() override;
};
