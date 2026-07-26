/*
 * Credits: silviu20092
 */

#include "ScriptMgr.h"
#include "mod_autosort.h"

class mod_autosort_playerscript : public PlayerScript
{
private:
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
            PLAYERHOOK_ON_LOGIN
        }
    )
    {
    }

    void OnPlayerLogin(Player* player) override
    {
        new SendAutosortEvent(player);
    }
};

void AddSC_mod_autosort_playerscript()
{
    new mod_autosort_playerscript();
}
