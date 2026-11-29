/*
* This file is part of the Legends of Azeroth Pandaria Project. See THANKS file for Copyright information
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
* with this program. If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef _PLAYER_H
#define _PLAYER_H

#include "DBCStores.h"
#include "GroupReference.h"
#include "MapReference.h"

#include "Item.h"
#include "PetDefines.h"
#include "PhaseMgr.h"
#include "PlayerTaxi.h"
#include "QuestDef.h"
#include "SpellMgr.h"
#include "Unit.h"
#include "Opcodes.h"
#include "WorldSession.h"
#include "ObjectMgr.h"
#include "SceneMgr.h"
#include "VignetteMgr.h"

#include <memory>
#include <string>
#include <vector>
#include <boost/dynamic_bitset.hpp>

struct AuctionQueryContext;
struct CreatureTemplate;
struct Mail;
struct ItemExtendedCostEntry;
struct TrainerSpell;
struct VendorItem;

class BattlePetMgr;
class CinematicMgr;
class Channel;
class CharacterCreateInfo;
class Creature;
class DynamicObject;
class Group;
class Guild;
class LootLockoutMap;
class OutdoorPvP;
class Pet;
class PhaseMgr;
class PlayerMenu;
class PlayerSocial;
class PlayerAchievementMgr;
class ReputationMgr;
class SpellCastTargets;
class UpdateMask;
class PlayerAI;
class SpellHistory;
class TradeData;

typedef std::deque<Mail*> PlayerMails;

#define PLAYER_MAX_SKILLS           128
enum SkillFieldOffset
{
    SKILL_ID_OFFSET = 0,
    SKILL_STEP_OFFSET = 64,
    SKILL_RANK_OFFSET = SKILL_STEP_OFFSET + 64,
    SUBSKILL_START_RANK_OFFSET = SKILL_RANK_OFFSET + 64,
    SKILL_MAX_RANK_OFFSET = SUBSKILL_START_RANK_OFFSET + 64,
    SKILL_MODIFIER_OFFSET = SKILL_MAX_RANK_OFFSET + 64,
    SKILL_TALENT_OFFSET = SKILL_MODIFIER_OFFSET + 64
};

#define PLAYER_MAX_DAILY_QUESTS     750
#define PLAYER_EXPLORED_ZONES_SIZE  200

struct ActionButtonPACKET
{
    uint32 id;
    uint32 type;
};

// Note: SPELLMOD_* values is aura types in fact
enum SpellModType
{
    SPELLMOD_FLAT = 107,                            // SPELL_AURA_ADD_FLAT_MODIFIER
    SPELLMOD_PCT = 108                             // SPELL_AURA_ADD_PCT_MODIFIER
};

// 2^n values, Player::m_isunderwater is a bitmask. These are Trinity internal values, they are never send to any client
enum PlayerUnderwaterState
{
    UNDERWATER_NONE = 0x00,
    UNDERWATER_INWATER = 0x01,             // terrain type is water and player is afflicted by it
    UNDERWATER_INLAVA = 0x02,             // terrain type is lava and player is afflicted by it
    UNDERWATER_INSLIME = 0x04,             // terrain type is lava and player is afflicted by it
    UNDERWATER_INDARKWATER = 0x08,             // terrain type is dark water and player is afflicted by it

    UNDERWATER_EXIST_TIMERS = 0x10
};

enum BuyBankSlotResult
{
    ERR_BANKSLOT_FAILED_TOO_MANY = 0,
    ERR_BANKSLOT_INSUFFICIENT_FUNDS = 1,
    ERR_BANKSLOT_NOTBANKER = 2,
    ERR_BANKSLOT_OK = 3
};

enum AttackSwingResult : int32
{
    ATTACKSWING_DONT_REPORT   = -1, // Don't send to client in HandleAttackSwingOpcode
    ATTACKSWING_NOT_IN_RANGE  = 0,
    ATTACKSWING_BAD_FACING    = 1,
    ATTACKSWING_DEAD_TARGET   = 2,
    ATTACKSWING_CANNOT_ATTACK = 3
};

enum PlayerSpellState
{
    PLAYERSPELL_UNCHANGED = 0,
    PLAYERSPELL_CHANGED = 1,
    PLAYERSPELL_NEW = 2,
    PLAYERSPELL_REMOVED = 3,
    PLAYERSPELL_TEMPORARY = 4
};

struct PlayerSpell
{
    PlayerSpellState state : 8;
    bool active : 1;                             // show in spellbook
    bool dependent : 1;                             // learned as result another spell learn, skill grow, quest reward, etc
    bool disabled : 1;                             // first rank has been learned in result talent learn but currently talent unlearned, save max learned ranks
};

struct PlayerTalent
{
    PlayerSpellState state : 8;
    uint8 spec : 8;
};

extern uint32 const MasterySpells [MAX_CLASSES];

enum TalentTree // talent tabs
{
    TALENT_TREE_WARRIOR_ARMS = 746,
    TALENT_TREE_WARRIOR_FURY = 815,
    TALENT_TREE_WARRIOR_PROTECTION = 845,
    TALENT_TREE_PALADIN_HOLY = 831,
    TALENT_TREE_PALADIN_PROTECTION = 839,
    TALENT_TREE_PALADIN_RETRIBUTION = 855,
    TALENT_TREE_HUNTER_BEAST_MASTERY = 811,
    TALENT_TREE_HUNTER_MARKSMANSHIP = 807,
    TALENT_TREE_HUNTER_SURVIVAL = 809,
    TALENT_TREE_ROGUE_ASSASSINATION = 182,
    TALENT_TREE_ROGUE_COMBAT = 181,
    TALENT_TREE_ROGUE_SUBTLETY = 183,
    TALENT_TREE_PRIEST_DISCIPLINE = 760,
    TALENT_TREE_PRIEST_HOLY = 813,
    TALENT_TREE_PRIEST_SHADOW = 795,
    TALENT_TREE_DEATH_KNIGHT_BLOOD = 398,
    TALENT_TREE_DEATH_KNIGHT_FROST = 399,
    TALENT_TREE_DEATH_KNIGHT_UNHOLY = 400,
    TALENT_TREE_SHAMAN_ELEMENTAL = 261,
    TALENT_TREE_SHAMAN_ENHANCEMENT = 263,
    TALENT_TREE_SHAMAN_RESTORATION = 262,
    TALENT_TREE_MAGE_ARCANE = 799,
    TALENT_TREE_MAGE_FIRE = 851,
    TALENT_TREE_MAGE_FROST = 823,
    TALENT_TREE_WARLOCK_AFFLICTION = 871,
    TALENT_TREE_WARLOCK_DEMONOLOGY = 867,
    TALENT_TREE_WARLOCK_DESTRUCTION = 865,
    TALENT_TREE_DRUID_BALANCE = 752,
    TALENT_TREE_DRUID_FERAL_COMBAT = 750,
    TALENT_TREE_DRUID_RESTORATION = 748,
    TALENT_TREE_MONK_BREWMASTER = 268,
    TALENT_TREE_MONK_MISTWEAVER = 270,
    TALENT_TREE_MONK_WINDWALKER = 269
};

enum class SpellModDropPhase : int32
{
    OnSpellFinish,
    OnCast,
};

// Spell modifier (used for modify other spells)
struct SpellModifier
{
    SpellModifier(Aura* aura = nullptr, AuraEffect* eff = nullptr)
        : ownerAura(aura), effect(eff) { }

    SpellModOp   op = SPELLMOD_DAMAGE;
    SpellModType type = SPELLMOD_FLAT;
    int16 charges = 0;
    float value = 0.0f;
    flag128 mask;
    uint32 spellId = 0;
    Aura* const ownerAura;
    AuraEffect* const effect;
    SpellModDropPhase dropPhase = SpellModDropPhase::OnSpellFinish;
};

enum PlayerCurrencyState
{
    PLAYERCURRENCY_UNCHANGED = 0,
    PLAYERCURRENCY_CHANGED = 1,
    PLAYERCURRENCY_NEW = 2,
    PLAYERCURRENCY_REMOVED = 3     //not removed just set count == 0
};

struct PlayerCurrency
{
    PlayerCurrencyState state;
    uint32 totalCount;
    uint32 weekCount;
    uint32 seasonCount;
    uint8 flags;
};

typedef std::unordered_map<uint32, PlayerTalent*> PlayerTalentMap;
typedef std::unordered_map<uint32, PlayerSpell*> PlayerSpellMap;
typedef std::list<SpellModifier*> SpellModList;
typedef std::unordered_map<uint32, PlayerCurrency> PlayerCurrenciesMap;

typedef std::list<uint64> WhisperListContainer;

/// Maximum number of CompactUnitFrames profiles
#define MAX_CUF_PROFILES 5

/// Bit index used in the many bool options of CompactUnitFrames
enum CUFBoolOptions
{
    CUF_KEEP_GROUPS_TOGETHER,
    CUF_DISPLAY_PETS,
    CUF_DISPLAY_MAIN_TANK_AND_ASSIST,
    CUF_DISPLAY_HEAL_PREDICTION,
    CUF_DISPLAY_AGGRO_HIGHLIGHT,
    CUF_DISPLAY_ONLY_DISPELLABLE_DEBUFFS,
    CUF_DISPLAY_POWER_BAR,
    CUF_DISPLAY_BORDER,
    CUF_USE_CLASS_COLORS,
    CUF_DISPLAY_NON_BOSS_DEBUFFS,
    CUF_DISPLAY_HORIZONTAL_GROUPS,
    CUF_LOCKED,
    CUF_SHOWN,
    CUF_AUTO_ACTIVATE_2_PLAYERS,
    CUF_AUTO_ACTIVATE_3_PLAYERS,
    CUF_AUTO_ACTIVATE_5_PLAYERS,
    CUF_AUTO_ACTIVATE_10_PLAYERS,
    CUF_AUTO_ACTIVATE_15_PLAYERS,
    CUF_AUTO_ACTIVATE_25_PLAYERS,
    CUF_AUTO_ACTIVATE_40_PLAYERS,
    CUF_AUTO_ACTIVATE_SPEC_1,
    CUF_AUTO_ACTIVATE_SPEC_2,
    CUF_AUTO_ACTIVATE_PVP,
    CUF_AUTO_ACTIVATE_PVE,
    CUF_UNK_145,
    CUF_UNK_156,
    CUF_UNK_157,

    // The unks is _LOCKED and _SHOWN and _DYNAMIC, unknown order

    CUF_BOOL_OPTIONS_COUNT,
};

/// Represents a CompactUnitFrame profile
struct CUFProfile
{
    CUFProfile() : ProfileName(), BoolOptions() // might want to change default value for options
    {
        FrameHeight = 0;
        FrameWidth = 0;
        SortBy = 0;
        HealthText = 0;
        Unk146 = 0;
        Unk147 = 0;
        Unk148 = 0;
        Unk150 = 0;
        Unk152 = 0;
        Unk154 = 0;
    }

    CUFProfile(const std::string& name, uint16 frameHeight, uint16 frameWidth, uint8 sortBy, uint8 healthText, uint32 boolOptions,
               uint8 unk146, uint8 unk147, uint8 unk148, uint16 unk150, uint16 unk152, uint16 unk154)
               : ProfileName(name), BoolOptions((int) boolOptions)
    {
        FrameHeight = frameHeight;
        FrameWidth = frameWidth;
        SortBy = sortBy;
        HealthText = healthText;
        Unk146 = unk146;
        Unk147 = unk147;
        Unk148 = unk148;
        Unk150 = unk150;
        Unk152 = unk152;
        Unk154 = unk154;
    }

    std::string ProfileName;
    uint16 FrameHeight;
    uint16 FrameWidth;
    uint8 SortBy;
    uint8 HealthText;

    // LeftAlign, TopAlight, BottomAllign (unk order)
    uint8 Unk146;
    uint8 Unk147;
    uint8 Unk148;

    // LeftOffset, TopOffset and BottomOffset (unk order)
    uint16 Unk150;
    uint16 Unk152;
    uint16 Unk154;

    std::bitset<CUF_BOOL_OPTIONS_COUNT> BoolOptions;

    // More fields can be added to BoolOptions without changing DB schema (up to 32, currently 27)
};

struct SpellCooldown
{
    TimeValue end;
    uint32 itemid;
};

typedef std::map<uint32, SpellCooldown> SpellCooldowns;
typedef std::list<uint32> SpellCooldownToRemove;
typedef std::unordered_map<uint32 /*instanceId*/, time_t/*releaseTime*/> InstanceTimeMap;

