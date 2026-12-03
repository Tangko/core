#include "scriptPCH.h"
#include "../custom_locale.h"
#include "Chat.h"
#include "Language.h"
#include "ArrowRecord.h"
#include <ctime>
#include <string>

ArrowRecord g_arrowRecords[2];

// 禁止区域（6 大主城 + 主城所在大区域）
static const uint32 FORBIDDEN_ZONES[] = {
	// 主城
	1519,  // 暴风城
	1537,  // 铁炉堡
	1497,  // 幽暗城
	1637,  // 奥格瑞玛
	1638,  // 雷霆崖
	1657,  // 达纳苏斯
		   // 主城所在大区域
		   12,    // 艾尔文森林
		   1,     // 丹莫罗
		   85,    // 提瑞斯法林地
		   14,    // 杜隆塔尔
		   215,   // 莫高雷
		   141,   // 泰达希尔
};

// 禁止地图（3 个战场）
static const uint32 FORBIDDEN_MAPS[] = {
	529,   // 阿拉希盆地
	30,    // 奥特兰克山谷
	489,   // 战歌峡谷
};

// 34001 - 穿云箭
struct ChuanyunjianScript : SpellScript
{
	SpellCastResult OnCheckCast(Spell* spell, bool /*strict*/) const override
	{
		sLog.Out(LOG_SCRIPTS, LOG_LVL_MINIMAL, "[CYJ] OnCheckCast");
		Player* player = spell->m_caster ? spell->m_caster->ToPlayer() : nullptr;
		if (!player)
			return SPELL_FAILED_ERROR;

		// 检查主城区域
		uint32 zoneId = player->GetZoneId();
		for (uint32 z : FORBIDDEN_ZONES)
		{
			if (z == zoneId)
			{
				ChatHandler(player->GetSession()).SendSysMessage(LocText(player, "\xE6\x9C\xAC\xE5\x9C\xB0\xE5\x9B\xBE\xE7\xA6\x81\xE6\xAD\xA2\xE4\xBD\xBF\xE7\x94\xA8", "Cannot be used on this map"));
				return SPELL_FAILED_NOT_HERE;
			}
		}

		// 检查战场
		uint32 mapId = player->GetMapId();
		for (uint32 m : FORBIDDEN_MAPS)
		{
			if (m == mapId)
			{
				ChatHandler(player->GetSession()).SendSysMessage(LocText(player, "\xE6\x9C\xAC\xE5\x9C\xB0\xE5\x9B\xBE\xE7\xA6\x81\xE6\xAD\xA2\xE4\xBD\xBF\xE7\x94\xA8", "Cannot be used on this map"));
				return SPELL_FAILED_NOT_HERE;
			}
		}

		// 检查副本/团本（IsDungeon 已包含 Raid）
		if (player->GetMap()->IsDungeon())
		{
			ChatHandler(player->GetSession()).SendSysMessage(LocText(player, "\xE6\x9C\xAC\xE5\x9C\xB0\xE5\x9B\xBE\xE7\xA6\x81\xE6\xAD\xA2\xE4\xBD\xBF\xE7\x94\xA8", "Cannot be used on this map"));
			return SPELL_FAILED_NOT_HERE;
		}

		// 阵营判定
		uint32 team = player->GetTeamId();
		if (team > 1)
			return SPELL_FAILED_ERROR;

		// 同阵营已有记录
		if (g_arrowRecords[team].active && time(nullptr) < g_arrowRecords[team].expireTime)
		{
			ChatHandler(player->GetSession()).SendSysMessage(LocText(player, "\xE5\xBD\x93\xE5\x89\x8D\xE5\x8F\xB7\xE5\x8F\xAC\xE8\xBF\x98\xE6\x9C\xAA\xE7\xBB\x93\xE6\x9D\x9F\xEF\xBC\x8C\xE8\xAF\xB7\xE7\xA8\x8D\xE5\x90\x8E\xE5\x86\x8D\xE8\xAF\x95", "A rally is already in progress. Please try again later."));
			return SPELL_FAILED_NOT_READY;
		}

		return SPELL_CAST_OK;
	}

