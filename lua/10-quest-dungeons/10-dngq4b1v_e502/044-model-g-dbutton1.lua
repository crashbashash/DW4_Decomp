-- matt09.lua
-- Makes floor button 0 ready for use again (its power-on sequence) once no player is left in the area.
if be:MATisPlayer() ~= 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
end
