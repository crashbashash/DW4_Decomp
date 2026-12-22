-- matt02.lua
-- Switches damage floors 3 and 4 on while a player is in their area and off when nobody is. Does nothing once
-- g_dmgfloor45 is set, which happens when both buttons have been pressed (flags 168 and 169).
if g_dmgfloor45 ~= 1 then
    if be:MATisPlayer() == 1 then
        be:sd("MODELCTRL", "g_ddamagefloor", 3, "SETLABEL", "SQ_WAIT/ON")
        be:sd("MODELCTRL", "g_ddamagefloor", 4, "SETLABEL", "SQ_WAIT/ON")
    else
        be:sd("MODELCTRL", "g_ddamagefloor", 3, "SETLABEL", "SQ_WAIT/OFF")
        be:sd("MODELCTRL", "g_ddamagefloor", 4, "SETLABEL", "SQ_WAIT/OFF")
    end
end
