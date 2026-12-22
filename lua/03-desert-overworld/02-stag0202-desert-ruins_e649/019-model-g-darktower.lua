-- matd03.lua
-- Powers dark tower 1 on while a player is in the area around it, and off again when nobody is left there.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_darktower", 1, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_darktower", 1, "SQ_POWEROF")
end
