/* Dark Ranger: quest gate + class conversion (P3) */
#include "scriptPCH.h"
#include "../custom_locale.h"
#include "DarkRangerSkeleton.h"

enum
{
    QUEST_CALL_OF_THE_QUEEN = 10001,
    QUEST_BANSHEE_TRIAL     = 10002,
    UNLOCK_DARK_RANGER      = 2,
    SPELL_DRUNKEN_STUPOR    = 14870,
    SPELL_MALT_ALE          = 11009,
};

static void Notify(Player* player, char const* text)
{
    if (player && player->GetSession())
        player->GetSession()->SendNotification("%s", text);
}

bool QuestAccept_DarkRanger(Player* player, Creature* creature, Quest const* quest)
{
    if (!player || !quest)
        return false;

    if (quest->GetQuestId() != QUEST_BANSHEE_TRIAL)
        return false;

    if (player->GetClass() == CLASS_HUNTER)
    {
        Notify(player, LocText(player, "\xE9\x9C\x80\xE8\xA6\x81\xE4\xBA\xA1\xE7\x81\xB5\xE7\xA7\x8D\xE6\x97\x8F\xE5\xB9\xB6\xE8\xA7\xA3\xE9\x94\x81\xE9\xBB\x91\xE6\x9A\x97\xE6\xB8\xB8\xE4\xBE\xA0\xE6\x8B\x93\xE5\xB1\x95\xE6\x89\x8D\xE8\x83\xBD\xE7\xBB\xA7\xE7\xBB\xAD\xE3\x80\x82", "Requires the Undead race and the Dark Ranger Expansion to continue."));
        player->FailQuest(QUEST_BANSHEE_TRIAL);
        return true;
    }

    if (!player->HasExpansionUnlock(UNLOCK_DARK_RANGER))
    {
        Notify(player, LocText(player, "\xE9\x9C\x80\xE8\xA6\x81\xE4\xBA\xA1\xE7\x81\xB5\xE7\xA7\x8D\xE6\x97\x8F\xE5\xB9\xB6\xE8\xA7\xA3\xE9\x94\x81\xE9\xBB\x91\xE6\x9A\x97\xE6\xB8\xB8\xE4\xBE\xA0\xE6\x8B\x93\xE5\xB1\x95\xE6\x89\x8D\xE8\x83\xBD\xE7\xBB\xA7\xE7\xBB\xAD\xE3\x80\x82", "Requires the Undead race and the Dark Ranger Expansion to continue."));
        player->FailQuest(QUEST_BANSHEE_TRIAL);
        return true;
    }

    return false;
}

bool QuestRewarded_DarkRanger(Player* player, Creature* creature, Quest const* quest)
{
    if (!player || !quest)
        return false;

    uint32 questId = quest->GetQuestId();

    if (questId == QUEST_CALL_OF_THE_QUEEN)
    {
        if (creature && creature->GetEntry() != 10181)
        {
            player->AddQuest(quest, creature);
            Notify(player, LocText(player, "\xE8\xAF\xB7\xE5\x89\x8D\xE5\xBE\x80\xE5\xB9\xBD\xE6\x9A\x97\xE5\x9F\x8E\xEF\xBC\x8C\xE4\xB8\x8E\xE5\xB8\x8C\xE5\xB0\x94\xE7\x93\xA6\xE5\xA8\x9C\xE6\x96\xAF\xE5\xA5\xB3\xE5\xA3\xAB\xE4\xBA\xA4\xE8\xB0\x88\xE3\x80\x82", "Travel to the Undercity and speak with Lady Sylvanas."));
            return true;
        }
        if (!player->HasExpansionUnlock(UNLOCK_DARK_RANGER))
            Notify(player, LocText(player, "\xE9\x9C\x80\xE8\xA6\x81\xE4\xBA\xA1\xE7\x81\xB5\xE7\xA7\x8D\xE6\x97\x8F\xE5\xB9\xB6\xE8\xA7\xA3\xE9\x94\x81\xE9\xBB\x91\xE6\x9A\x97\xE6\xB8\xB8\xE4\xBE\xA0\xE6\x8B\x93\xE5\xB1\x95\xE6\x89\x8D\xE8\x83\xBD\xE7\xBB\xA7\xE7\xBB\xAD\xE3\x80\x82", "Requires the Undead race and the Dark Ranger Expansion to continue."));

        return true;
    }

    if (questId != QUEST_BANSHEE_TRIAL)
        return false;

    if (!player->HasExpansionUnlock(UNLOCK_DARK_RANGER))
        return true;

    if (player->GetClass() != CLASS_HUNTER)
    {
        player->ResetTalents(true);
        player->SetByteValue(UNIT_FIELD_BYTES_0, UNIT_BYTES_0_OFFSET_CLASS, CLASS_HUNTER);

        player->SetSkill(SKILL_BOWS, 0, 1, 300);
        player->SetSkill(SKILL_CROSSBOWS, 0, 1, 300);
        player->SetSkill(SKILL_GUNS, 0, 1, 300);
        player->SetSkill(SKILL_DAGGERS, 0, 1, 300);

        for (int i = 0; i < 10; ++i)
            player->CastSpell(player, SPELL_MALT_ALE, true);

        player->CastSpell(player, SPELL_DRUNKEN_STUPOR, true);

        player->m_Events.AddLambdaEventAtOffset([player]
        {
            if (player && player->GetSession())
                player->GetSession()->LogoutPlayer(true);
        }, 5000);
    }

    // 黑暗游侠技能：完成任务后直接学会（亡灵猎人本身也算已转职）
    if (!player->HasSkill(800))
        player->SetSkill(800, 1, 300);

    static uint32 const darkRangerSpells[] = { 35000, 35001, 35003, 35004, 35005, 35006, 35008, 35010, 35012, 35013, 35020 };
    for (uint32 spellId : darkRangerSpells)
        if (!player->HasSpell(spellId))
            player->LearnSpell(spellId, false);

    return true;
}


