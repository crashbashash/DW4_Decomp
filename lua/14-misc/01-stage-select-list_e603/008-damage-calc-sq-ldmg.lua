-- hit_p_dorumon.lua, hit_p_dukecrim.lua, hit_p_vmon.lua, hit_p_alpha.lua, hit_p_agumon.lua, hit_p_angelr.lua,
-- hit_p_beelzeb.lua, hit_p_bwargrey.lua, hit_p_girumon.lua, hit_p_hekabut.lua, hit_p_impdrafm.lua,
-- hit_p_impdrapm.lua, hit_p_metalgaru.lua, hit_p_susanoo.lua, hit_p_wargrey.lua, hit_p_weregaru.lua
-- Runs when a player's Digimon is hit. Works out an enemy's hit: guard, HP loss, the small to large reaction, and
-- effects such as stun, sleep, bind, poison or lowered values; then updates the HP bar and number and shakes the
-- player's status panel. A technique for the party is handled here too, but works only when the player hit is its
-- caster; it then reaches friends within 30.
local bulletKind = be:MDLgetBulletKind()
-- Kinds 80000 to 89999 are techniques for the party, such as healing and strengthening: no damage.
if 80000 <= bulletKind and bulletKind < 90000 then
    be:MDLsetDMGTurn(0)
    -- Tries the technique and the skill gain 501 times for one hit (developers' stage; why is not stated). It works
    -- only if the player hit is the caster, then reaches friends within 30.
    for i = 0, 500 do
        local effectMagic = be:BLPcalcKoukaMagic()
        be:BLTcalcSkillUp(1, 0)
    end
-- Guarding, or the hit does not land: the blow is parried.
elseif be:MDLisSeqName("SQ_GUARD") == 1 or be:BLPisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local damageValue = be:BLPgetDamageValue()
    -- A hit without damage can still leave an effect. They are tried in turn; the first one the hit has ends the
    -- search, even if it did not take (time below 0).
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
            -- Freeze: lowers speed (SUBAYASA) for a time. The script also asks to lower the chance to hit
            -- (MEICHURITSU), but the program takes it off the critical rate, a mistake of the original.
            time = be:BLPgetAttackDownTime("TIME")
            if time > 0 then
                local attackDownTime = be:BLPgetAttackDownTime("SUBAYASA")
                local attackDownTime2 = be:BLPgetAttackDownTime("MEICHURITSU")
                be:MDLsetSD("SETATTACKDOWN", "I<" .. time .. ">/I<" .. attackDownTime .. ">/I<" .. attackDownTime2 .. ">/I<0>/I<0>")
            end
        end
        if time == 0 then
            -- Power Down: lowers strength (TSUYOSA) and defence (MAMORI) for a time.
            time = be:BLPgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLPgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLPgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- The hit has none of these effects: shown as parried. If it has one, even one that did not take, the player
        -- does not turn towards the attacker.
        if time == 0 then
            be:MDLsetSeq("SQ_GUARDR")
        else
            be:MDLsetDMGTurn(0)
        end
    else
        -- A hit with damage: take the HP and let the number rise from the player.
        be:MDLaddHp(-damageValue)
        be:MDLdspDamageP(damageValue)
        local damageRank = be:BLPgetDamageRank(be:MDLgetHp(), damageValue)
        -- Rank of the hit: -1 no reaction, 0 small, 1 middle, 2 large, 3 dead.
        if damageRank == -1 then
        elseif damageRank == 0 then
            -- SETLABEL makes the wound look different for each element (common, fire, ice, thunder, dark).
            be:MDLsetSD("SETLABEL", "SQ_SDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_SDMG")
        elseif damageRank == 1 then
            be:MDLsetSD("SETLABEL", "SQ_MDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_MDMG")
        elseif damageRank == 2 then
            be:MDLsetSD("SETLABEL", "SQ_LDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_LDMG")
        elseif damageRank == 3 then
            -- Dead: the element's look is set for the last wound SQ_DDMG, but the sequence started is the large hit
            -- SQ_LDMG.
            be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_LDMG")
        end
        -- Stun, bind and poison are only given to a player who survived the hit.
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
        -- The player's HP bar, in percent, and the HP number.
        be:sd("METERCTRL", "hpmt", be:MDLgetRamNo(), "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        be:sd("NUMBERCTRL", "hpnm", be:MDLgetRamNo(), "SETVALUE", "I<" .. be:MDLgetHp() .. ">")
        -- Sideways place of the status panel for players 1 to 4. The panel is moved five times, 4 frames apart, so
        -- that it shakes and ends in its place.
        local list = {-260, -110, 40, 190}
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -2 .. ",-158,0>/V<0,0,0>")
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -1 .. ",-162,0>/V<0,0,0>", 4)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 1 .. ",-159,0>/V<0,0,0>", 8)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 2 .. ",-161,0>/V<0,0,0>", 12)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 0 .. ",-160,0>/V<0,0,0>", 16)
    end
end
