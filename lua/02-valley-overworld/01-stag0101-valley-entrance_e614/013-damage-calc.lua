-- hit_g_cannon01.lua
-- When a cannon is hit, takes 50 HP from it and plays a small hit or, below 50 HP, its destruction; the marker shown
-- over that cannon is then closed. Only techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the
-- like) do nothing to it; fire, ice, thunder, dark and poison techniques hit like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
        if be:MDLgetRamNo() == 0 and be:MDLisLive("i_breakcur", 26) == 1 then
            be:sd("MODELCTRL", "i_breakcur", 26, "SQ_CLOSE")
        elseif be:MDLgetRamNo() == 1 and be:MDLisLive("i_breakcur", 27) == 1 then
            be:sd("MODELCTRL", "i_breakcur", 27, "SQ_CLOSE")
        end
    end
end
