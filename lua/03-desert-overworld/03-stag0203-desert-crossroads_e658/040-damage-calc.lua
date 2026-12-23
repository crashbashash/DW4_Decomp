-- hit_p_angelr.lua, hit_p_beelzeb.lua, hit_p_girumon.lua, hit_p_hekabut.lua, hit_p_impdrafm.lua, hit_p_bwargrey.lua,
-- hit_p_agumon.lua, hit_p_dorumon.lua, hit_p_dukecrim.lua, hit_p_alpha.lua, hit_p_vmon.lua, hit_p_impdrapm.lua,
-- hit_p_metalgaru.lua, hit_p_susanoo.lua, hit_p_wargrey.lua, hit_p_weregaru.lua
-- When an enemy's attack hits a player's Digimon, works out guard, damage and status effects and updates the HP
-- display. When the count of the fallen (g_deadCheck) reaches 4, stops the enemies and the train, darkens the screen
-- and sends everybody to stag0201, entrance 5.

-- Guarding, or the attack does not land: the blow is only parried.
if be:MDLisSeqName("SQ_GUARD") == 1 or be:BLPisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local damageValue = be:BLPgetDamageValue()
    -- No damage: the attack may still leave a status. They are tried in turn; the first one the attack has ends the
    -- search, even if it does not take (time below 0).
    if damageValue == 0 then
        local time = 0
        -- Attack kinds 70002 and 70046 are magic that only stuns. bKind is not set in this script; where it gets its
        -- value is not shown.
        if (bKind == 70002 or bKind == 70046) and time == 0 then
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
            -- The technique Freeze: lowers speed (SUBAYASA) for a time. The script also asks to lower the chance to
            -- hit (MEICHURITSU), but by a mistake the game lowers the critical rate.
            time = be:BLPgetAttackDownTime("TIME")
            if time > 0 then
                local attackDownTime = be:BLPgetAttackDownTime("SUBAYASA")
                local attackDownTime2 = be:BLPgetAttackDownTime("MEICHURITSU")
                be:MDLsetSD("SETATTACKDOWN", "I<" .. time .. ">/I<" .. attackDownTime .. ">/I<" .. attackDownTime2 .. ">/I<0>/I<0>")
            end
        end
        if time == 0 then
            -- The technique Power Down: lowers strength (TSUYOSA) and defence (MAMORI) for a time.
            time = be:BLPgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLPgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLPgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- The attack has none of these effects: show it as a parried blow. Otherwise, even if the effect did not
        -- take, the Digimon does not turn towards the attacker.
        if time == 0 then
            be:MDLsetSeq("SQ_GUARDR")
        else
            be:MDLsetDMGTurn(0)
        end
    else
        be:MDLaddHp(-damageValue)
        -- How the Digimon reacts: -1 not at all, 0 small, 1 middle, 2 large wound, 3 dead. The label picks the look
        -- for the element.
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
            -- One more has fallen. The start value is not set here; how 4 is reached with fewer than four players is
            -- not shown in this script.
            g_deadCheck = g_deadCheck + 1
            if g_deadCheck == 4 then
                -- All have fallen: enemies stand still, the train stops, the screen goes dark, then the stage
                -- changes.
                be:sd("ENEMY", nil, -1, "OFCTRL")
                be:sd("MODELCTRL", "r_trainz02", 0, "ONFREEZE")
                be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT60", 120)
                be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
                be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLOUT60", "!=0")
                be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<5>", 1)
                be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stag0201", 1)
                be:DMrun()
            end
        end
        -- Whoever survived the hit can also be stunned, bound and poisoned by it.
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
        -- Bring the HP bar and the HP number of this player up to date.
        be:sd("METERCTRL", "hpmt", be:MDLgetRamNo(), "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        be:sd("NUMBERCTRL", "hpnm", be:MDLgetRamNo(), "SETVALUE", "I<" .. be:MDLgetHp() .. ">")
        -- Horizontal place of the status panel of players 1 to 4. The panel is moved by a few points five times, so
        -- it shakes at a hit.
        local list = {-260, -110, 40, 190}
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -2 .. ",-158,0>/V<0,0,0>")
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -1 .. ",-162,0>/V<0,0,0>", 4)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 1 .. ",-159,0>/V<0,0,0>", 8)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 2 .. ",-161,0>/V<0,0,0>", 12)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 0 .. ",-160,0>/V<0,0,0>", 16)
    end
end
