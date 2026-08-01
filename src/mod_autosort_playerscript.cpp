/*
 * Credits: silviu20092
 */

#include "ScriptMgr.h"
#include "Chat.h"
#include "mod_autosort.h"

class mod_autosort_playerscript : public PlayerScript
{
private:
    std::unordered_map<ObjectGuid, uint32> periodicElapsed;

    class SendAutosortEvent : public BasicEvent
    {
    public:
        SendAutosortEvent(Player* player) : player(player)
        {
            player->m_Events.AddEvent(this, player->m_Events.CalculateTime(DELAY_MS));
        }

        bool Execute(uint64 /*e_time*/, uint32 /*p_time*/)
        {
            if (ModAutosort::IsEnabled() && ModAutosort::SortOnLogin())
                ModAutosort::DoSort(player, true, false);

            return true;
        }
    private:
        static constexpr uint64 DELAY_MS = 4000;

        Player* player;
    };
public:
    mod_autosort_playerscript() : PlayerScript("mod_autosort_playerscript",
        {
            PLAYERHOOK_ON_LOGIN,
            PLAYERHOOK_ON_UPDATE,
            PLAYERHOOK_ON_LOGOUT
        }
    )
    {
    }

    void OnPlayerLogin(Player* player) override
    {
        new SendAutosortEvent(player);
    }

    void OnPlayerLogout(Player* player) override
    {
        periodicElapsed.erase(player->GetGUID());
    }

    void OnPlayerUpdate(Player* player, uint32 diff) override
    {
        if (!ModAutosort::IsEnabled())
            return;

        if (!ModAutosort::IsPeriodicEnabled())
            return;

        uint32 intervalMs = ModAutosort::PeriodicInterval() * 1000;
        if (intervalMs == 0)
            return;

        ObjectGuid guid = player->GetGUID();
        uint32& elapsed = periodicElapsed[guid];
        elapsed += diff;

        if (elapsed < intervalMs)
            return;

        bool skipIfLooting = ModAutosort::SkipPeriodicIfLooting();
        if (skipIfLooting && !player->GetLootGUID().IsEmpty())
            return;

        bool skipInCombat = ModAutosort::SkipPeriodicIfInCombat();
        if (skipInCombat && player->IsInCombat())
            return;

        bool sortBank = ModAutosort::SortBankOnPeriodic();
        ModAutosort::DoSort(player, true, sortBank);

        std::string message = ModAutosort::PeriodicSortMessage();
        if (!message.empty())
            ChatHandler(player->GetSession()).SendSysMessage(message);

        elapsed = 0;
    }
};

void AddSC_mod_autosort_playerscript()
{
    new mod_autosort_playerscript();
}
