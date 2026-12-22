-- matg14.lua
-- When all players stand in the area while flag 125 (door 5 open) is off, opens door 5, removes its invisible wall
-- and switches the two copies of button 2 over. Then sets flag 125.
if be:MATisAllPlayer() == 1 and be:FLGisOn(125) == 0 then
    be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWEROF")
    be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_d3door", 5, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
    be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWERON", 120)
    be:FLGset(125, 1)
end