enum TrainerSpellState
{
    TRAINER_SPELL_GRAY = 0,
    TRAINER_SPELL_GREEN = 1,
    TRAINER_SPELL_RED = 2,
    TRAINER_SPELL_GREEN_DISABLED = 10                       // custom value, not send to client: formally green but learn not allowed
};

enum ActionButtonUpdateState
{
    ACTIONBUTTON_UNCHANGED = 0,
    ACTIONBUTTON_CHANGED = 1,
    ACTIONBUTTON_NEW = 2,
    ACTIONBUTTON_DELETED = 3
};

enum ActionButtonType
{
    ACTION_BUTTON_SPELL = 0x00,
    ACTION_BUTTON_C = 0x01,                         // click?
    ACTION_BUTTON_EQSET = 0x20,
    ACTION_BUTTON_DROPDOWN = 0x30,
    ACTION_BUTTON_MACRO = 0x40,
    ACTION_BUTTON_CMACRO = ACTION_BUTTON_C | ACTION_BUTTON_MACRO,
    ACTION_BUTTON_ITEM = 0x80
};

enum ReputationSource
{
    REPUTATION_SOURCE_KILL,
    REPUTATION_SOURCE_QUEST,
    REPUTATION_SOURCE_DAILY_QUEST,
    REPUTATION_SOURCE_WEEKLY_QUEST,
    REPUTATION_SOURCE_MONTHLY_QUEST,
    REPUTATION_SOURCE_REPEATABLE_QUEST,
    REPUTATION_SOURCE_SPELL
};

