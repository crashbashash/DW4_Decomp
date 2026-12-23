-- hit_p_alpha.lua, hit_p_vmon.lua, hit_p_agumon.lua, hit_p_girumon.lua, hit_p_hekabut.lua, hit_p_impdrafm.lua,
-- hit_p_impdrapm.lua, hit_p_metalgaru.lua, hit_p_susanoo.lua, hit_p_weregaru.lua, hit_p_dorumon.lua,
-- hit_p_dukecrim.lua, hit_p_angelr.lua, hit_p_beelzeb.lua, hit_p_bwargrey.lua, hit_p_wargrey.lua
-- Runs when a player's Digimon is hit, by an enemy or by a technique for the party, which is carried out only when
-- the player hit is its caster. Works out guarding, damage and the flinch that fits it, and effects such as stun,
-- sleep, bind, poison and lowered attack or power. After damage it updates the HP display and shakes the player's
-- panel.

-- The kind says what hit: 70000 and up an enemy's or trap's attack, 80000 and up a technique for the party, which
-- counts only on its own caster.
local bulletKind = be:MDLgetBulletKind()
local ramNo = be:MDLgetRamNo()
-- 70126 to 70133 strike back from a shielded e_rare (poison) or e_mecha5 (stun). They reach the whole room, so only
-- the player meant, two kinds each, lets them through.
if (bulletKind == 70126 or bulletKind == 70127) and ramNo ~= 0 then
    return
end
if (bulletKind == 70128 or bulletKind == 70129) and ramNo ~= 1 then
    return
end
if (bulletKind == 70130 or bulletKind == 70131) and ramNo ~= 2 then
    return
end
if (bulletKind == 70132 or bulletKind == 70133) and ramNo ~= 3 then
    return
end
-- A technique for the party, such as healing or strengthening: carried out only when the player hit is the caster
-- himself. It then reaches friends within 30, and his skill grows.
if 80000 <= bulletKind and bulletKind < 90000 then
    be:MDLsetDMGTurn(0)
    local effectMagic = be:BLPcalcKoukaMagic()
    be:BLTcalcSkillUp(effectMagic, 0)
-- The player is guarding or the hit does not land: it is parried.
elseif be:MDLisSeqName("SQ_GUARD") == 1 or be:BLPisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local damageValue = be:BLPgetDamageValue()
    -- Magic without damage: the effects are tried in turn while time is 0 (the hit does not do this one). Above 0 it
    -- is the length in frames; below 0 the effect did not take, and the search ends too.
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
                -- Technique Freeze: how much speed (SUBAYASA) is lowered, and MEICHURITSU, meant as the chance to
                -- hit, but the program takes it off the critical rate (a mistake of the original).
                local attackDownTime = be:BLPgetAttackDownTime("SUBAYASA")
                local attackDownTime2 = be:BLPgetAttackDownTime("MEICHURITSU")
                be:MDLsetSD("SETATTACKDOWN", "I<" .. time .. ">/I<" .. attackDownTime .. ">/I<" .. attackDownTime2 .. ">/I<0>/I<0>")
            end
        end
        if time == 0 then
            time = be:BLPgetPowerDownTime("TIME")
            if time > 0 then
                -- Technique Power Down: how much strength (TSUYOSA) and defence (MAMORI) are lowered.
                local powerDownTime = be:BLPgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLPgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- time is still 0, so the hit had none of these effects: shown as a parried blow. Otherwise, even if an
        -- effect did not take (below 0), the player does not turn towards the attacker.
        if time == 0 then
            be:MDLsetSeq("SQ_GUARDR")
        else
            be:MDLsetDMGTurn(0)
        end
    else
        -- A hit with damage: takes the HP and lets the number rise from the player.
        be:MDLaddHp(-damageValue)
        be:MDLdspDamageP(damageValue)
        local damageRank = be:BLPgetDamageRank(be:MDLgetHp(), damageValue)
        -- Rank -1: no reaction. 0, 1 and 2 are a small, middle and large flinch, 3 is dead. The label picks the look
        -- for the element.
        if damageRank == -1 then
        elseif damageRank == 0 then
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
        -- Unless the player is dead, the same hit can also stun, bind and poison.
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
                -- GEDOKU: how hard this poison is to cure.
                local poisonTime3 = be:BLPgetPoisonTime("GEDOKU")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">/I<" .. poisonTime3 .. ">")
            end
        end
        -- The player's HP bar, in percent, and the HP number beside it.
        be:sd("METERCTRL", "hpmt", be:MDLgetRamNo(), "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        be:sd("NUMBERCTRL", "hpnm", be:MDLgetRamNo(), "SETVALUE", "I<" .. be:MDLgetHp() .. ">")
        -- Where the panels of players 1 to 4 stand from left to right. The panel shakes for 16 frames and ends in its
        -- own place.
        local list = {-260, -110, 40, 190}
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -2 .. ",-158,0>/V<0,0,0>")
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -1 .. ",-162,0>/V<0,0,0>", 4)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 1 .. ",-159,0>/V<0,0,0>", 8)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 2 .. ",-161,0>/V<0,0,0>", 12)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 0 .. ",-160,0>/V<0,0,0>", 16)
    end
end
