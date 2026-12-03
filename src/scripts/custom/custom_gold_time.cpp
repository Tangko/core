#include "scriptPCH.h"
#include "../custom_locale.h"
#include "Chat.h"

#include <cstdio>
#include <mutex>

namespace
{
    std::mutex g_goldTimeMutex;

    uint32 const HEALER_BUFF_SPELL = 34007;


    char const* const TXT_HEALER_ENTRY_ZH = "\xE6\xB2\xBB\xE7\x96\x97\xE5\xA4\xA9\xE8\xB5\x8B\xE5\xA2\x9E\xE5\xBC\xBA\xEF\xBC\x88\xE4\xBC\xA4\xE5\xAE\xB3\x20\x2B\x35\x30\x25\xEF\xBC\x8C\xE6\xB2\xBB\xE7\x96\x97\x20\x2D\x35\x30\x25\xEF\xBC\x89";
    char const* const TXT_HEALER_ENTRY_EN = "Healer Talent Boost (Damage +50%, Healing -50%)";
    char const* const TXT_HEALER_RULES_ZH = "\x5B\xE8\xAF\xB4\xE6\x98\x8E\x5D\x20\xE4\xBB\x85\xE5\x9C\xA8\xE5\x8D\x87\xE7\xBA\xA7\xE9\x98\xB6\xE6\xAE\xB5\xE5\x8F\xAF\xE7\x94\xA8\xEF\xBC\x9B\xE8\xBF\x9B\xE5\x85\xA5\xE5\x89\xAF\xE6\x9C\xAC\xE3\x80\x81\xE5\x9B\xA2\xE9\x98\x9F\xE5\x89\xAF\xE6\x9C\xAC\xE3\x80\x81\xE6\x88\x98\xE5\x9C\xBA\xE6\x88\x96\xE8\xBE\xBE\xE5\x88\xB0\x20\x36\x30\x20\xE7\xBA\xA7\xE5\x90\x8E\xE8\x87\xAA\xE5\x8A\xA8\xE5\x8F\x96\xE6\xB6\x88\xE3\x80\x82\xE5\xBC\x80\xE5\x90\xAF\xE6\x9C\x9F\xE9\x97\xB4\xE6\xB2\xBB\xE7\x96\x97\xE6\x95\x88\xE6\x9E\x9C\xE9\x99\x8D\xE4\xBD\x8E\x20\x35\x30\x25\xEF\xBC\x8C\xE9\x80\xA0\xE6\x88\x90\xE7\x9A\x84\xE4\xBC\xA4\xE5\xAE\xB3\xE6\x8F\x90\xE9\xAB\x98\x20\x35\x30\x25\xE3\x80\x82";
    char const* const TXT_HEALER_RULES_EN = "[Note] Only available while leveling; removed upon entering a dungeon, raid, battleground, or reaching level 60. While active, healing is reduced by 50% and damage is increased by 50%.";
    char const* const TXT_HEALER_ENABLE_ZH = "\xE5\xBC\x80\xE5\x90\xAF\xE6\xB2\xBB\xE7\x96\x97\xE5\xA4\xA9\xE8\xB5\x8B\xE5\xA2\x9E\xE5\xBC\xBA";
    char const* const TXT_HEALER_ENABLE_EN = "Enable Healer Talent Boost";
    char const* const TXT_HEALER_BACK_ZH = "\xE8\xBF\x94\xE5\x9B\x9E";
    char const* const TXT_HEALER_BACK_EN = "Back";
    char const* const TXT_HEALER_OK_ZH = "\xE6\xB2\xBB\xE7\x96\x97\xE5\xA2\x9E\xE5\xBC\xBA\xE5\xBC\x80\xE5\x90\xAF\xE6\x88\x90\xE5\x8A\x9F";
    char const* const TXT_HEALER_OK_EN = "Healer boost activated.";
    char const* const TXT_HEALER_ALREADY_ZH = "\xE6\xB2\xBB\xE7\x96\x97\xE5\xA2\x9E\xE5\xBC\xBA\xE5\xB7\xB2\xE5\xBC\x80\xE5\x90\xAF";
    char const* const TXT_HEALER_ALREADY_EN = "Healer boost is already active.";
    char const* const TXT_HEALER_NOT_QUALIFIED_ZH = "\xE5\xBD\x93\xE5\x89\x8D\xE5\xA4\xA9\xE8\xB5\x8B\xE4\xB8\x8D\xE6\xBB\xA1\xE8\xB6\xB3\xEF\xBC\x8C\xE9\x9C\x80\xE6\xB2\xBB\xE7\x96\x97\xE7\xB3\xBB\xE6\xAF\x94\xE5\x8F\xA6\xE4\xB8\xA4\xE7\xB3\xBB\xE5\x90\x84\xE9\xAB\x98\x20\x35\x20\xE7\x82\xB9\xE4\xBB\xA5\xE4\xB8\x8A\xE3\x80\x82";
    char const* const TXT_HEALER_NOT_QUALIFIED_EN = "Talents do not qualify: your healing tree must be at least 5 points above each of the other two trees.";
    char const* const TXT_HEALER_MAXLEVEL_ZH = "\x36\x30\x20\xE7\xBA\xA7\xE5\x90\x8E\xE6\x97\xA0\xE6\xB3\x95\xE5\xBC\x80\xE5\x90\xAF\xE8\xAF\xA5\xE5\xA2\x9E\xE5\xBC\xBA\xE3\x80\x82";
    char const* const TXT_HEALER_MAXLEVEL_EN = "Cannot be activated after reaching level 60.";