#define ACTION_BUTTON_ACTION(X) (uint32(X) & 0x00FFFFFF)
#define ACTION_BUTTON_TYPE(X)   ((uint32(X) & 0xFF000000) >> 24)
#define MAX_ACTION_BUTTON_ACTION_VALUE (0x00FFFFFF+1)

struct ActionButton
{
    ActionButton() : packedData(0), uState(ACTIONBUTTON_NEW)
    { }

    uint32 packedData;
    ActionButtonUpdateState uState;

    // helpers
    ActionButtonType GetType() const
    {
        return ActionButtonType(ACTION_BUTTON_TYPE(packedData));
    }
    uint32 GetAction() const
    {
        return ACTION_BUTTON_ACTION(packedData);
    }
    void SetActionAndType(uint32 action, ActionButtonType type)
    {
        uint32 newData = action | (uint32(type) << 24);
        if (newData != packedData || uState == ACTIONBUTTON_DELETED)
        {
            packedData = newData;
            if (uState != ACTIONBUTTON_NEW)
                uState = ACTIONBUTTON_CHANGED;
        }
    }
};

#define  MAX_ACTION_BUTTONS 132                             //checked in 3.2.0

typedef std::map<uint8, ActionButton> ActionButtonList;

struct PvPInfo
{
    bool IsHostile = false;
    bool IsInHostileArea = false;       // Marks if player is in an area which forces PvP flag
    bool IsInNoPvPArea = false;         // Marks if player is in a sanctuary or friendly capital city
    bool IsInFFAPvPArea = false;        // Marks if player is in an FFAPvP area (such as Gurubashi Arena)
    TimeValue OffTime;                  // Time when pvp timer will disappear on the client
    TimeValue LastPvPTime;              // Time when the player had last pvp action
};

struct DuelInfo
{
    DuelInfo() : initiator(NULL), opponent(NULL), startTimer(0), startTime(0), outOfBound(0), isMounted(false)
    { }

    Player* initiator;
    Player* opponent;
    time_t startTimer;
    time_t startTime;
    time_t outOfBound;
    bool isMounted;
};

struct Areas
{
    uint32 areaID;
    uint32 areaFlag;
    float x1;
    float x2;
    float y1;
    float y2;
};

#define MAX_RUNES       6

enum RuneReadiness
{
    RUNE_READINESS_FULL = 10000,
    RUNE_READINESS_MISS = RUNE_READINESS_FULL - 1500     // cooldown applied on runes when the spell misses
};

enum RuneType
{
    RUNE_BLOOD = 0,
    RUNE_UNHOLY = 1,
    RUNE_FROST = 2,
    RUNE_DEATH = 3,
    NUM_RUNE_TYPES = 4
};

enum class RuneState
{
    Ready,
    PenaltyCooldown,
    NormalCooldown,
    FullyDepleted
};

struct RuneInfo
{
    uint8 BaseRune = 0,
    uint8 CurrentRune = 0,
    uint32 Readiness = RUNE_READINESS_FULL,
    RuneState State = RuneState::Ready,
    uint32 SpellId = 0,
    bool Permanently = false;
};

