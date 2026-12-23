-- hit_p_vmon.lua, hit_p_agumon.lua, hit_p_dorumon.lua, hit_p_dukecrim.lua, hit_p_girumon.lua, hit_p_beelzeb.lua,
-- hit_p_alpha.lua, hit_p_bwargrey.lua, hit_p_hekabut.lua, hit_p_impdrafm.lua, hit_p_impdrapm.lua,
-- hit_p_metalgaru.lua, hit_p_susanoo.lua, hit_p_wargrey.lua, hit_p_weregaru.lua, hit_p_angelr.lua
-- Runs when a player's Digimon is hit, and also when a technique for the party reaches its own caster, which then
-- helps friends within 30. Works out guard, damage and states such as stun, sleep, bind and poison, then updates the
-- HP display and shakes it. Hit kind 70119 is handled apart and does nothing to a player who wears the armor in row
-- 42 of the table armor2.
local bulletKind = be:MDLgetBulletKind()
-- Row 119 of the enemies' attacks. It cannot be guarded or evaded here, and the player does not turn or flinch.
if be:MDLgetBulletKind() == 70119 then
    be:MDLsetDMGTurn(0)
    local ramNo = be:MDLgetRamNo()
    -- Only without the armor in row 42 of armor2 does it hurt. The armor's name is not known here.
    if be:SYSctlDeviceFolder("ISEQUIP", be:MDLgetRamNo(), "armor2", 42, 0, 0) == 0 then
        local damageValue2 = be:BLPgetDamageValue()
        if damageValue2 ~= 0 then
            be:MDLaddHp(-damageValue2)
            be:MDLdspDamageP(damageValue2)
        else
            -- Even when the damage works out as 0 it takes 1 HP.
            be:MDLaddHp(-1)
        end
        if be:MDLgetHp() == 0 then
            be:MDLsetSeq("SQ_DEAD")
        else
            -- Instead of a hurt reaction only a sound, by Digimon: the four one starts with, the two Garurumon forms,
            -- all others.
            local playerName = be:SYSgetPlayerName(ramNo)
            if playerName == "p_agumon" or playerName == "p_vmon" or playerName == "p_girumon" or playerName == "p_dorumon" then
                be:sd("SOUND", nil, -1, "PLAY", "PC_DMG01")
            elseif playerName == "p_metalgaru" or playerName == "p_weregaru" then
                be:sd("SOUND", nil, -1, "PLAY", "PC_DMG03")
            else
                be:sd("SOUND", nil, -1, "PLAY", "PC_DMG02")
            end
        end
        be:sd("METERCTRL", "hpmt", ramNo, "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        be:sd("NUMBERCTRL", "hpnm", ramNo, "SETVALUE", "I<" .. be:MDLgetHp() .. ">")
        -- The left edge of each player's display. Part i_stpnl02 is moved a little five times within 16 frames, so it
        -- shakes, and ends in its place.
        local list = {-260, -110, 40, 190}
        be:sd("MODELCTRL", "i_stpnl02", ramNo, "MOVETRANS", "V<" .. list[ramNo + 1] + -2 .. ",-158,0>/V<0,0,0>")
        be:sd("MODELCTRL", "i_stpnl02", ramNo, "MOVETRANS", "V<" .. list[ramNo + 1] + -1 .. ",-162,0>/V<0,0,0>", 4)
        be:sd("MODELCTRL", "i_stpnl02", ramNo, "MOVETRANS", "V<" .. list[ramNo + 1] + 1 .. ",-159,0>/V<0,0,0>", 8)
        be:sd("MODELCTRL", "i_stpnl02", ramNo, "MOVETRANS", "V<" .. list[ramNo + 1] + 2 .. ",-161,0>/V<0,0,0>", 12)
        be:sd("MODELCTRL", "i_stpnl02", ramNo, "MOVETRANS", "V<" .. list[ramNo + 1] + 0 .. ",-160,0>/V<0,0,0>", 16)
    end
-- A technique for the party, such as healing or strengthening. It is carried out only when the player hit is the
-- caster himself, and then reaches friends within 30.
elseif 80000 <= bulletKind and bulletKind < 90000 then
    be:MDLsetDMGTurn(0)
    -- Carries out the technique and answers 1 only if the player hit is its caster; on anyone else it does nothing.
    -- Then the skill of the player who used it grows.
    local effectMagic = be:BLPcalcKoukaMagic()
    be:BLTcalcSkillUp(effectMagic, 0)
-- Guarding, or the hit does not land: the blow is parried without damage.
elseif be:MDLisSeqName("SQ_GUARD") == 1 or be:BLPisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local damageValue = be:BLPgetDamageValue()
    -- No damage: the hit is magic that leaves a state. The first state the hit has ends the search, even if it did
    -- not take (time below 0).
    if damageValue == 0 then
        local time = 0
        -- 70002 and 70046 are the magic that only stuns.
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
                -- Freeze: lowers speed and the critical rate for a time. The script asks to lower the chance to hit
                -- (MEICHURITSU), but the program takes it off the critical rate, a mistake of the original.
                local attackDownTime = be:BLPgetAttackDownTime("SUBAYASA")
                local attackDownTime2 = be:BLPgetAttackDownTime("MEICHURITSU")
                be:MDLsetSD("SETATTACKDOWN", "I<" .. time .. ">/I<" .. attackDownTime .. ">/I<" .. attackDownTime2 .. ">/I<0>/I<0>")
            end
        end
        if time == 0 then
            time = be:BLPgetPowerDownTime("TIME")
            if time > 0 then
                -- Power Down: lowers strength and defence for a time.
                local powerDownTime = be:BLPgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLPgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- The hit has none of these states (time 0): the player parries. One that it has but that did not take (below
        -- 0) is not shown as parried.
        if time == 0 then
            be:MDLsetSeq("SQ_GUARDR")
        else
            be:MDLsetDMGTurn(0)
        end
    else
        be:MDLaddHp(-damageValue)
        be:MDLdspDamageP(damageValue)
        local damageRank = be:BLPgetDamageRank(be:MDLgetHp(), damageValue)
        -- Rank -1: HP is lost but the player shows no reaction. 0 to 2 are a small, middle and large wound, 3 is
        -- death.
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
            be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_DDMG")
        end
        -- A player who survives can also be stunned, bound and poisoned by the same hit.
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
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">")
            end
        end
        -- Updates the HP bar and number, then shakes the display as above.
        be:sd("METERCTRL", "hpmt", be:MDLgetRamNo(), "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        be:sd("NUMBERCTRL", "hpnm", be:MDLgetRamNo(), "SETVALUE", "I<" .. be:MDLgetHp() .. ">")
        local list = {-260, -110, 40, 190}
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -2 .. ",-158,0>/V<0,0,0>")
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -1 .. ",-162,0>/V<0,0,0>", 4)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 1 .. ",-159,0>/V<0,0,0>", 8)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 2 .. ",-161,0>/V<0,0,0>", 12)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 0 .. ",-160,0>/V<0,0,0>", 16)
    end
end
