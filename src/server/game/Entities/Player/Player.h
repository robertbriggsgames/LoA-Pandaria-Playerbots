/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 */

#ifndef TRINITYCORE_PLAYER_H
#define TRINITYCORE_PLAYER_H

#include "Common.h"
#include "DatabaseEnvFwd.h"
#include "DBCEnums.h"
#include "Duration.h"
#include "EnumFlag.h"
#include "Item.h"
#include "LootMgr.h"
#include "ObjectGuid.h"
#include "ObjectGuidSequenceGenerator.h"
#include "Optional.h"
#include "PetDefines.h"
#include "QueryResult.h"
#include "SharedDefines.h"
#include "Timer.h"
#include "Unit.h"
#include "WorldSession.h"
#include "WorldSessionMgr.h"
#include "WorldObject.h"
#include "GroupReference.h"
#include "RBAC.h"
#include "ReputationMgr.h"
#include "SpellMgr.h"
#include "SpellInfo.h"
#include "VehicleDefines.h"
#include "Azerite/AzeriteEssence.h"
#include "BattlegroundDefines.h"
#include "ChatTextBuilder.h"
#include "CinematicMgr.h"
#include "ItemBonusMgr.h"
#include "Pet.h"
#include "PlayerDefines.h"
#include "QuestDef.h"
#include "SocialMgr.h"
#include "UnitAI.h"
#include "TradeData.h"
#include "WorldStateBuilder.h"
#include "DBCStructure.h"

#include <deque>
#include <list>
#include <map>
#include <mutex>
#include <set>
#include <shared_mutex>
#include <string>
#include <unordered_map>

class Spell;
class SkillStatusData;
struct ItemSetEffect;
struct ItemSetEffectEntry;
struct ItemSetEntry;
struct MountCapabilityEntry;
struct MountEntry;
struct MountTypeEntry;
struct SpellCastTargets;
struct TransportEntry;
struct WorldSafeLocsEntry;

class ArenaTeam;
class Battleground;
class BattlegroundQueue;
class Channel;
class Creature;
class DynamicObject;
class GameObject;
class InstanceSave;
class Item;
class Guild;
class Group;
class OutdoorPvP;
class Petition;
class Player;
class PlayerbotAI;
class Quest;
class SpellInfo;
class Unit;
class WorldPacket;
class WorldSession;

namespace WorldPackets
{
    namespace Character
    {
        struct PlayedTimeClient;
    }
}

extern SpellCastResult check_cast(SpellInfo const* spellInfo, Unit* caster, bool strict);

enum PlayerSpellState
{
    PLAYERSPELL_UNCHANGED = 0,
    PLAYERSPELL_CHANGED = 1,
    PLAYERSPELL_NEW = 2,
    PLAYERSPELL_REMOVED = 3
};

struct PlayerSpell
{
    PlayerSpellState state : 8;
    bool active : 1;
    bool dependent : 1;
    bool disabled : 1;
    bool favorite : 1;
};

struct PlayerTalent
{
    bool state;
    bool isFree;
    uint8 spec;
};

struct PlayerGlyph
{
    uint8 state;
    uint8 spec;
};

struct PlayerAuras
{
    uint32 spellId;
    uint8 effmask;
};

struct PlayerPosition
{
    PlayerPosition() : mapId(0), positionX(0.0f), positionY(0.0f), positionZ(0.0f), orientation(0.0f), transportGuid(0), transportOffsetX(0.0f), transportOffsetY(0.0f), transportOffsetZ(0.0f), transportOffsetO(0.0f), transportTime(0), vehicleSeatIndex(0) { }

    uint32 mapId;
    float positionX;
    float positionY;
    float positionZ;
    float orientation;

    uint64 transportGuid;
    float transportOffsetX;
    float transportOffsetY;
    float transportOffsetZ;
    float transportOffsetO;
    uint32 transportTime;
    uint8 vehicleSeatIndex;
};

struct PlayerInfo
{
    // existence checked by assert
    PlayerInfo(uint32 mapid, float x, float y, float z, float o, uint32 zoneid, uint32 areaid)
        : mapId(mapid), positionX(x), positionY(y), positionZ(z), orientation(o), zoneId(zoneid), areaId(areaid) { }

    uint32 mapId;
    float positionX;
    float positionY;
    float positionZ;
    float orientation;