struct Runes
{
    RuneInfo runes [MAX_RUNES];
    uint8 runeState;                                        // mask of available runes
    uint8 lastUsedRuneMask;

    void SetRuneState(uint8 index, bool set = true)
    {
        if (set)
            runeState |= (1 << index);                      // usable
        else
            runeState &= ~(1 << index);                     // on cooldown
    }
};

struct EnchantDuration
{
    EnchantDuration() : item(NULL), slot(MAX_ENCHANTMENT_SLOT), leftduration(0)
    { };
    EnchantDuration(Item* _item, EnchantmentSlot _slot, uint32 _leftduration) : item(_item), slot(_slot),
        leftduration(_leftduration)
    {
        ASSERT(item);
    };

    Item* item;
    EnchantmentSlot slot;
    uint32 leftduration;
};

typedef std::list<EnchantDuration> EnchantDurationList;
typedef std::list<Item*> ItemDurationList;

enum DrunkenState
{
    DRUNKEN_SOBER = 0,
    DRUNKEN_TIPSY = 1,
    DRUNKEN_DRUNK = 2,
    DRUNKEN_SMASHED = 3
};

#define MAX_DRUNKEN   4

enum PlayerFlags
{
    PLAYER_FLAGS_GROUP_LEADER = 0x00000001,
    PLAYER_FLAGS_AFK = 0x00000002,
    PLAYER_FLAGS_DND = 0x00000004,
    PLAYER_FLAGS_GM = 0x00000008,
    PLAYER_FLAGS_GHOST = 0x00000010,
    PLAYER_FLAGS_RESTING = 0x00000020,
    PLAYER_FLAGS_UNK6 = 0x00000040,
    PLAYER_FLAGS_UNK7 = 0x00000080,
    PLAYER_FLAGS_CONTESTED_PVP = 0x00000100,
    PLAYER_FLAGS_IN_PVP = 0x00000200,
    PLAYER_FLAGS_HIDE_HELM = 0x00000400,
    PLAYER_FLAGS_HIDE_CLOAK = 0x00000800,
    PLAYER_FLAGS_PLAYED_LONG_TIME = 0x00001000,
    PLAYER_FLAGS_PLAYED_TOO_LONG = 0x00002000,
    PLAYER_FLAGS_IS_OUT_OF_BOUNDS = 0x00004000,
    PLAYER_FLAGS_DEVELOPER = 0x00008000,
    PLAYER_FLAGS_UNK16 = 0x00010000,
    PLAYER_FLAGS_TAXI_BENCHMARK = 0x00020000,
    PLAYER_FLAGS_PVP_TIMER = 0x00040000,
    PLAYER_FLAGS_UBER = 0x00080000,
    PLAYER_FLAGS_UNK20 = 0x00100000,
    PLAYER_FLAGS_UNK21 = 0x00200000,
    PLAYER_FLAGS_COMMENTATOR2 = 0x00400000,
    PLAYER_FLAGS_ALLOW_ONLY_ABILITY = 0x00800000,
    PLAYER_FLAGS_BATTLE_PET_ENABLED = 0x01000000,
    PLAYER_FLAGS_NO_XP_GAIN = 0x02000000,
    PLAYER_FLAGS_UNK26 = 0x04000000,
    PLAYER_FLAGS_AUTO_DECLINE_GUILD = 0x08000000,
    PLAYER_FLAGS_GUILD_LEVEL_ENABLED = 0x10000000,
    PLAYER_FLAGS_VOID_UNLOCKED = 0x20000000,
    PLAYER_FLAGS_UNK30 = 0x40000000,
    PLAYER_FLAGS_UNK31 = 0x80000000
};

#define KNOWN_TITLES_SIZE   4
#define MAX_TITLE_INDEX     (KNOWN_TITLES_SIZE * 64)

enum PlayerFieldByteFlags
{
    PLAYER_FIELD_BYTE_TRACK_STEALTHED = 0x00000002,
    PLAYER_FIELD_BYTE_RELEASE_TIMER = 0x00000008,
    PLAYER_FIELD_BYTE_NO_RELEASE_WINDOW = 0x00000010
};

enum PlayerFieldByte2Flags
{
    PLAYER_FIELD_BYTE2_NONE = 0x00,
    PLAYER_FIELD_BYTE2_STEALTH = 0x20,
    PLAYER_FIELD_BYTE2_INVISIBILITY_GLOW = 0x40
};

enum MirrorTimerType
{
    FATIGUE_TIMER = 0,
    BREATH_TIMER = 1,
    FIRE_TIMER = 2 // feign death
};
#define MAX_TIMERS      3
#define DISABLED_MIRROR_TIMER   -1

enum PlayerExtraFlags
{
    PLAYER_EXTRA_GM_ON = 0x0001,
    PLAYER_EXTRA_ACCEPT_WHISPERS = 0x0004,
    PLAYER_EXTRA_TAXICHEAT = 0x0008,
    PLAYER_EXTRA_GM_INVISIBLE = 0x0010,
    PLAYER_EXTRA_GM_CHAT = 0x0020,

    PLAYER_EXTRA_PVP_DEATH = 0x0100
};

enum AtLoginFlags
{
    AT_LOGIN_NONE               = 0x00,
    AT_LOGIN_RENAME             = 0x01,
    AT_LOGIN_RESET_SPELLS       = 0x02,
    AT_LOGIN_RESET_TALENTS      = 0x04,
    AT_LOGIN_CUSTOMIZE          = 0x08,
    AT_LOGIN_RESET_PET_TALENTS  = 0x10,
    AT_LOGIN_FIRST              = 0x20,
    AT_LOGIN_CHANGE_FACTION     = 0x40,
    AT_LOGIN_CHANGE_RACE        = 0x80,
    AT_LOGIN_LEARN_CLASS_SPELLS = 0x100,
    AT_LOGIN_POST_AUTOTRANSFER  = 0x200,
    AT_LOGIN_RESURRECT          = 0x400,
};

