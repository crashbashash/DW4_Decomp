-- hit_p_vmon.lua, hit_p_alpha.lua, hit_p_agumon.lua, hit_p_angelr.lua, hit_p_beelzeb.lua, hit_p_bwargrey.lua,
-- hit_p_dorumon.lua, hit_p_dukecrim.lua, hit_p_girumon.lua, hit_p_hekabut.lua, hit_p_impdrafm.lua,
-- hit_p_impdrapm.lua, hit_p_metalgaru.lua, hit_p_susanoo.lua, hit_p_wargrey.lua, hit_p_weregaru.lua
-- Runs when an enemy's attack or a technique for the party reaches a player's Digimon; the technique is carried out
-- only when it hits its own caster. Works out guarding, damage and the flinch that fits it, and effects such as stun,
-- sleep, bind, poison and lowered values. After damage it updates the HP display and shakes the player's panel.
local bulletKind = be:MDLgetBulletKind()
local ramNo = be:MDLgetRamNo()
-- 70126 to 70133 strike back at whoever hit a shielded e_rare (poison) or e_mecha5 (stun). They fill the room, two
-- kinds for each player; all but the right player ignore them.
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
-- 80000 to 89999: a technique for the party, such as healing or strengthening. It is carried out only if the player
-- hit is the caster, then reaches friends within 30. No damage is worked out.
if 80000 <= bulletKind and bulletKind < 90000 then
    be:MDLsetDMGTurn(0)
    local effectMagic = be:BLPcalcKoukaMagic()
    -- The skill with the technique grows. effectMagic is 1 only if the player hit is the caster himself, so that the
    -- technique was carried out.
    be:BLTcalcSkillUp(effectMagic, 0)
-- The player is guarding or the hit does not land: it is parried.
elseif be:MDLisSeqName("SQ_GUARD") == 1 or be:BLPisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local damageValue = be:BLPgetDamageValue()
    -- A hit without damage: tries the effects in turn, until one gives a time other than 0.
    if damageValue == 0 then
        local time = 0
        -- These two kinds are magic that does no damage and only stuns.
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
            -- Lowers speed (SUBAYASA) for a time. MEICHURITSU means the chance to hit, but the program takes it off
            -- the critical rate, a mistake of the original. The last two values stay 0 for players.
            time = be:BLPgetAttackDownTime("TIME")
            if time > 0 then
                local attackDownTime = be:BLPgetAttackDownTime("SUBAYASA")
                local attackDownTime2 = be:BLPgetAttackDownTime("MEICHURITSU")
                be:MDLsetSD("SETATTACKDOWN", "I<" .. time .. ">/I<" .. attackDownTime .. ">/I<" .. attackDownTime2 .. ">/I<0>/I<0>")
            end
        end
        if time == 0 then
            -- Lowers strength (TSUYOSA) and defence (MAMORI) for a time.
            time = be:BLPgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLPgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLPgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- 0: no effect at all, so the hit is parried. Otherwise the player does not turn towards the attacker.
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
            -- SETLABEL makes the sequence begin at the label of the hit's element, so the same wound looks different
            -- for each.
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
                -- GEDOKU: how hard the poison is to cure.
                local poisonTime3 = be:BLPgetPoisonTime("GEDOKU")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">/I<" .. poisonTime3 .. ">")
            end
        end
        -- The HP bar, in percent, and the HP number on the player's panel.
        be:sd("METERCTRL", "hpmt", be:MDLgetRamNo(), "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        be:sd("NUMBERCTRL", "hpnm", be:MDLgetRamNo(), "SETVALUE", "I<" .. be:MDLgetHp() .. ">")
        -- Where the panels of players 1 to 4 stand on the screen, from left to right.
        local list = {-260, -110, 40, 190}
        -- The panel shakes: five small moves, four frames apart, the last one back to its place.
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -2 .. ",-158,0>/V<0,0,0>")
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -1 .. ",-162,0>/V<0,0,0>", 4)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 1 .. ",-159,0>/V<0,0,0>", 8)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 2 .. ",-161,0>/V<0,0,0>", 12)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 0 .. ",-160,0>/V<0,0,0>", 16)
    end
end
