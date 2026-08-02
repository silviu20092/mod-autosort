/*
 * Credits: silviu20092
 */

#include "ScriptMgr.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "mod_autosort.h"

using namespace Acore::ChatCommands;

class mod_autosort_commandscript : public CommandScript
{
public:
    mod_autosort_commandscript() : CommandScript("mod_autosort_commandscript") {}

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable sortCommandTable =
        {
            { "bags", HandleSortBagsCommand, SEC_PLAYER, Console::No },
            { "bank", HandleSortBankCommand, SEC_PLAYER, Console::No },
            { "all",  HandleSortAllCommand,  SEC_PLAYER, Console::No },
        };

        static ChatCommandTable commandTable =
        {
            { "sort", sortCommandTable },
        };

        return commandTable;
    }

private:
    static bool CheckEnabledAndCooldown(ChatHandler* handler, Player* player)
    {
        if (!sModAutosort->IsEnabled())
        {
            handler->SendSysMessage("Auto-sorting is not available.");
            return false;
        }

        if (sModAutosort->IsOnCooldown(player))
        {
            handler->SendSysMessage("You are sorting too frequently. Please wait a few more seconds and try again.");
            return false;
        }

        return true;
    }

    static bool HandleSortBagsCommand(ChatHandler* handler)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!CheckEnabledAndCooldown(handler, player))
            return true;

        sModAutosort->DoSort(player, true, false);
        sModAutosort->RefreshCooldown(player);
        handler->SendSysMessage("Your bags have been sorted successfully!");

        return true;
    }

    static bool HandleSortBankCommand(ChatHandler* handler)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!CheckEnabledAndCooldown(handler, player))
            return true;

        sModAutosort->DoSort(player, false, true);
        sModAutosort->RefreshCooldown(player);
        handler->SendSysMessage("Your bank has been sorted successfully!");

        return true;
    }

    static bool HandleSortAllCommand(ChatHandler* handler)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!CheckEnabledAndCooldown(handler, player))
            return true;

        sModAutosort->DoSort(player, true, true);
        sModAutosort->RefreshCooldown(player);
        handler->SendSysMessage("Your bags and bank have been sorted successfully!");

        return true;
    }
};

void AddSC_mod_autosort_commandscript()
{
    new mod_autosort_commandscript();
}
