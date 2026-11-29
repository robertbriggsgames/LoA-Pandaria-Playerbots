-- WOW-90: Innkeeper "Make this inn your home" missing (Goodbye only)
-- Root cause: gossip_menu_option rows used OptionType=1 / OptionNpcflag=0.
-- Player::PrepareGossipMenu skips any option where !(OptionNpcFlag & npcflags),
-- so OptionNpcflag=0 never shows. Binder needs OptionType=8 / OptionNpcflag=65536;
-- vendor browse needs OptionType=3 / OptionNpcflag=128.
-- Primary report: Vyrin Swiftwind (entry 1156, menu 2831, Loch Modan Farstrider Lodge).
-- Same broken pattern fixed for other innkeeper menus so hearthstone bind works there too.

-- Binder options
UPDATE `gossip_menu_option`
SET `OptionType` = 8,          -- GOSSIP_OPTION_INNKEEPER
    `OptionNpcflag` = 65536  -- UNIT_NPC_FLAG_INNKEEPER
WHERE `OptionText` LIKE '%inn your home%'
  AND `OptionType` = 1
  AND `OptionNpcflag` = 0;

-- Vendor browse options on the same broken menus (Vyrin + peers)
UPDATE `gossip_menu_option`
SET `OptionType` = 3,        -- GOSSIP_OPTION_VENDOR
    `OptionNpcflag` = 128 -- UNIT_NPC_FLAG_VENDOR
WHERE `MenuID` IN (2831, 11402, 11437, 11538, 11822, 11919, 12003, 12025, 12040, 12100, 12599)
  AND (
        `OptionText` LIKE '%browse your goods%'
     OR `OptionText` LIKE '%buy from you%'
     OR `OptionText` LIKE '%I want to browse%'
     OR `OptionText` LIKE '%any supplies%'
      )
  AND `OptionType` = 1
  AND `OptionNpcflag` = 0;

-- Vyrin template already correct (npcflag 66179 incl. INNKEEPER|VENDOR|GOSSIP|QUESTGIVER;
-- gossip_menu_id 2831; subname Innkeeper). No creature_template change required.
