-- matt24.lua
-- Makes the invisible wall 'safewall1' solid while a player is in its area, and passable again when nobody is left
-- there. Runs when a player enters or leaves the area.
if be:MATisPlayer() == 1 then
    be:sd("HITLANDMODEL", "safewall1", 0, "ONHIT")
else
    be:sd("HITLANDMODEL", "safewall1", 0, "OFFHIT")
end