typedef std::map<uint32, QuestStatusData> QuestStatusMap;
typedef std::map<uint32, uint32> QuestObjectiveStatusMap;
typedef std::set<uint32> RewardedQuestSet;

typedef std::map<uint32, bool> QuestStatusSaveMap;

#define QUESTS_COMPLETED_BITS_SIZE 2048

enum QuestSlotOffsets
{
    QUEST_ID_OFFSET = 0,
    QUEST_STATE_OFFSET = 1,
    QUEST_COUNTS_OFFSET = 2,
    QUEST_TIME_OFFSET = 14
};

#define MAX_QUEST_COUNTS 24
#define MAX_QUEST_OFFSET 15

enum QuestSlotStateMask
{
    QUEST_STATE_NONE = 0x0000,
    QUEST_STATE_COMPLETE = 0x0001,
    QUEST_STATE_FAIL = 0x0002
};

enum SkillUpdateState
{
    SKILL_UNCHANGED = 0,
    SKILL_CHANGED = 1,
    SKILL_NEW = 2,
    SKILL_DELETED = 3
};

struct SkillStatusData
{
    SkillStatusData(uint8 _pos, SkillUpdateState _uState) : pos(_pos), uState(_uState)
    { }
    uint8 pos;
    SkillUpdateState uState;
};

typedef std::unordered_map<uint32, SkillStatusData> SkillStatusMap;

class Quest;
class Spell;
class Item;
class WorldSession;

enum PlayerSlots
{
    PLAYER_SLOT_START = 0,
    PLAYER_SLOT_END = 86,
    PLAYER_SLOTS_COUNT = (PLAYER_SLOT_END - PLAYER_SLOT_START)
};

#define INVENTORY_SLOT_BAG_0    255

enum EquipmentSlots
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

enum InventorySlots
{
    INVENTORY_SLOT_BAG_START = 19,
    INVENTORY_SLOT_BAG_END = 23,

    INVENTORY_SLOT_ITEM_START = 23,
    INVENTORY_SLOT_ITEM_END = 47,

    INVENTORY_SLOT_BAG_00 = 255,

    BANK_SLOT_ITEM_START = 47,
    BANK_SLOT_ITEM_END = 75,

    BANK_SLOT_BAG_START = 75,
    BANK_SLOT_BAG_END = 82,

    BUYBACK_SLOT_START = 82,
    BUYBACK_SLOT_END = 94
};

enum BankSlots
{
    BANK_SLOT_BAG_START = 19,
    BANK_SLOT_BAG_END = 23,

    BANK_SLOT_ITEM_START = 23,
    BANK_SLOT_ITEM_END = 51,

    BANK_SLOT_BAG_00 = 255,

    BANK_SLOT_ITEM_START_2 = 51,
    BANK_SLOT_ITEM_END_2 = 75,

    BANK_SLOT_BAG_START_2 = 75,
    BANK_SLOT_BAG_END_2 = 82,
};

#define MAX_GUILD_BANK_TAB          6
#define MAX_GUILD_BANK_SLOTS        98

enum EquipmentSetUpdateState
{
    EQUIPMENT_SET_UNCHANGED = 0,
    EQUIPMENT_SET_CHANGED = 1,
    EQUIPMENT_SET_NEW = 2,
    EQUIPMENT_SET_DELETED = 3,
};

struct EquipmentSet
{
    EquipmentSet() : Guid(0), IgnoreMask(0), State(EQUIPMENT_SET_NEW)
    {
        for (uint8 i = 0; i < EQUIPMENT_SLOT_END; i++)
            Items[i] = 0;
    }

    uint64 Guid;
    std::string Name;
    std::string IconName;
    uint32 IgnoreMask;
    uint32 State;
    uint32 Items[EQUIPMENT_SLOT_END];
};

typedef std::map<uint8, EquipmentSet> EquipmentSets;

enum PlayerLoginFlag
{
    PLAYER_LOGIN_FIRST = 0x1,
    PLAYER_LOGIN_RESET_SPELLS = 0x2,
    PLAYER_LOGIN_RESET_TALENTS = 0x4,
    PLAYER_LOGIN_COMPLETE = 0x8,
    PLAYER_LOGIN_ALL = PLAYER_LOGIN_FIRST | PLAYER_LOGIN_RESET_SPELLS | PLAYER_LOGIN_RESET_TALENTS | PLAYER_LOGIN_COMPLETE
};

enum LogoutCancelReason
{
    LOGOUT_CANCEL_NO_REASON = 0,
    LOGOUT_CANCEL_COMBAT = 1,
    LOGOUT_CANCEL_DEAD = 2,
    LOGOUT_CANCEL_IN_COMBAT = 3,
    LOGOUT_CANCEL_IN_FLIGHT = 4,
    LOGOUT_CANCEL_UNDERWATER = 5,
    LOGOUT_CANCEL_IN_VEHICLE = 6,
    LOGOUT_CANCEL_IN_VEHICLE2 = 7,
    LOGOUT_CANCEL_IN_VEHICLE3 = 8,
    LOGOUT_CANCEL_IN_VEHICLE4 = 9,
    LOGOUT_CANCEL_IN_VEHICLE5 = 10,
    LOGOUT_CANCEL_IN_VEHICLE6 = 11,
    LOGOUT_CANCEL_IN_VEHICLE7 = 12,
    LOGOUT_CANCEL_UNDERWATER2 = 13,
    LOGOUT_CANCEL_UNDERWATER3 = 14,
    LOGOUT_CANCEL_UNDERWATER4 = 15,
    LOGOUT_CANCEL_UNDERWATER5 = 16,
    LOGOUT_CANCEL_UNDERWATER6 = 17,
    LOGOUT_CANCEL_IN_BATTLEGROUND = 18,
    LOGOUT_CANCEL_UNK_19 = 19,
    LOGOUT_CANCEL_IN_ARENA = 20,
    LOGOUT_CANCEL_IN_ARENA2 = 21,
    LOGOUT_CANCEL_IN_ARENA3 = 22,
    LOGOUT_CANCEL_IN_ARENA4 = 23,
    LOGOUT_CANCEL_IN_ARENA5 = 24,
    LOGOUT_CANCEL_IN_DUEL = 25
};

