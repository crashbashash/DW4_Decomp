-- hit_p_dukecrim.lua, hit_p_girumon.lua, hit_p_hekabut.lua, hit_p_impdrafm.lua, hit_p_impdrapm.lua,
-- hit_p_metalgaru.lua, hit_p_susanoo.lua, hit_p_wargrey.lua, hit_p_weregaru.lua, hit_p_angelr.lua, hit_p_beelzeb.lua,
-- hit_p_bwargrey.lua, hit_p_dorumon.lua, hit_p_alpha.lua, hit_p_agumon.lua, hit_p_vmon.lua
-- Runs when a playable Digimon is hit: works out guard, damage, stun, poison and other effects, and updates the HP
-- display. A fatal hit on any one player fails the quest: it clears flag 378 (quest Forbidden Shrine under way) and
-- three other quest markers, takes the offering away, shows the game over and a message about the failure, and goes
-- to stagML11.
local bulletKind = be:MDLgetBulletKind()
-- Kinds 80000-89999: techniques for the party, such as healing. No harm; carried out only when the player hit is the
-- caster, then reaching friends within 30. The caster's skill grows.
if 80000 <= bulletKind and bulletKind < 90000 then
    be:MDLsetDMGTurn(0)
    local effectMagic = be:BLPcalcKoukaMagic()
    be:BLTcalcSkillUp(effectMagic, 0)
