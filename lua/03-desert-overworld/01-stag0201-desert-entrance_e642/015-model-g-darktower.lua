-- matd05.lua
-- Powers the Dark Tower on while a player is in the area around it, and off again when nobody is.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_darktower", 0, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_darktower", 0, "SQ_POWEROF")
end