enum RestType
{
    REST_TYPE_NO = 0,
    REST_TYPE_IN_TAVERN = 1,
    REST_TYPE_IN_CITY = 2
};

// 7.3.0.24461 (1060361)
enum PlayedTimeIndex
{
    PLAYED_TIME_TOTAL = 0,
    PLAYED_TIME_LEVEL = 1,
    PLAYED_TIME_SESSION = 2,

    PLAYED_TIME_MAX
};

// 7.3.0.24461 (1060361)
enum PlayedTimePrint
{
    PLAYED_TIME_PRINT_TOTAL = 0,
    PLAYED_TIME_PRINT_LEVEL = 1,

    PLAYED_TIME_PRINT_MAX
};

enum PlayerRestState
{
    REST_STATE_RESTED = 0x01,
    REST_STATE_NORMAL = 0x02,
    REST_STATE_RAF_LINKED = 0x04
};

// structure to store social status
struct FriendInfo
{
    FriendInfo() : Status(FRIEND_STATUS_OFFLINE), Note(), Name(), Area(0), Level(0), Class(0)
    { }
    FriendInfo(uint8 status, uint32 area, uint32 level, uint32 _class)
        : Status(status), Note(), Name(), Area(area), Level(level), Class(_class)
    { }

    uint8 Status;
    std::string Note;
    std::string Name;
    uint32 Area;
    uint32 Level;
    uint32 Class;
};

// KOS status for players
struct KOSInfo
{
    KOSInfo() : KOS(false), KOSReason(), DateToOut(), /*KOSMultiKilledCount(0),*/ Skill(0)
    { }
    KOSInfo(uint32 skill) : KOS(true), KOSReason(), DateToOut(), /*KOSMultiKilledCount(0),*/ Skill(skill)
    { }

    bool KOS;
    std::string KOSReason;
    std::string DateToOut;
    // uint16 KOSMultiKilledCount;
    uint16 Skill;
};

enum IgnoreStatus
{
    IGNORE_STATUS_OFFLINE = 0,
    IGNORE_STATUS_ONLINE = 1,
};

struct IgnoreInfo
{
    IgnoreInfo() : GUID(0), Flags(IGNORE_STATUS_OFFLINE), Note()
    { }

    uint64 GUID;
    uint8 Flags;
    std::string Note;
};

typedef std::set<uint64> IgnoreListContainer;

// Player for caster information
struct SpellModOwnerInfo
{
    SpellModOwnerInfo() : GUID(0), Modifiers(), Locked(false)
    { }

    uint64 GUID;
    SpellModList Modifiers;
    bool Locked;
};

typedef std::unordered_map<uint64, SpellModOwnerInfo> SpellModOwnerList;

typedef std::map<uint64, uint64> EquipmentSetInfoMap;
typedef std::map<uint64, uint64> WardrobeSetInfoMap;
typedef std::unordered_set<uint32> InstanceIdsList;
typedef std::unordered_set<uint32> QuestIdsList;
typedef std::list<Item*> ItemSetItems;

enum TeleportToOptions
{
    TELE_TO_GM_MODE = 0x01,
    TELE_TO_NOT_LEAVE_TRANSPORT = 0x02,
    TELE_TO_NOT_LEAVE_COMBAT = 0x04,
    TELE_TO_NOT_UNSUMMON_PET = 0x08,
    TELE_TO_SPELL = 0x10,
};

enum Team
{
    HORDE = 67,
    ALLIANCE = 469,
    PANDAREN_NEUTRAL = 1249,
};

enum Dracthyr
{
    DRACTHYR_ALLIANCE = ALLIANCE,
    DRACTHYR_HORDE = HORDE
};

enum PlayerDelayedOperations
{
    DELAYED_RESURRECT_PLAYER = 0x01,
    DELAYED_SAVE_PLAYER = 0x02,
    DELAYED_SPELL_CAST_DESERTER = 0x04,
    DELAYED_SPELL_CAST_DELAYED = 0x08,
    DELAYED_END = 0x10
};

enum PlayerDelayedOperations2
{
    DELAYED2_NONE = 0x0,
    DELAYED2_RESURRECT_PLAYER = 0x01,
};

typedef std::map<uint32, time_t> OnlineTimeMap;
typedef std::map<uint32, uint32> ZonesItemCountMap;
typedef std::map<uint32, uint32> WorldQuestMap;
typedef std::map<uint32, uint32> WeeklyQuestMap;

typedef std::unordered_map<uint8, std::map<uint32, uint32> > BloodBoundItemList;

typedef std::set<uint64> AFKDataList;

typedef std::unordered_map<uint32, uint32> ItemLevelUpgradeDataMap;

typedef std::unordered_map<uint32, time_t> MountCooldownMap;

typedef std::unordered_map<uint8, uint8> LevelUpAbilityMap;

typedef std::map<uint64, std::list<uint32> > DelayedSpellList;

typedef std::unordered_map<uint32, uint32> TutorialDataMap;

typedef std::set<uint32> PhaseIdSet;

