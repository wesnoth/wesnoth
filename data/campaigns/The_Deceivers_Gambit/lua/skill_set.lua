local _ = wesnoth.textdomain "wesnoth-tdg"

--###########################################################################################################################################################
--                                                                  DEFINE SKILLS
--###########################################################################################################################################################
function label(text)      return "<span size='1000'> \n</span><span size='large'>"..text.."</span><span size='8000'>\n </span>"  end
function header_attack()  return "<span color='#ad6a61' style='italic' weight='bold'>".._"Attack:" .." </span>"  end
function header_spell()   return "<span color='#6ca364' style='italic' weight='bold'>".._"Spell:"  .." </span>"  end
function header_passive() return "<span color='#a9a150' style='italic' weight='bold'>".._"Passive:".." </span>"  end
local skill_set = {
    --###############################
    -- GROUP 0 SKILLS
    --###############################
    [0] = {
        -------------------------
        -- MAGIC MISSILE
        -------------------------
        [1] = {
            id          = "skill_magic_missile",
            label       = label(_"Magic Missile"),
            image       = "attacks/magic-missile.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Attack: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Attack: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Attack: " (English uses 14 spaces), so that the string looks like a table with "Attack:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_attack().._"Ranged 7x3 fire, <i><ref dst='weaponspecial_magical'>magical</ref></i>.",
        },
        -------------------------
        -- SHIELD
        -------------------------
        [2] = {
            id          = "skill_shield",
            label       = label(_"Shield"),
            image       = "icons/shield.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Spell: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Spell: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Spell: " (English uses 10 spaces), so that the string looks like a table with "Spell:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_spell().._"Spend <span color='#00bbe6' style='italic'>8 XP</span> to gain an additional <i>20% terrain defense</i> (chance to evade) until the start\n          of your next turn or until cancelled.",
            xp_cost=8, --XP is also used in S04
        },
        -------------------------
        -- PANACEA
        -------------------------
        [3] = {
            id          = "skill_panacea",
            label       = label(_"Panacea"),
            image       = "icons/potion_green_small.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Spell: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Spell: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Spell: " (English uses 10 spaces), so that the string looks like a table with "Spell:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_spell().._"Spend <span color='#00bbe6' style='italic'>8 XP</span> to fully heal the lowest-health adjacent human ally, and increase its\n          attacks, strikes, and damage by its level. <span color='#dd0000' weight='bold'>Next turn, it dies.</span>",
            xp_cost=8, --XP is also used in spellcasting.cfg
        },
        -------------------------
        -- ANIMATE MUD
        -------------------------
        [4] = {
            id          = "skill_animate_mud",
            label       = label(_"Animate Mud"),
            image       = "icons/animate-mud.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Passive: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Passive: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Passive: " (English uses 15 spaces), so that the string looks like a table with "Passive:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_passive().._"Learn to recruit <i><ref dst='unit_Mudcrawler'>Mudcrawlers</ref></i>. Mudcrawlers gain +100% damage and XP\n               while adjacent to you, but dissolve at the end of each scenario.",
        },
    },
    --###############################
    -- GROUP 1 SKILLS
    --###############################
    [1] = {
        -------------------------
        -- CHILL TOUCH
        -------------------------
        [1] = {
            id          = "skill_chill_touch",
            label       = label(_"Chill Touch"),
            image       = "icons/chill-touch.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Attack: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Attack: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Attack: " (English uses 14 spaces), so that the string looks like a table with "Attack:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_attack().._"Melee 6x3 cold, <i><ref dst='weaponspecial_slow'>slows</ref></i>. Replaces your default melee attack.",
        },
        -------------------------
        -- LEVITATE
        -------------------------
        [2] = {
            id          = "skill_levitate",
            label       = label(_"Levitate"),
            image       = "icons/levitate.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Spell: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Spell: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Spell: " (English uses 10 spaces), so that the string looks like a table with "Spell:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_spell().._"Spend <span color='#00bbe6' style='italic'>4 XP</span> to gain <i>flight</i> and the <i><ref dst='ability_skirmisher'>skirmisher</ref></i> ability until the start of your next turn or until cancelled.",
            xp_cost=4, --XP=4 is also used in S04
        },
        -------------------------
        -- FIND FAMILIAR
        -------------------------
        [3] = {
            id          = "skill_find_familiar",
            label       = label(_"Find Familiar"),
            image       = "icons/find-familiar.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Passive: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Passive: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Passive: " (English uses 15 spaces), so that the string looks like a table with "Passive:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_passive().._"Begin each scenario with your trusty pet <i><ref dst='unit_Raven'>Raven</ref></i>.\n               Your familiar’s level and XP persist across scenarios, but reset if it dies.",
        },
        -------------------------
        -- MNEMONIC
        -------------------------
        [4] = {
            id          = "skill_mnemonic",
            label       = label(_"Mnemonic"),
            image       = "icons/mnemonic.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Passive: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Passive: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Passive: " (English uses 15 spaces), so that the string looks like a table with "Passive:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_passive().._"Whenever an adjacent ally gains XP, you gain the same amount of XP.",
        },
    },
    --###############################
    -- GROUP 2 SKILLS
    --###############################
    [2] = {
        -------------------------
        -- FIREBALL2
        -------------------------
        [1] = {
            id          = "skill_fireball2",
            label       = label(_"Fireball"),
            image       = "attacks/fireball.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Attack: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Attack: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Attack: " (English uses 14 spaces), so that the string looks like a table with "Attack:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_attack().._"Ranged 8x4 fire, <i><ref dst='weaponspecial_magical'>magical</ref></i>.",
        },
        -------------------------
        -- ENERVATE
        -------------------------
        [2] = {
            id          = "skill_enervate",
            label       = label(_"Siphon"),
            image       = "icons/enervate.png", -- better than fireball2 vs orcs or undead, but sarians resist arcane and are vulnerable to fire. You also get this a few scenarios later than fireball2.
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Attack: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Attack: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Attack: " (English uses 14 spaces), so that the string looks like a table with "Attack:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_attack().._"Ranged 8x4 arcane, <i><ref dst='weaponspecial_magical'>magical</ref></i> and <i><ref dst='weaponspecial_drains'>drains</ref></i>.",
        },
        -------------------------
        -- BLIZZARD
        -------------------------
        [3] = {
            id          = "skill_blizzard",
            label       = label(_"Blizzard"),
            image       = "icons/blizzard.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Spell: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Spell: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Spell: " (English uses 10 spaces), so that the string looks like a table with "Spell:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_spell().._"Spend <span color='#00bbe6' style='italic'>16 XP</span> and <span color='#c06a61' style='italic'>your attack</span> to <i><ref dst='weaponspecial_slows'>slow</ref></i> enemy units and freeze terrain in a 3-hex radius.",
            xp_cost=16, atk_cost=1,
        },
        -------------------------
        -- COUNTERSPELL
        -------------------------
        [4] = {
            id          = "skill_counterspell",
            label       = label(_"Counterspell"),
            image       = "icons/counterspell.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Spell: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Spell: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Spell: " (English uses 10 spaces), so that the string looks like a table with "Spell:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_spell().._"Spend <span color='#00bbe6' style='italic'>16 XP</span> to <i>disallow <ref dst='weaponspecial_magical'>magical</ref> attacks</i> in a 3-hex radius, until cancelled.\n          Disables Delfador’s spells, but not his passive skills.",
            xp_cost=16, --XP=16 is also used in S04
        },
        -------------------------
        -- POLYMORPH
        -------------------------
        [5] = {
            id          = "skill_polymorph",
            label       = label(_"Polymorph"),
            image       = "icons/polymorph.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Spell: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Spell: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Spell: " (English uses 10 spaces), so that the string looks like a table with "Spell:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_spell().._"Transform into a <ref dst='unit_Frost Stoat Poly'>stoat</ref> (<span color='#00bbe6' style='italic'>1 XP</span>), <ref dst='unit_Cave Bear Poly'>bear</ref> (<span color='#00bbe6' style='italic'>8 XP</span>), <ref dst='unit_Giant Crab'>crab</ref> (<span color='#00bbe6' style='italic'>16 XP</span>), or <ref dst='unit_Roc'>roc</ref> (<span color='#00bbe6' style='italic'>32 XP</span>). Lasts until cancelled.\n           Replaces Delfador’s attacks, spells, and passives, but does not affect hitpoints.",
            subskills   = {
                [1]={ id="skill_polymorph_stoat",  xp_cost=1,  label="   <span>".._"Stoat".." (<span color='#00bbe6' style='italic'>".._"1 XP" .."</span>)</span>   " },
                [2]={ id="skill_polymorph_bear",   xp_cost=8,  label="   <span>".._"Bear" .." (<span color='#00bbe6' style='italic'>".._"8 XP" .."</span>)</span>   " },
                [3]={ id="skill_polymorph_crab",   xp_cost=16, label="   <span>".._"Crab" .." (<span color='#00bbe6' style='italic'>".._"16 XP".."</span>)</span>   " },
                [4]={ id="skill_polymorph_roc",    xp_cost=32, label="   <span>".._"Roc"  .." (<span color='#00bbe6' style='italic'>".._"32 XP".."</span>)</span>   " }, },
        },
        -------------------------
        -- GLAMOUR
        -------------------------
        [6] = {
            id          = "skill_glamour",
            label       = label(_"Glamour"),
            image       = "icons/glamour.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Passive: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Passive: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Passive: " (English uses 15 spaces), so that the string looks like a table with "Passive:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_passive().._"Gain the <i><ref dst='ability_leadership'>leadership</ref></i> ability.",
        },
    },
    --###############################
    -- GROUP 3 SKILLS
    --###############################
    [3] = {
        -------------------------
        -- FIREBALL3
        -------------------------
        [1] = {
            id          = "skill_fireball3",
            label       = label(_"Fireball"),
            image       = "attacks/fireball.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Attack: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Attack: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Attack: " (English uses 14 spaces), so that the string looks like a table with "Attack:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_attack().._"Ranged 12x4 fire, <i><ref dst='weaponspecial_magical'>magical</ref></i>.",
        },
        -------------------------
        -- DANCING DAGGERS
        -------------------------
        [2] = {
            id          = "skill_dancing_daggers",
            label       = label(_"Dancing Daggers"),
            image       = "icons/dancing-daggers.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Attack: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Attack: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Attack: " (English uses 14 spaces), so that the string looks like a table with "Attack:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_attack().._"Ranged 5x8 blade, <i><ref dst='weaponspecial_backstab'>backstab</ref></i>",
        },
        -------------------------
        -- ILLUSION
        -------------------------
        [3] = {
            id          = "skill_illusion",
            label       = label(_"Enthrall"),
            image       = "icons/illusion.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Spell: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Spell: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Spell: " (English uses 10 spaces), so that the string looks like a table with "Spell:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_spell().._"Spend <span color='#00bbe6' style='italic'>48 XP</span> and <span color='#c06a61' style='italic'>your attack</span> to magically disguise yourself as an awe-inspiring drake.\n          Enemies in a 2-hex radius suffer a -10% penalty to both their terrain defense\n          (chance to evade) and chance to hit (except for magical attacks). Lasts until cancelled.",
            xp_cost=48, atk_cost=1,
        },
        -------------------------
        -- ANIMATE FIRE
        -------------------------
        [4] = {
            id          = "skill_animate_fire",
            label       = label(_"Animate Fire"),
            image       = "icons/animate-fire.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Passive: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Passive: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Passive: " (English uses 15 spaces), so that the string looks like a table with "Passive:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_passive().._"Learn to recruit <i><ref dst='unit_Fire Guardian'>Fire Guardians</ref></i>. Fire Guardians gain +100% damage and XP\n               while adjacent to you, but dissipate at the end of each scenario.",
        },
        -------------------------
        -- CONTINGENCY
        -------------------------
        [5] = {
            id          = "skill_contingency",
            label       = label(_"Contingency"),
            image       = "icons/contingency.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Passive: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Passive: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Passive: " (English uses 15 spaces), so that the string looks like a table with "Passive:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_passive().._"Whenever one of your human soldiers dies, they are instead returned safely to your recall list.",
        },
    },
    --###############################
    -- GROUP 4 SKILLS
    --###############################
    [4] = {
        -------------------------
        -- FIREBALL4
        -------------------------
        [1] = {
            id          = "skill_fireball4",
            label       = label(_"Fireball"),
            image       = "attacks/fireball.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Attack: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Attack: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Attack: " (English uses 14 spaces), so that the string looks like a table with "Attack:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_attack().._"Ranged 17x4 fire, <i><ref dst='weaponspecial_magical'>magical</ref></i>.",
        },
        -------------------------
        -- LIGHTNING
        -------------------------
        [2] = {
            id          = "skill_lightning",
            label       = label(_"Chain Lightning"),
            image       = "attacks/lightning.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Attack: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Attack: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Attack: " (English uses 14 spaces), so that the string looks like a table with "Attack:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_attack().._"Ranged 14x3 fire, <i><ref dst='weaponspecial_magical'>magical</ref></i>. This attack can be used multiple times on offense, but\n              consecutive uses strike one fewer time.",
        },
        -------------------------
        -- TIME DILATION
        -------------------------
        [3] = {
            id          = "skill_time_dilation",
            label       = label(_"Time Dilation"),
            image       = "icons/time-dilation.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Spell: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Spell: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Spell: " (English uses 10 spaces), so that the string looks like a table with "Spell:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_spell().._"Spend <span color='#00bbe6' style='italic'>48 XP</span> to grant yourself and all allies double movement and a second attack this turn.\n          When this turn ends, affected units become <ref dst='weaponspecial_slows'>slowed</ref>.",
            xp_cost=48, --XP=48 is also used in S04
        },
        -------------------------
        -- CATACLYSM
        -------------------------
        [4] = {
            id          = "skill_cataclysm",
            label       = label(_"Cataclysm"),
            image       = "icons/cataclysm.png",
            -- po: This is a skill/spell description, and is part of a large skill/spell picker dialog. The space for this description is about 110 English characters wide, counting the "Spell: " prefix but not markup; place linebreaks so that this string wraps at or before that width.
            -- po: Note that this string is prefixed by "Spell: ". If you add a linebreak, immediately after the linebreak add spaces until the new line starts level with the text after your translated "Spell: " (English uses 10 spaces), so that the string looks like a table with "Spell:" in column 1 and this string in column 2. Example: https://www.wesnoth.org/start/1.20/images/start-3.webp
            description = header_spell().._"Spend <span color='#00bbe6' style='italic'>99 XP</span> and <span color='#c06a61' style='italic'>your attack</span> to blast everything in a 5-hex radius. Units (except Delfador) will be reduced\n          to 1 HP. Dries water, melts snow, burns forest, and levels castles/villages.",
            xp_cost=99, atk_cost=1,
        },
    },
}

return {
    --###############################
    -- LOCKED INDICATOR
    --###############################
    locked = {
    id          = "skill_locked",
    label       = label("<span color='grey'>Locked</span>"),
    image       = "icons/locked.png",
    description = "<span color='grey'>This option is not available yet.</span>",
    },
    skill_set = skill_set,
}