    uint32 zoneId;
    uint32 areaId;
};

enum DrunkenState
{
    DRUNKEN_SOBER = 0,
    DRUNKEN_TIPSY = 1,
    DRUNKEN_DRUNK = 2,
    DRUNKEN_SMASHED = 3
};

// 2^n values for item update state flags
enum ItemUpdateState : uint8
{
    ITEM_UNCHANGED = 0,
    ITEM_CHANGED = 1,
    ITEM_NEW = 2,
    ITEM_REMOVED = 3
};

enum PlayerSlots : uint8
{
    PLAYER_SLOT_START = 0,
    PLAYER_SLOT_END = 192,

    // first slots as used by auto equipment features
    PLAYER_SLOT_FIRST_NORMAL_SLOT = 19,
    PLAYER_SLOT_LAST_NORMAL_SLOT = 38,

    // last 3 bags slots as used by auto equipment features
    PLAYER_SLOT_FIRST_SPECIAL_SLOT = 39,
    PLAYER_SLOT_LAST_SPECIAL_SLOT = 41,

    PLAYER_SLOT_END_MAX = 254
};

enum EquipmentSlots : uint8
{
    EQUIPMENT_SLOT_START = 0,

    EQUIPMENT_SLOT_HEAD = 0,
    EQUIPMENT_SLOT_NECK = 1,
    EQUIPMENT_SLOT_SHOULDERS = 2,
    EQUIPMENT_SLOT_BODY = 3,
    EQUIPMENT_SLOT_CHEST = 4,
    EQUIPMENT_SLOT_WAIST = 5,
    EQUIPMENT_SLOT_LEGS = 6,
    EQUIPMENT_SLOT_FEET = 7,
    EQUIPMENT_SLOT_WRISTS = 8,
    EQUIPMENT_SLOT_HANDS = 9,
    EQUIPMENT_SLOT_FINGER1 = 10,
    EQUIPMENT_SLOT_FINGER2 = 11,
    EQUIPMENT_SLOT_TRINKET1 = 12,
    EQUIPMENT_SLOT_TRINKET2 = 13,
    EQUIPMENT_SLOT_BACK = 14,
    EQUIPMENT_SLOT_MAINHAND = 15,
    EQUIPMENT_SLOT_OFFHAND = 16,
    EQUIPMENT_SLOT_RANGED = 17,
    EQUIPMENT_SLOT_TABARD = 18,

    EQUIPMENT_SLOT_END = 19
};

enum InventorySlots : uint8
{
    INVENTORY_SLOT_BAG_START = 19,
    INVENTORY_SLOT_BAG_END = 23,

    INVENTORY_SLOT_ITEM_START = 23,
    INVENTORY_SLOT_ITEM_END = 39,

    INVENTORY_SLOT_BANK_ITEM_START = 39,
    INVENTORY_SLOT_BANK_ITEM_END = 67,

    INVENTORY_SLOT_BANK_BAG_START = 67,
    INVENTORY_SLOT_BANK_BAG_END = 74,

    INVENTORY_SLOT_BUYBACK_START = 74,
    INVENTORY_SLOT_BUYBACK_END = 86,

    INVENTORY_SLOT_REAGENTBANK_ITEM_START = 86,
    INVENTORY_SLOT_REAGENTBANK_ITEM_END = 184,

    INVENTORY_SLOT_CHILD_EQUIPMENT_START = 184,
    INVENTORY_SLOT_CHILD_EQUIPMENT_END = 194,

    INVENTORY_SLOT_END = 194
};

enum BagSlots : uint8
{
    BAG_SLOT_BAG_START = 19,
    BAG_SLOT_BAG_END = 23
};

enum BankSlots : uint8
{
    BANK_SLOT_ITEM_START = 39,
    BANK_SLOT_ITEM_END = 67,

    BANK_SLOT_BAG_START = 67,
    BANK_SLOT_BAG_END = 74
};

enum BuyBackSlots : uint8
{
    BUYBACK_SLOT_START = 74,
    BUYBACK_SLOT_END = 86
};

enum ReagentBankSlots : uint8
{
    REAGENTBANK_SLOT_START = 86,
    REAGENTBANK_SLOT_END = 184
};

enum ChildEquipmentSlots : uint8
{
    CHILD_EQUIPMENT_SLOT_START = 184,
    CHILD_EQUIPMENT_SLOT_END = 194
};

