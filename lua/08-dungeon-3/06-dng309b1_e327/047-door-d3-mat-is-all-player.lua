-- matg14.lua
-- Runs when a player enters or leaves its area. When all players stand in it while flag 125 (door 5 open) is off,
-- opens door 5 without anybody hitting a button, removes its invisible wall, switches the two door buttons over and
-- sets flag 125.
if be:MATisAllPlayer() == 1 and be:FLGisOn(125) == 0 then
    -- The two copies are two buttons for the same door: button 1 opens it, button 0 closes it. SQ_POWERON is given to
    -- the one that can be hit next, SQ_ONLOOP to the other.
    be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWEROF")
    be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
    be:sd("MODELCTRL", "g_d3door", 5, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
    -- Two seconds later button 0 is ready, so that a hit on it can close the door again.
    be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWERON", 120)
    be:FLGset(125, 1)
end
