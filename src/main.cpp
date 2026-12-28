namespace IRF
{

struct UpdateImpl
{

    static void Call(RE::GrenadeProjectile* a_this, float a_delta)
    {

        auto cell       = a_this->parentCell;
        auto player     = RE::PlayerCharacter::GetSingleton();
        auto playerCell = player->GetParentCell();

        if (playerCell && cell != playerCell)
        {
            if (a_this->IsPermanent() && !a_this->IsDisabled())
            {
                logs::info("Disabled faulty rune: {:X} found in: {}", a_this->GetBaseObject()->GetFormID(),
                           cell->GetFormEditorID());
                SKSE::GetTaskInterface()->AddTask([a_this]() { a_this->Disable(); });
            }
        }
        func(a_this, a_delta);
    }
    static inline REL::Relocation<decltype(Call)> func;
};

} // namespace IRF

void InstallHook()
{
    HookUtils::WriteVFunc<RE::GrenadeProjectile, 0, 0xab, IRF::UpdateImpl>();
}


SKSEPluginLoad(const SKSE::LoadInterface* skse)
{
    Init(skse);
    InstallHook();
    return true;
}