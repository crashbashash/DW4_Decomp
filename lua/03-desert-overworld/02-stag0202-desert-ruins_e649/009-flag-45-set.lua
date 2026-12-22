-- hit_g_sbutton.lua
-- Runs when one of the four ground buttons (g_sbutton) is hit and remembers which. Once all four count as pressed, it
-- opens the tunnel, keeps the buttons lit and sets flag 45, so that this happens only once.
be:MDLsetDMGTurn(0)
if be:MDLgetRamNo() == 0 then
    g_sbutton00 = 1
end
if be:MDLgetRamNo() == 1 then
    g_sbutton01 = 1
end
if be:MDLgetRamNo() == 2 then
    g_sbutton02 = 1
end
if be:MDLgetRamNo() == 3 then
    g_sbutton03 = 1
end
if be:FLGisOn(45) == 0 and g_sbutton00 == 1 and g_sbutton01 == 1 and g_sbutton02 == 1 and g_sbutton03 == 1 then
    be:sd("MODELCTRL", "g_tunnel02z02", 0, "SQ_SWON")
    be:sd("HITLANDMODEL", "hittunnel02z02", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_sbutton", 0, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_sbutton", 1, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_sbutton", 2, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_sbutton", 3, "SQ_ONLOOP")
    be:FLGset(45, 1)
end
