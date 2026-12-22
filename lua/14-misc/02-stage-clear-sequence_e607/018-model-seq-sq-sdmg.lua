-- hit_p_angelr.lua, hit_p_impdrapm.lua, hit_p_metalgaru.lua, hit_p_susanoo.lua, hit_p_wargrey.lua, hit_p_agumon.lua,
-- hit_p_alpha.lua, hit_p_vmon.lua, hit_p_beelzeb.lua, hit_p_bwargrey.lua, hit_p_dorumon.lua, hit_p_dukecrim.lua,
-- hit_p_girumon.lua, hit_p_hekabut.lua, hit_p_impdrafm.lua, hit_p_weregaru.lua
-- Runs when a player's Digimon is hit: bullets of kinds 80000 to 89999 apply a magic effect; otherwise the hit is
-- guarded or does damage, with a small, middle or large hit reaction picked at random and a shake of that player's
-- status display.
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
        be:MDLsetSeq("SQ_GUARDR")
    else
        local random = be:SYSgetRandom(7)
        if random == 0 then
            be:MDLsetSeq("SQ_SDMG")
        elseif random == 1 then
            be:MDLsetSeq("SQ_SDMG")
        elseif random == 2 then
            be:MDLsetSeq("SQ_SDMG")
        elseif random == 3 then
            be:MDLsetSeq("SQ_SDMG")
        elseif random == 4 then
            be:MDLsetSeq("SQ_MDMG")
        elseif random == 5 then
            be:MDLsetSeq("SQ_MDMG")
        elseif random == 6 then
            be:MDLsetSeq("SQ_LDMG")
        end
        local list = {-260, -110, 40, 190}
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -2 .. ",-158,0>/V<0,0,0>")
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -1 .. ",-162,0>/V<0,0,0>", 4)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 1 .. ",-159,0>/V<0,0,0>", 8)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 2 .. ",-161,0>/V<0,0,0>", 12)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] .. ",-160,0>/V<0,0,0>", 16)
    end
end