typedef std::set<uint32> PhaseSpellIdSet;

typedef std::set<uint32> PhaseAuraIdSet;

typedef std::vector<uint8> PhaseInfo;

enum class PlayerDelayedPacket : uint8
{
    ClearGroup = 0,
    UpdateComboPoints = 1,
    SetCurrency = 2,
    SendPetSlotsInfo = 3,
    SendPetList = 4,
    SendVoidStorageUnlock = 5,
    SendVoidStorageSlotsUpdate = 6,
    ReCheckZone = 7
};

enum ResurrectionState
{
    RESURRECTION_STATE_NONE = 0,
    RESURRECTION_STATE_SPELL = 1,
    RESURRECTION_STATE_BONUS = 2,
};

enum SplineFlags
{
    SPLINEFLAG_PATH = 0x01,
    SPLINEFLAG_FLYING = 0x02,
    SPLINEFLAG_FALLING = 0x04,
};

enum TeleportLocation
{
    TELEPORT_LOCATION_HOMEBIND = 0,
    TELEPORT_LOCATION_BATTLEGROUND = 1,
    TELEPORT_LOCATION_SPELL = 2,
};

enum TaximaskNodeFlags
{
    TAXI_FLAG_NONEXISTENT = 0x00,
    TAXI_FLAG_EXISTS = 0x01,
    TAXI_FLAG_LEARNED = 0x02,
    TAXI_FLAG_UNK = 0x04,
};

typedef std::vector<uint32> TaxiMask;

typedef std::map<uint32, uint32> SpellsRewSpellMap;

typedef std::map<uint32, uint32> SpellCooldownOpts;

typedef std::unordered_map<uint32, uint64> lfg_disable_type_lost;

typedef std::vector<std::pair<uint64, uint32> > PetSummonsLastSlot;

typedef std::vector<std::pair<uint32, uint32> > DifficultyResetTime;

typedef std::vector<std::pair<uint32, std::pair<uint32, uint32> > > BonusLoot;

typedef std::vector<std::pair<uint32, std::pair<uint64, uint32> > > BonusLootData;

typedef std::map<uint8, int32> SpecializationSpellsMap;

typedef std::set<uint32> PlayerTimeBonusLoots;

typedef std::set<uint32> PlayerTimeFateLoots;

enum CharDeleteMethod
{
    CHAR_DELETE_REMOVE = 0,
    CHAR_DELETE_UNLINK = 1
};

struct PlayerInfo
{
    PlayerInfo() : levelInfo(NULL) { }
    PlayerInfo(PlayerInfo const& x);
    PlayerInfo& operator=(PlayerInfo const& x);

    ~PlayerInfo();

    uint32 mapId;
    uint32 areaId;
    float positionX;
    float positionY;
    float positionZ;
    float orientation;

    uint16 displayId_m;
    uint16 displayId_f;

    std::list<uint32> itemId;

    std::list<uint32> itemAmount;

    std::list<uint32> itemDisplayId;

    std::list<int32> itemInvType;

    std::list<int32> itemSlot;

    uint32 race;
    uint32 class_;

    uint8 skin;
    uint8 face;
    uint8 hairStyle;
    uint8 hairColor;
    uint8 facialHair;

    uint8 outfitId;

    uint8 gender;

    uint32 level;

    PlayerLevelInfo* levelInfo;
};

struct PvPScalingData
{
    PvPScalingData() : specId(0), fullIlvl(0), pvpIlvl(0), scalingIlvl(0), scalingType(0) { }

    int32 specId;
    uint32 fullIlvl;
    uint32 pvpIlvl;
    uint32 scalingIlvl;
    uint8 scalingType;
};

struct PvPScalingData2
{
    PvPScalingData2() : specId(0), itemId(0), fullIlvl(0), pvpIlvl(0), scalingIlvl(0), scalingType(0), scalingIlvl2(0), scalingType2(0) { }

    int32 specId;
    uint32 itemId;
    uint32 fullIlvl;
    uint32 pvpIlvl;
    uint32 scalingIlvl;
    uint8 scalingType;
    uint32 scalingIlvl2;
    uint8 scalingType2;
};

enum PlayerVisualEnviroment
{
    PLAYER_VISUAL_ENVIR_FRIGID = 0,
    PLAYER_VISUAL_ENVIR_HEATED = 1,
};

enum PlayerQuestStatus
{
    PLAYER_QUEST_STATUS_NONE = 0,
    PLAYER_QUEST_STATUS_COMPLETE = 1,
};

enum PlayerQuestProgress
{
    PLAYER_QUEST_PROGRESS_NEW = 0,
    PLAYER_QUEST_PROGRESS_UPDATE = 1,
};

typedef std::map<uint32, uint32> PlayerQuestStatusMap;
typedef std::map<uint32, PlayerQuestProgressData> PlayerQuestProgressDataMap;
typedef std::unordered_map<uint32, uint32> CollectionSkillList;
typedef std::map<uint8, std::pair<uint32, uint32> > CharacterPerks;
typedef std::unordered_map<uint32, AzeriteItem> AzeriteItemMap;
typedef std::unordered_map<uint32, AzeriteItemMilestones> AzeriteItemMilestonesMap;
typedef std::unordered_map<uint32, uint32> AzeriteItemLevelPowerMap;
typedef std::unordered_set<uint64> PvpScalingItemSet;
typedef std::map<uint32, uint32> QuestDelayTimerList;
typedef std::map<uint32, uint32> QuestBudgetList;
typedef std::map<uint32, std::pair<uint32, uint32> > QuestPayoutValueMap;
typedef std::map<uint32, PlayerLoadoutItemData> PlayerLoadoutItemDataMap;
typedef std::map<uint32, AurasByType> AurasByType;