-- Guarding, or the hit does not land: the blow is parried.
elseif be:MDLisSeqName("SQ_GUARD") == 1 or be:BLPisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local damageValue = be:BLPgetDamageValue()
    -- No damage: magic that only leaves a state. Stun, sleep, bind, Freeze and Power Down are tried in turn until one
    -- answers other than 0: above 0 it took, below 0 it did not.
    if damageValue == 0 then
        local time = 0
        -- 70002 and 70046 are the enemy magic that does no damage and only stuns.
        if (bulletKind == 70002 or bulletKind == 70046) and time == 0 then
            time = be:BLPgetStunTime(0, 0)
            if time > 0 then
                be:MDLsetSeq("SQ_STUN")
                be:MDLsetSD("SETSTUN", "I<" .. time .. ">")
            end
        end
        if time == 0 then
            time = be:BLPgetSleepTime()
            if time > 0 then
                be:MDLsetSD("SETSLEEP", "I<" .. time .. ">")
            end
        end
        if time == 0 then
            time = be:BLPgetBindTime()
            if time > 0 then
                be:MDLsetSD("SETBIND", "I<" .. time .. ">")
            end
        end
        if time == 0 then
            time = be:BLPgetAttackDownTime("TIME")
            if time > 0 then
                -- Freeze lowers SUBAYASA (speed). The script also asks to lower MEICHURITSU (chance to hit), but the
                -- program takes it off the critical rate, a mistake of the original.
                local attackDownTime = be:BLPgetAttackDownTime("SUBAYASA")
                local attackDownTime2 = be:BLPgetAttackDownTime("MEICHURITSU")
                be:MDLsetSD("SETATTACKDOWN", "I<" .. time .. ">/I<" .. attackDownTime .. ">/I<" .. attackDownTime2 .. ">/I<0>/I<0>")
            end
        end
        if time == 0 then
            time = be:BLPgetPowerDownTime("TIME")
            if time > 0 then
                -- Power Down lowers TSUYOSA (strength) and MAMORI (defence).
                local powerDownTime = be:BLPgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLPgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- 0: the hit has none of these effects, so it looks like a parried blow. An effect that did not take (below
        -- 0) is not shown as parried.
        if time == 0 then
            be:MDLsetSeq("SQ_GUARDR")
        else
            be:MDLsetDMGTurn(0)
        end
    else
        be:MDLaddHp(-damageValue)
        be:MDLdspDamageP(damageValue)
        -- How the player reacts: -1 not at all, 0 small, 1 middle, 2 large wound, 3 dead.
        local damageRank = be:BLPgetDamageRank(be:MDLgetHp(), damageValue)
        if damageRank == -1 then
        elseif damageRank == 0 then
            -- The wound looks different for each element of the hit.
            be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_SDMG")
        elseif damageRank == 1 then
            be:MDLsetSD("SETLABEL", "SQ_MDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_MDMG")
        elseif damageRank == 2 then
            be:MDLsetSD("SETLABEL", "SQ_LDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_LDMG")
        elseif damageRank == 3 then
            local local_3
            -- Dead: the quest is given up. 378 is Forbidden Shrine under way; 409, 571 and 424 are progress markers
            -- of quests or acts.
            be:FLGset(409, 0)
            be:FLGset(378, 0)
            be:FLGset(571, 0)
            be:FLGset(424, 0)
            -- Key item 11 is the offering; the party loses it.
            be:SYSctlFlagFolder("CLR", 11)
            be:sd("PLAYER", nil, -1, "OFCTRL")
            be:sd("ENEMY", nil, -1, "OFCTRL")
            -- Which music to fade out. With flag 121 on, the timed way back is running: other music, and the timer is
            -- stopped. No script of this stage sets 121.
            if be:FLGisOn(121) ~= 1 then
                local_3 = "QS_THEME"
            else
                local_3 = "QS_HURRY"
                be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
            end
            be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_DDMG")
            -- Game over scene: the players' displays go after a second, the game over picture comes after two, and
            -- the music changes.
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR", 60)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 60)
            be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_GAMEOVER", 120)
            be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
            be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", local_3 .. "/F<1.0>/F<0.0>/F<30>")
            be:DMsetSD("SOUND", nil, -1, "BGMSTOP", local_3, 31)
            be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_DONOT", 32)
            be:DMchkSD("SOUND", nil, -1, "ISREADY", "QS_DONOT", "!=1")
            be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_GAMEOVER", "!=0")
            -- A message window then says that the quest has failed.
            be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
            be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
            g_talk = "mess"
            g_page = 0
            g_messPlayerNo = 0
            be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
            be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "QS_DONOT")
            funcOneMessage(mswk61061)
            be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
            be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
            -- Once the window is closed, the party goes to stagML11, to its usual entrance.
            be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 1)
            be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 1)
            be:DMrun()
        end
        -- Whoever survives the wound can also be stunned, bound or poisoned by it.
        if damageRank ~= 3 then
            local stunTime = be:BLPgetStunTime(damageValue, damageRank)
            if stunTime > 0 then
                be:MDLsetSD("SETSTUN", "I<" .. stunTime .. ">")
            end
        end
        if damageRank ~= 3 then
            local bindTime = be:BLPgetBindTime()
            if bindTime > 0 then
                be:MDLsetSD("SETBIND", "I<" .. bindTime .. ">")
            end
        end
        if damageRank ~= 3 then
            local poisonTime = be:BLPgetPoisonTime("TIME")
            if poisonTime > 0 then
                local poisonTime2 = be:BLPgetPoisonTime("DAMAGE")
                -- GEDOKU is how hard the poison is to cure.
                local poisonTime3 = be:BLPgetPoisonTime("GEDOKU")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">/I<" .. poisonTime3 .. ">")
            end
        end
        -- Brings the player's HP bar and HP number up to date.
        be:sd("METERCTRL", "hpmt", be:MDLgetRamNo(), "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        be:sd("NUMBERCTRL", "hpnm", be:MDLgetRamNo(), "SETVALUE", "I<" .. be:MDLgetHp() .. ">")
        -- Shakes the player's status panel for a moment. The list holds the resting place of each of the four panels
        -- from left to right.
        local list = {-260, -110, 40, 190}
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -2 .. ",-158,0>/V<0,0,0>")
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -1 .. ",-162,0>/V<0,0,0>", 4)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 1 .. ",-159,0>/V<0,0,0>", 8)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 2 .. ",-161,0>/V<0,0,0>", 12)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 0 .. ",-160,0>/V<0,0,0>", 16)
    end
end