enum TradeSlots : uint8
{
    TRADE_SLOT_COUNT = 6,

    TRADE_SLOT_TRADED_COUNT = 6,
    TRADE_SLOT_NONTRADED_COUNT = 1,

    TRADE_SLOT_TRADED_START = 0,
    TRADE_SLOT_TRADED_END = 6,

    TRADE_SLOT_NONTRADED_START = 6,
    TRADE_SLOT_NONTRADED_END = 7,

    TRADE_SLOT_INVALID = 255
};

enum MailSlots : uint8
{
    MAIL_SLOT_MAX = 12
};

enum EnchantmentSlot : uint8
{
    PERM_ENCHANTMENT_SLOT = 0,
    TEMP_ENCHANTMENT_SLOT = 1,
    SOCK_ENCHANTMENT_SLOT = 2,
    SOCK_ENCHANTMENT_SLOT_2 = 3,
    SOCK_ENCHANTMENT_SLOT_3 = 4,
    BONUS_ENCHANTMENT_SLOT = 5,
    PRISMATIC_ENCHANTMENT_SLOT = 6,
    MAX_ENCHANTMENT_SLOT = 7
};

enum ActionButtonUpdateState : uint8
{
    ACTIONBUTTON_UNCHANGED = 0,
    ACTIONBUTTON_CHANGED = 1,
    ACTIONBUTTON_NEW = 2,
    ACTIONBUTTON_DELETED = 3
};

enum ActionButtonType : uint8
{
    ACTION_BUTTON_SPELL = 0,
    ACTION_BUTTON_C = 1,
    ACTION_BUTTON_MACRO = 64,
    ACTION_BUTTON_ITEM = 128
};

enum CurrentSpellTypes : uint8
{
    CURRENT_MELEE_SPELL = 0,
    CURRENT_GENERIC_SPELL = 1,
    CURRENT_CHANNELED_SPELL = 2,
    CURRENT_AUTOREPEAT_SPELL = 3
};

enum DuelCompleteType : uint8
{
    DUEL_INTERRUPTED = 0,
    DUEL_WON = 1,
    DUEL_FLED = 2
};

enum TeleportToOptions : uint8
{
    TELE_TO_GM_MODE = 0x01,
    TELE_TO_NOT_LEAVE_TRANSPORT = 0x02,
    TELE_TO_NOT_LEAVE_COMBAT = 0x04,
    TELE_TO_NOT_UNSUMMON_PET = 0x08,
    TELE_TO_SPELL = 0x10,
    TELE_TO_SEAMLESS = 0x20
};

struct TeleportLocation
{
    uint32 mapid;
    float x;
    float y;
    float z;
    float o;
};

enum PlayerSaveMethod
{
    PLAYER_SAVE_METHOD_SAVE = 0,
    PLAYER_SAVE_METHOD_LOGOUT = 1,
    PLAYER_SAVE_METHOD_DELETE = 2,
    PLAYER_SAVE_METHOD_UPDATE = 3
};

enum PositionUpdateInfo
{
    UPDATE_VISION = 0,
    UPDATE_OVERRIDE = 1
};