    void SendMenu(Player* player, Creature* creature)
    {
        player->PrepareGossipMenu(creature, creature->GetDefaultGossipMenuId());


        if (player->GetLevel() < 60)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, LocText(player, TXT_HEALER_ENTRY_ZH, TXT_HEALER_ENTRY_EN), GOSSIP_SENDER_MAIN, 200);

        player->SendPreparedGossip(creature);
    }

    void ShowHealerMenu(Player* player, Creature* creature)
    {
        player->PrepareGossipMenu(creature, creature->GetDefaultGossipMenuId());
        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_MONEY_BAG, LocText(player, TXT_HEALER_ENABLE_ZH, TXT_HEALER_ENABLE_EN), GOSSIP_SENDER_MAIN, 201);
        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, LocText(player, TXT_HEALER_BACK_ZH, TXT_HEALER_BACK_EN), GOSSIP_SENDER_MAIN, 202);

        ChatHandler(player->GetSession()).SendSysMessage(LocText(player, TXT_HEALER_RULES_ZH, TXT_HEALER_RULES_EN));

        player->SendPreparedGossip(creature);
    }

    void DoEnableHealerBuff(Player* player)
    {
        char const* msg = nullptr;

        if (player->GetLevel() >= 60)
            msg = LocText(player, TXT_HEALER_MAXLEVEL_ZH, TXT_HEALER_MAXLEVEL_EN);
        else if (player->HasAura(HEALER_BUFF_SPELL))
            msg = LocText(player, TXT_HEALER_ALREADY_ZH, TXT_HEALER_ALREADY_EN);
        else if (!player->HasHealerTalent())
            msg = LocText(player, TXT_HEALER_NOT_QUALIFIED_ZH, TXT_HEALER_NOT_QUALIFIED_EN);
        else
        {
            player->CastSpell(player, HEALER_BUFF_SPELL, true);
            msg = LocText(player, TXT_HEALER_OK_ZH, TXT_HEALER_OK_EN);
        }

        ChatHandler(player->GetSession()).SendSysMessage(msg);
        player->PlayerTalkClass->CloseGossip();
    }
}

bool GossipHello_GoldTime(Player* player, Creature* creature)
{
    SendMenu(player, creature);
    return true;
}

bool GossipSelect_GoldTime(Player* player, Creature* creature, uint32 sender, uint32 action)
{
    if (sender != GOSSIP_SENDER_MAIN)
        return false;

    switch (action)
    {
        case 200:
            ShowHealerMenu(player, creature);
            return true;
        case 201:
            DoEnableHealerBuff(player);
            return true;
        case 202:
            SendMenu(player, creature);
            return true;
        default:
            break;
    }
    return false;
}

void AddSC_custom_gold_time()
{
    Script* pNewScript = new Script;
    pNewScript->Name = "custom_gold_time";
    pNewScript->pGossipHello = &GossipHello_GoldTime;
    pNewScript->pGossipSelect = &GossipSelect_GoldTime;
    pNewScript->RegisterSelf();
}