	bool OnEffectExecute(Spell* spell, SpellEffectIndex effIdx) const final
	{
		sLog.Out(LOG_SCRIPTS, LOG_LVL_MINIMAL, "[CYJ] OnEffectExecute effIdx=%d", (int)effIdx);
		if (effIdx != EFFECT_INDEX_0)
			return true;

		Player* player = spell->m_caster->ToPlayer();
		if (!player)
			return true;

		uint32 team = player->GetTeamId();
		if (team > 1)
			return true;

		g_arrowRecords[team].active = true;
		g_arrowRecords[team].team = team;
		g_arrowRecords[team].mapId = player->GetMapId();
		g_arrowRecords[team].x = player->GetPositionX();
		g_arrowRecords[team].y = player->GetPositionY();
		g_arrowRecords[team].z = player->GetPositionZ();
		g_arrowRecords[team].o = player->GetOrientation();
		g_arrowRecords[team].casterName = player->GetName();
		g_arrowRecords[team].expireTime = time(nullptr) + 120;

		std::string mapName;
		uint32 areaId = player->GetAreaId();
		sObjectMgr.GetAreaLocaleString(areaId, player->GetSession()->GetSessionDbLocaleIndex(), &mapName);
		if (mapName.empty())
		{
			areaId = player->GetZoneId();
			sObjectMgr.GetAreaLocaleString(areaId, player->GetSession()->GetSessionDbLocaleIndex(), &mapName);
		}
		if (mapName.empty())
			mapName = IsZhClient(player) ? "未知地图" : "Unknown Map";

		g_arrowRecords[team].mapName = mapName;

		bool const zh = IsZhClient(player);
		std::string factionName = zh
			? (team == 0 ? "\xE8\x81\x94\xE7\x9B\x9F" : "\xE9\x83\xA8\xE8\x90\xBD")
			: (team == 0 ? "Alliance" : "Horde");
		std::string msg;
		if (zh)
		{
			msg = std::string("|cffffd700")
				+ "\xE4\xB8\x80\xE6\x94\xAF\xE7\xA9\xBF\xE4\xBA\x91\xE7\xAE\xAD"
				+ "\xEF\xBC\x8C"
				+ "\xE5\x8D\x83\xE5\x86\x9B\xE4\xB8\x87\xE9\xA9\xAC\xE6\x9D\xA5\xE7\x9B\xB8\xE8\xA7\x81"
				+ "\xEF\xBC\x81"
				+ "\xE2\x80\x94\xE2\x80\x94"
				+ factionName
				+ "\xE7\x8E\xA9\xE5\xAE\xB6"
				+ player->GetName()
				+ "\xE5\x9C\xA8"
				+ mapName
				+ "\xE4\xBD\xBF\xE7\x94\xA8\xE4\xBA\x86\xE7\xA9\xBF\xE4\xBA\x91\xE7\xAE\xAD"
				+ "\xEF\xBC\x8C"
				+ "\xE8\xAF\xB7\xE9\x99\x84\xE8\xBF\x91\xE7\x9A\x84\xE7\x8E\xA9\xE5\xAE\xB6"
				+ "\xE6\x94\xAF\xE6\x8F\xB4"
				+ "\xEF\xBC\x8C"
				+ "\xE8\xBE\x93\xE5\x85\xA5"
				+ "\".going\""
				+ "\xE7\xAB\x8B\xE5\x8D\xB3\xE5\x93\x8D\xE5\xBA\x94\xE5\x8F\xB7\xE5\x8F\xAC"
				+ "\xEF\xBC\x8C"
				+ "\xE5\x8F\xB7\xE5\x8F\xAC\xE5\x80\x92\xE8\xAE\xA1\xE6\x97\xB6"
				+ "2"
				+ "\xE5\x88\x86\xE9\x92\x9F"
				+ "|r";
		}
		else
		{
			msg = std::string("|cffffd700") + "A single arrow pierces the clouds, ten thousand soldiers rally to you! -- "
				+ factionName + " player " + player->GetName() + " used a Cloud-Piercing Arrow in " + mapName
				+ ". Nearby players, type \".going\" to answer the call now! Rally countdown 2 minutes|r";
		}

		sWorld.SendWorldText(LANG_SYSTEMMESSAGE, msg.c_str());

		return true;
	}
};

SpellScript* GetScript_Chuanyunjian(SpellEntry const*)
{
	return new ChuanyunjianScript();
}

void AddSC_chuanyunjian()
{
	Script* newscript = new Script;
	newscript->Name = "spell_chuanyunjian";
	newscript->GetSpellScript = &GetScript_Chuanyunjian;
	newscript->RegisterSelf();
}