static bool GossipHello_DarkRanger(Player* player, Creature* creature)
{
    if (!player || !creature || creature->GetEntry() != 10181)
        return false;

    if (player->GetRace() != RACE_UNDEAD || player->GetClass() != CLASS_HUNTER)
        return false;

    player->PrepareGossipMenu(creature, creature->GetDefaultGossipMenuId());
    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Learn Dagger (1s)", GOSSIP_SENDER_MAIN, 100);
    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Learn Crossbow (1s)", GOSSIP_SENDER_MAIN, 101);
    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_TRAINER, "Learn One-Handed Sword (1s)", GOSSIP_SENDER_MAIN, 102);
    player->SendPreparedGossip(creature);
    return true;
}

static bool GossipSelect_DarkRanger(Player* player, Creature* creature, uint32 sender, uint32 action)
{
    if (!player)
        return false;

    uint32 spell = 0;
    if (action == 100) spell = 1180;
    else if (action == 101) spell = 5011;
    else if (action == 102) spell = 201;

    if (spell && !player->HasSpell(spell) && player->GetMoney() >= 100)
    {
        player->ModifyMoney(-100);
        player->LearnSpell(spell, false);
    }

    player->CLOSE_GOSSIP_MENU();
    return true;
}

struct npc_dark_ranger_script : public Script
{
    npc_dark_ranger_script()
    {
        Name = "npc_dark_ranger";
        pQuestAcceptNPC   = &QuestAccept_DarkRanger;
        pQuestRewardedNPC = &QuestRewarded_DarkRanger;
        pGossipHello      = &GossipHello_DarkRanger;
        pGossipSelect     = &GossipSelect_DarkRanger;
    }
};


struct DarkRangerSkeletonAI : public CreatureAI
{
public:
    explicit DarkRangerSkeletonAI(Creature* c) : CreatureAI(c) {}

    void UpdateAI(const uint32 diff) override
    {
        if (DrSkeletonShouldDespawn(m_creature->GetObjectGuid()))
        {
            m_creature->ForcedDespawn();
            return;
        }
        Unit* owner = m_creature->GetCharmerOrOwner();
        Player* pOwner = owner && owner->IsPlayer() ? (Player*)owner : nullptr;
        if (pOwner)
        {
            Unit* v = pOwner->GetVictim();
            if (v && v->IsAlive() && v != m_creature->GetVictim() && m_creature->IsValidAttackTarget(v))
                m_creature->Attack(v, true);
        }

        if (!m_creature->SelectHostileTarget() || !m_creature->GetVictim())
            return;

        DoMeleeAttackIfReady();
    }
};

CreatureAI* GetAI_npc_dark_ranger_skeleton(Creature* pCreature)
{
    return new DarkRangerSkeletonAI(pCreature);
}

struct npc_dark_ranger_skeleton_script : public Script
{
    npc_dark_ranger_skeleton_script()
    {
        Name = "npc_dark_ranger_skeleton";
        GetAI = &GetAI_npc_dark_ranger_skeleton;
    }
};


struct TrainingDummyAI : public CreatureAI
{
public:
    explicit TrainingDummyAI(Creature* c) : CreatureAI(c) {}

    void UpdateAI(const uint32 diff) override
    {
        m_creature->CombatStop(true);
        m_creature->DeleteThreatList();
    }
};

CreatureAI* GetAI_npc_dr_training_dummy(Creature* pCreature)
{
    return new TrainingDummyAI(pCreature);
}

struct npc_dr_training_dummy_script : public Script
{
    npc_dr_training_dummy_script()
    {
        Name = "npc_training_dummy";
        GetAI = &GetAI_npc_dr_training_dummy;
    }
};

void AddSC_custom_dark_ranger()
{
    new npc_dark_ranger_script();
    new npc_dark_ranger_skeleton_script();
    new npc_dr_training_dummy_script();
}