// used in Player::loadFromDB
enum LoginQuery
{
    LOGIN_QUERY_LOAD = 0,
    LOGIN_QUERY_LOAD_GROUP = 1,
    LOGIN_QUERY_LOAD_INSTANCE = 2,
    LOGIN_QUERY_LOAD_HOME = 3,
    LOGIN_QUERY_LOAD_SPELLS = 4,
    LOGIN_QUERY_LOAD_QUEST_STATUS = 5,
    LOGIN_QUERY_LOAD_TALENTS = 6,
    LOGIN_QUERY_LOAD_GLYPHS = 7,
    LOGIN_QUERY_LOAD_ACTIONS = 8,
    LOGIN_QUERY_LOAD_AURAS = 9,
    LOGIN_QUERY_LOAD_MAILS = 10,
    LOGIN_QUERY_LOAD_BG_DATA = 11,
    LOGIN_QUERY_LOAD_BIND = 12,
    LOGIN_QUERY_LOAD_TRANSPORTS = 13,
    LOGIN_QUERY_LOAD_DECLINED_NAME = 14,
    LOGIN_QUERY_LOAD_CHAR_CREATE_INFO = 15,
    LOGIN_QUERY_LOAD_VOID_STORAGE = 16,
    LOGIN_QUERY_LOAD_GARRISON = 17,
    LOGIN_QUERY_LOAD_ACCOUNT_DATA = 18,
    LOGIN_QUERY_LOAD_PVP_DATA = 19,
    LOGIN_QUERY_LOAD_ARCHAEOLOGY = 20,
    LOGIN_QUERY_LOAD_AZERITE = 21,
    LOGIN_QUERY_LOAD_CORPSE = 22,
    LOGIN_QUERY_LOAD_SCENE = 23,
    LOGIN_QUERY_LOAD_BOUNTY = 24,
    LOGIN_QUERY_LOAD_QUEST_OBJECTIVES = 25,
    LOGIN_QUERY_LOAD_PVP_TALENT = 26,
    LOGIN_QUERY_LOAD_AZERITE_ESSENCE = 27,
    LOGIN_QUERY_LOAD_ITEM_BONUS = 28,
    LOGIN_QUERY_LOAD_PVP_RATING = 29,
    LOGIN_QUERY_LOAD_COVENANT = 30,
    LOGIN_QUERY_LOAD_WEEKLY_REWARD = 31,

    MAX_PLAYER_LOGIN_QUERY
};

enum TutorialFlag : uint8
{
    TUTORIAL_FLAG_WORLD_MAP_FRAME = 0,
    TUTORIAL_FLAG_LATE_NOTICE = 1,
    TUTORIAL_FLAG_XP_GAINED = 2,
    TUTORIAL_FLAG_PARTY_JOIN = 3,
    TUTORIAL_FLAG_AUTORUN = 4,
    TUTORIAL_FLAG_EQUIP_ITEM = 5,
    TUTORIAL_FLAG_MAINMENU = 6,
    TUTORIAL_FLAG_MOVEMENT_FRAME = 7,
    TUTORIAL_FLAG_BINDING_FRAME = 8,
    TUTORIAL_FLAG_BAGS_FRAME = 9,
    TUTORIAL_FLAG_COMBAT_FRAME = 10,
    TUTORIAL_FLAG_SPELLBOOK_FRAME = 11,
    TUTORIAL_FLAG_SPELLBOOK_TAB = 12,
    TUTORIAL_FLAG_SPELLBOOK_SKILLS = 13,
    TUTORIAL_FLAG_SPELLBOOK_GLYPHS = 14,
    TUTORIAL_FLAG_SPELLBOOK_TALENTS = 15,
    TUTORIAL_FLAG_SPELLBOOK_SPELLS = 16,
    TUTORIAL_FLAG_CHARACTER_FRAME = 17,
    TUTORIAL_FLAG_CHARACTER_FRAME_STATS = 18,
    TUTORIAL_FLAG_CHARACTER_FRAME_PERSONAL = 19,
    TUTORIAL_FLAG_CHARACTER_FRAME_REPUTATION = 20,
    TUTORIAL_FLAG_CHARACTER_FRAME_SKILLS = 21,
    TUTORIAL_FLAG_CHARACTER_FRAME_SPELLBOOK = 22,
    TUTORIAL_FLAG_CHARACTER_FRAME_PETS = 23,
    TUTORIAL_FLAG_CHARACTER_FRAME_ACHIEVEMENTS = 24,
    TUTORIAL_FLAG_CHARACTER_FRAME_QUESTLOG = 25,
    TUTORIAL_FLAG_CHARACTER_FRAME_SOCIAL = 26,
    TUTORIAL_FLAG_CHARACTER_FRAME_PVP = 27,
    TUTORIAL_FLAG_CHARACTER_FRAME_DUNGEON = 28,
    TUTORIAL_FLAG_CHARACTER_FRAME_RAID = 29,
    TUTORIAL_FLAG_CHARACTER_FRAME_LFG = 30,
    TUTORIAL_FLAG_CHARACTER_FRAME_LFR = 31
};

struct GlyphSlot
{
    uint32 id;
    uint32 type;
};

struct GlyphProperties
{
    uint32 id;
    uint32 spellId;
    uint32 glyphSlotFlags;
};

enum PlayerRestState
{
    REST_STATE_RESTED = 1,
    REST_STATE_NOT_R

... (content omitted due to length constraints in this tool call attempt)
