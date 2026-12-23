-- hit_p_girumon.lua, hit_p_hekabut.lua, hit_p_impdrafm.lua, hit_p_impdrapm.lua, hit_p_metalgaru.lua, hit_p_vmon.lua,
-- hit_p_angelr.lua, hit_p_beelzeb.lua, hit_p_bwargrey.lua, hit_p_dorumon.lua, hit_p_dukecrim.lua, hit_p_susanoo.lua,
-- hit_p_wargrey.lua, hit_p_weregaru.lua, hit_p_alpha.lua, hit_p_agumon.lua
-- Runs when a playable Digimon is hit, by an enemy, a trap or a technique for the party (which works only when it
-- hits its own caster, and then reaches friends within 30). Works out guarding, damage, the flinch that fits it and
-- effects such as stun, sleep, bind, poison and lowered values, then updates the HP display and shakes the player's
-- panel.
local bulletKind = be:MDLgetBulletKind()
-- For a player's model the copy number is the player's number, 0 to 3.
local ramNo = be:MDLgetRamNo()
-- 70126 to 70133 strike back at whoever hit a shielded e_rare (poison) or e_mecha5 (stun). Two kinds per player;
-- everybody else ignores them.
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
-- Kinds 80000 to 89999 are techniques for the party, such as healing: carried out only when the player hit is the
-- caster, for friends within 30; his skill then grows. No turn towards the caster.
if 80000 <= bulletKind and bulletKind < 90000 then
    be:MDLsetDMGTurn(0)
    local effectMagic = be:BLPcalcKoukaMagic()
    be:BLTcalcSkillUp(effectMagic, 0)
-- The player is guarding or the hit does not land: only the parry is played.
elseif be:MDLisSeqName("SQ_GUARD") == 1 or be:BLPisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local damageValue = be:BLPgetDamageValue()
    -- No damage: the hit may be magic that only leaves an effect. Only the first effect it carries is tried; the rest
    -- are skipped even if that one does not take (time below 0).
    if damageValue == 0 then
        local time = 0
        -- 70002 and 70046 are magic that does no damage and only stuns.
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
            -- Technique Freeze: lowers speed (SUBAYASA) for a time. The script also asks to lower the chance to hit
            -- (MEICHURITSU), but the program takes it off the critical rate, a mistake of the original.
            time = be:BLPgetAttackDownTime("TIME")
            if time > 0 then
                local attackDownTime = be:BLPgetAttackDownTime("SUBAYASA")
                local attackDownTime2 = be:BLPgetAttackDownTime("MEICHURITSU")
                be:MDLsetSD("SETATTACKDOWN", "I<" .. time .. ">/I<" .. attackDownTime .. ">/I<" .. attackDownTime2 .. ">/I<0>/I<0>")
            end
        end
        if time == 0 then
            -- Technique Power Down: lowers strength (TSUYOSA) and defence (MAMORI) for a time.
            time = be:BLPgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLPgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLPgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- Time 0: the hit carries none of these effects, so play the parry. Otherwise, even if the effect did not
        -- take (below 0), the player does not turn towards the attacker.
        if time == 0 then
            be:MDLsetSeq("SQ_GUARDR")
        else
            be:MDLsetDMGTurn(0)
        end
    else
        -- A hit with damage: take the HP and show the number.
        be:MDLaddHp(-damageValue)
        be:MDLdspDamageP(damageValue)
        -- How the player reacts: -1 not at all, 0 small, 1 middle, 2 large wound, 3 dead. SETLABEL picks the look for
        -- the element of the hit.
        local damageRank = be:BLPgetDamageRank(be:MDLgetHp(), damageValue)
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
        -- Who survives the hit can also be stunned, bound and poisoned by it, all at once.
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
        -- Bring the HP bar (in percent) and the HP number on the player's panel up to date.
        be:sd("METERCTRL", "hpmt", be:MDLgetRamNo(), "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        be:sd("NUMBERCTRL", "hpnm", be:MDLgetRamNo(), "SETVALUE", "I<" .. be:MDLgetHp() .. ">")
        -- Shake the panel: moved a little every 4 frames, then back to its place. The list has the x position of each
        -- player's panel.
        local list = {-260, -110, 40, 190}
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -2 .. ",-158,0>/V<0,0,0>")
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -1 .. ",-162,0>/V<0,0,0>", 4)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 1 .. ",-159,0>/V<0,0,0>", 8)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 2 .. ",-161,0>/V<0,0,0>", 12)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 0 .. ",-160,0>/V<0,0,0>", 16)
    end
end
