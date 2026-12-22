-- hit_p_dukecrim.lua, hit_p_girumon.lua, hit_p_hekabut.lua, hit_p_impdrafm.lua, hit_p_impdrapm.lua,
-- hit_p_metalgaru.lua, hit_p_susanoo.lua, hit_p_wargrey.lua, hit_p_weregaru.lua, hit_p_angelr.lua, hit_p_beelzeb.lua,
-- hit_p_bwargrey.lua, hit_p_dorumon.lua, hit_p_alpha.lua, hit_p_agumon.lua, hit_p_vmon.lua
-- Runs when a playable Digimon is hit by an enemy: works out guard, damage, stun, poison and other effects, and
-- updates the HP display. If the hit is fatal, it clears flag 409 (quest/act in-progress marker) among others, shows
-- the game over and goes to stagML11.
local bulletKind = be:MDLgetBulletKind()
if 80000 <= bulletKind and bulletKind < 90000 then
    be:MDLsetDMGTurn(0)
    local effectMagic = be:BLPcalcKoukaMagic()
    be:BLTcalcSkillUp(effectMagic, 0)
elseif be:MDLisSeqName("SQ_GUARD") == 1 or be:BLPisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    local damageValue = be:BLPgetDamageValue()
    if damageValue == 0 then
        local time = 0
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
                local attackDownTime = be:BLPgetAttackDownTime("SUBAYASA")
                local attackDownTime2 = be:BLPgetAttackDownTime("MEICHURITSU")
                be:MDLsetSD("SETATTACKDOWN", "I<" .. time .. ">/I<" .. attackDownTime .. ">/I<" .. attackDownTime2 .. ">/I<0>/I<0>")
            end
        end
        if time == 0 then
            time = be:BLPgetPowerDownTime("TIME")
            if time > 0 then
                local powerDownTime = be:BLPgetPowerDownTime("TSUYOSA")
                local powerDownTime2 = be:BLPgetPowerDownTime("MAMORI")
                be:MDLsetSD("SETPOWERDOWN", "I<" .. time .. ">/I<" .. powerDownTime .. ">/I<" .. powerDownTime2 .. ">")
            end
        end
        if time == 0 then
            be:MDLsetSeq("SQ_GUARDR")
        else
            be:MDLsetDMGTurn(0)
        end
    else
        be:MDLaddHp(-damageValue)
        be:MDLdspDamageP(damageValue)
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
            local local_3
            be:FLGset(409, 0)
            be:FLGset(378, 0)
            be:FLGset(571, 0)
            be:FLGset(424, 0)
            be:SYSctlFlagFolder("CLR", 11)
            be:sd("PLAYER", nil, -1, "OFCTRL")
            be:sd("ENEMY", nil, -1, "OFCTRL")
            if be:FLGisOn(121) ~= 1 then
                local_3 = "QS_THEME"
            else
                local_3 = "QS_HURRY"
                be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
            end
            be:MDLsetSD("SETLABEL", "SQ_DDMG/" .. be:BLTgetAttributeStr())
            be:MDLsetSeq("SQ_DDMG")
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR", 60)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 60)
            be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_GAMEOVER", 120)
            be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
            be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", local_3 .. "/F<1.0>/F<0.0>/F<30>")
            be:DMsetSD("SOUND", nil, -1, "BGMSTOP", local_3, 31)
            be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_DONOT", 32)
            be:DMchkSD("SOUND", nil, -1, "ISREADY", "QS_DONOT", "!=1")
            be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_GAMEOVER", "!=0")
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
            be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 1)
            be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 1)
            be:DMrun()
        end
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
                local poisonTime3 = be:BLPgetPoisonTime("GEDOKU")
                be:MDLsetSD("SETPOISON", "I<" .. poisonTime .. ">/I<" .. poisonTime2 .. ">/I<" .. poisonTime3 .. ">")
            end
        end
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
