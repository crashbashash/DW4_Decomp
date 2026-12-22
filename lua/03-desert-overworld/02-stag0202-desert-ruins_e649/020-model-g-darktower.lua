-- matd05.lua
-- Powers dark tower 0 on while a player is in the area around it, and off again when nobody is left there.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_darktower", 0, "SQ_POWERON")
else
    be:sd("MODELCTRL", "g_darktower", 0, "SQ_POWEROF")
end
