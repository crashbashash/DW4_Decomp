-- hit_g_sbutton.lua
-- When one of the four boss gate buttons is hit, marks it as pressed. Once all four count as pressed, opens the boss
-- gate, keeps the buttons on and sets flag 62, so that the gate is open on later visits.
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
if be:FLGisOn(62) == 0 and g_sbutton00 == 1 and g_sbutton01 == 1 and g_sbutton02 == 1 and g_sbutton03 == 1 then
    be:sd("MODELCTRL", "g_bossgatez03", 0, "SQ_SWON")
    be:sd("HITLANDMODEL", "hitbossgatez03", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_sbutton", 0, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_sbutton", 1, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_sbutton", 2, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_sbutton", 3, "SQ_ONLOOP")
    be:FLGset(62, 1)
end
