-- hit_p_alpha.lua, hit_p_vmon.lua, hit_p_agumon.lua, hit_p_angelr.lua, hit_p_beelzeb.lua, hit_p_bwargrey.lua,
-- hit_p_dorumon.lua, hit_p_dukecrim.lua, hit_p_girumon.lua, hit_p_hekabut.lua, hit_p_impdrafm.lua,
-- hit_p_impdrapm.lua, hit_p_metalgaru.lua, hit_p_susanoo.lua, hit_p_wargrey.lua, hit_p_weregaru.lua
-- Runs when a player's Digimon is hit: works out guard, damage, stun, sleep, bind and weakening, or carries out a
-- party technique when the player hit is its caster. If one player dies, the quest has failed: its flags, such as 379
-- (quest under way: Captive Dungeon), are cleared and all go to the stage stagML11.
local bulletKind = be:MDLgetBulletKind()
-- Kinds 80000 to 89999 are techniques for the party: no wound. They work only when the player hit is the caster, then
-- reach friends within 30. The call for skill growth is made in either case.
if 80000 <= bulletKind and bulletKind < 90000 then
    be:MDLsetDMGTurn(0)
    local effectMagic = be:BLPcalcKoukaMagic()
    be:BLTcalcSkillUp(effectMagic, 0)
elseif be:MDLisSeqName("SQ_GUARD") == 1 or be:BLPisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local damageValue = be:BLPgetDamageValue()
    -- A hit without damage can only leave an effect. They are tried in turn until one gives a time other than 0.
    if damageValue == 0 then
        local time = 0
        -- 70002 and 70046: enemy magic that does no damage and only stuns.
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
                -- Freeze: takes from speed (SUBAYASA). The script also asks to lower the chance to hit (MEICHURITSU),
                -- but the program takes that off the critical rate, a mistake of the original.
                local attackDownTime = be:BLPgetAttackDownTime("SUBAYASA")
                local attackDownTime2 = be:BLPgetAttackDownTime("MEICHURITSU")
                be:MDLsetSD("SETATTACKDOWN", "I<" .. time .. ">/I<" .. attackDownTime .. ">/I<" .. attackDownTime2 .. ">/I<0>/I<0>")
            end
        end
        if time == 0 then
            time = be:BLPgetPowerDownTime("TIME")
            if time > 0 then
                -- Power Down: takes from strength (TSUYOSA) and defence (MAMORI).
                local powerDownTime = be:BLPgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLPgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        -- No effect at all: the hit is parried.
        if time == 0 then
            be:MDLsetSeq("SQ_GUARDR")
        else
            be:MDLsetDMGTurn(0)
        end
    else
        be:MDLaddHp(-damageValue)
        be:MDLdspDamageP(damageValue)
        -- The reaction: -1 none, 0 small, 1 middle, 2 large, 3 dead. SETLABEL gives the wound the look of the hit's
        -- element.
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
            -- One death is enough to fail the quest. 379: Captive Dungeon under way, 387: its middle reached. 409,
            -- 571 and 424 mark quest progress; for which quest is not known.
            be:FLGset(409, 0)
            be:FLGset(379, 0)
            be:FLGset(387, 0)
            be:FLGset(571, 0)
            be:FLGset(424, 0)
            be:sd("PLAYER", nil, -1, "OFCTRL")
            be:sd("ENEMY", nil, -1, "OFCTRL")
            be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_DDMG")
            -- The scene of failure: the players' displays go, the game-over picture comes, and the quest music fades
            -- into QS_DONOT.
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR", 60)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 60)
            be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_GAMEOVER", 120)
            be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
            be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", "QS_THEME/F<1.0>/F<0.0>/F<30>")
            be:DMsetSD("SOUND", nil, -1, "BGMSTOP", "QS_THEME", 31)
            be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_DONOT", 32)
            be:DMchkSD("SOUND", nil, -1, "ISREADY", "QS_DONOT", "!=1")
            be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_GAMEOVER", "!=0")
            -- A message window over the game-over picture, with one page to confirm.
            be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
            be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
            g_talk = "mess"
            g_page = 0
            g_messPlayerNo = 0
            be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
            be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "QS_DONOT")
            funcOneMessage(mswk61071)
            be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
            be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
            -- Everybody leaves the dungeon, for the usual entrance of stagML11.
            be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 1)
            be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 1)
            be:DMrun()
        end
        -- Who survives the wound can also be stunned or bound by it.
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
        -- Brings the HP bar and the HP number of this player up to date.
        be:sd("METERCTRL", "hpmt", be:MDLgetRamNo(), "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
        be:sd("NUMBERCTRL", "hpnm", be:MDLgetRamNo(), "SETVALUE", "I<" .. be:MDLgetHp() .. ">")
        -- Shakes this player's status panel for 16 frames. The list has the panel's place across the screen for
        -- players 1 to 4.
        local list = {-260, -110, 40, 190}
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -2 .. ",-158,0>/V<0,0,0>")
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -1 .. ",-162,0>/V<0,0,0>", 4)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 1 .. ",-159,0>/V<0,0,0>", 8)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 2 .. ",-161,0>/V<0,0,0>", 12)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 0 .. ",-160,0>/V<0,0,0>", 16)
    end
end