enum class PlayerReputationState : uint8
{
    Changed        = 0,
    New            = 1,
    Unchanged      = 2,
    Deleted        = 3
};

struct FactionEntryState
{
    FactionEntryState() : Standing(0), Flags(0) { }

    int32 Standing;
    uint8 Flags;
};

typedef std::array<FactionEntryState, MAX_REPUTATION> FactionState;

typedef std::unordered_map<uint32, FactionState> ForcedReactions;
typedef std::unordered_map<uint32, ReputationRank> ForcedRanks;

typedef std::map<uint32, uint32> SpellCooldownMap;
typedef std::map<uint32, SpellCooldownMap> SpellChargesMap;

typedef std::unordered_map<uint32, PlayerQuestData> PlayerQuestDataMap;
typedef std::map<uint32, PlayerQuestBossData> PlayerQuestBossDataMap;
typedef std::unordered_map<uint32, ArenaRewardData> ArenaRewardDataMap;
typedef std::map<uint32, std::pair<int32, time_t> > PlayerExperienceBonusMap;
typedef std::map<uint32, ObjectGuid> SummonMap;
typedef std::map<uint32, uint32> PlayerRewardCooldownMap;
typedef std::map<uint64, uint64> PlayerLootCooldownMap;
typedef std::map<uint64, uint64> PlayerLootBonusMap;

typedef std::unordered_map<uint64, WorldQuestScenarioData> WorldQuestScenarioMap;

typedef std::unordered_map<uint8, WorldQuestScenarioData> WorldQuestScenarioData2Map;

typedef std::unordered_set<ObjectGuid> ResurrectedByGuidSet;

typedef std::unordered_map<ObjectGuid, std::unordered_set<ObjectGuid>> ItemsLootedAtGuidMap;

typedef std::map<uint32, uint32> BonusRollExtraChanceMap;
typedef std::unordered_map<ObjectGuid, std::unordered_map<uint8, uint32>> SavedQuestObjectiveMap;
typedef std::unordered_map<uint64, std::unordered_map<uint8, uint8>> MissionDataMap;

typedef std::map<uint32, uint64> ResetTalents;
typedef std::map<uint32, uint64> SpellForReset;

typedef std::vector<int32> ZoneQuests;

typedef std::vector<std::pair<uint8, std::vector<int32>>> EmoteUp;

typedef std::vector<uint32> TutorialQuest;

typedef std::vector<std::pair<uint32, std::vector<int32>>> UnitFlags;

typedef std::vector<std::pair<uint32, std::vector<int32>>> SkillStep;

typedef std::vector<std::pair<uint32, std::vector<int32>>> SkillRank;

typedef std::vector<std::pair<uint32, std::vector<int32>>> SkillArena;

typedef std::vector<std::pair<uint32, std::vector<int32>>> SkillDungeon;

typedef std::vector<std::pair<uint32, std::vector<int32>>> CurrencyMetadata;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerTradeSkill;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerSpell;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerTalents;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerSpellId;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerU128;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerString;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerFly;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerTotem;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerRespawnLocation;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerCooldown;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerPvp;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerStatus;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerBytes;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerAff;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerRepo;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerRest;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerX;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerD;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerA;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerExp;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerY;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerZ;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerO;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerMap;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArea;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerLevel;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerGender;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerRace;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerClass;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerSkin;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerFace;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerHair;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerHairColor;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerFacialHair;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerOutfit;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerDisplayid;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerDisplayf;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerItemId;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerItemCount;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerItemDisplayid;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerItemInvType;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerItemSlot;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerCharDel;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerPetSlots;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerPetList;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerCorpse;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArenaReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArenaWeek;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArenaSeason;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2New;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3New;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5New;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1New;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Lost;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Lost;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Lost;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Lost;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Calc;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Calc;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Calc;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Calc;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Infl;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Infl;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Infl;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Infl;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Bonus;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Bonus;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Bonus;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Bonus;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Reward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Reward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Reward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Reward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2WeekReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3WeekReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5WeekReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1WeekReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2SeasonReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3SeasonReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5SeasonReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1SeasonReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2TotalReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3TotalReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5TotalReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1TotalReward;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2TotalEarned;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3TotalEarned;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5TotalEarned;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1TotalEarned;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2TotalCap;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3TotalCap;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5TotalCap;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1TotalCap;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2TotalCurrency;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3TotalCurrency;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5TotalCurrency;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1TotalCurrency;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Tournament;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Tournament;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Tournament;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Tournament;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Leaderboard;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Leaderboard;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Leaderboard;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Leaderboard;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Stats;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Stats;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Stats;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Stats;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Awards;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Awards;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Awards;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Awards;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Wins;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Wins;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Wins;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Wins;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Losses;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Losses;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Losses;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Losses;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Matchmaking;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Matchmaking;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Matchmaking;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Matchmaking;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Personal;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Personal;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Personal;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Personal;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Rating;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Rating;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Rating;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Rating;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2MMR;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3MMR;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5MMR;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1MMR;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Mmr;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Mmr;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Mmr;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Mmr;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2MmrWeek;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3MmrWeek;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5MmrWeek;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1MmrWeek;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2MmrSeason;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3MmrSeason;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5MmrSeason;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1MmrSeason;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2MmrTotal;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3MmrTotal;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5MmrTotal;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1MmrTotal;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Bonuses;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Bonuses;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Bonuses;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Bonuses;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Payout;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Payout;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Payout;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Payout;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Auto;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Auto;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Auto;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Auto;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Decay;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Decay;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Decay;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Decay;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2Updated;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena3v3Updated;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena5v5Updated;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena1v1Updated;

typedef std::vector<std::pair<uint32, std::vector<int32>>> PlayerArena2v2...
