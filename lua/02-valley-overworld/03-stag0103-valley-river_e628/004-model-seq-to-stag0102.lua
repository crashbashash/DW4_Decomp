-- hit_p_alpha.lua, hit_p_hekabut.lua, hit_p_impdrafm.lua, hit_p_impdrapm.lua, hit_p_metalgaru.lua, hit_p_susanoo.lua,
-- hit_p_vmon.lua, hit_p_angelr.lua, hit_p_beelzeb.lua, hit_p_bwargrey.lua, hit_p_dorumon.lua, hit_p_dukecrim.lua,
-- hit_p_girumon.lua, hit_p_wargrey.lua, hit_p_weregaru.lua, hit_p_agumon.lua
-- Runs when an enemy's attack hits a player's Digimon on the river ride. Unless it is guarded, misses or does no
-- damage, the hit takes a fixed amount from the HP all players share, those of the boat, and none from the player. At
-- the last damage step the game is over and the party is sent back to stag0102.
if be:MDLisSeqName("SQ_GUARD") == 1 or be:BLPisHitCheck() == 0 then
    be:MDLsetSeq("SQ_GUARDR")
else
    -- The damage worked out only decides whether the hit counts; how large it is does not matter.
    local damageValue = be:BLPgetDamageValue()
    if damageValue == 0 then
        be:MDLsetSeq("SQ_GUARDR")
    else
        be:MDLsetSeq("SQ_SDMG")
        -- g_boathp is the boat's HP, 100 at the start; g_dmgnum is the loss per hit, which first.lua sets by the
        -- number of players.
        g_boathp = g_boathp - g_dmgnum
        -- g_meta is what the boat's HP bar shows, in percent. It falls by a part of g_dmgnum that depends on the
        -- number of players, g_pCount.
        if g_pCount == 1 then
            g_meta = g_meta - g_dmgnum * 0.5
        elseif g_pCount == 2 then
            g_meta = g_meta - g_dmgnum * 0.5
        elseif g_pCount == 3 then
            g_meta = g_meta - g_dmgnum * 0.75
        elseif g_pCount == 4 then
            g_meta = g_meta - g_dmgnum
        end
        be:sd("METERCTRL", "boathp", 0, "SETPERCENT", "F<" .. g_meta .. ">")
        -- g_hpnum1 to g_hpnum4 are the boat HP at which it takes on its next damage sequence. They are not set here.
        if g_boathp == g_hpnum1 then
            be:sd("MODELCTRL", "g_boatz01", 0, "SQ_ADAM")
            be:sd("CAMERA", nil, -1, "SHAKE", "15732684/F<0.2>/F<3.0>/F<60.0>")
        elseif g_boathp == g_hpnum2 then
            be:sd("MODELCTRL", "g_boatz01", 0, "SQ_BDAM")
            be:sd("CAMERA", nil, -1, "SHAKE", "15732684/F<0.2>/F<3.0>/F<60.0>")
        elseif g_boathp == g_hpnum3 then
            be:sd("MODELCTRL", "g_boatz01", 0, "SQ_CDAM")
            be:sd("CAMERA", nil, -1, "SHAKE", "15732684/F<0.2>/F<3.0>/F<60.0>")
        -- Last step: the boat is lost. Everybody stops, and the players play their death sequence.
        elseif g_boathp == g_hpnum4 then
            be:sd("MODELCTRL", "g_boatz01", 0, "SQ_DDAM")
            be:sd("PLAYER", nil, -1, "OFCTRL")
            be:sd("ENEMY", nil, -1, "OFCTRL")
            be:sd("PLAYER", nil, -1, "SQ_DDMG", 5)
            -- Healing and the Gate Disk, blocked for the ride, are allowed again.
            be:sd("NDMWPANEL", nil, -1, "NOHEALING", "I<0>")
            be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<0>")
            be:sd("CAMERA", nil, -1, "SHAKE", "15732684/F<0.2>/F<3.0>/F<60.0>")
            -- The game over picture comes after 2 seconds; after 5 the party goes to stag0102, entrance 4.
            be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_GAMEOVER", 120)
            be:sd("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<4>", 300)
            be:sd("STAGECTL", nil, -1, "NEXTSTAGE", "stag0102", 300)
        end
        -- The horizontal places of the four players' status panels.
        local list = {-260, -110, 40, 190}
        -- The hit player's Digimon in the status panel shakes for 16 frames and ends at its usual place.
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -2 .. ",-158,0>/V<0,0,0>")
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + -1 .. ",-162,0>/V<0,0,0>", 4)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 1 .. ",-159,0>/V<0,0,0>", 8)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] + 2 .. ",-161,0>/V<0,0,0>", 12)
        be:sd("MODELCTRL", "i_stpnl02", be:MDLgetRamNo(), "MOVETRANS", "V<" .. list[be:MDLgetRamNo() + 1] .. ",-160,0>/V<0,0,0>", 16)
    end
end
