-- matt25.lua
-- Runs when a player enters or leaves its area: makes the invisible wall 'safewall0' solid while somebody is in the
-- area and passable again when nobody is.
if be:MATisPlayer() == 1 then
    be:sd("HITLANDMODEL", "safewall0", 0, "ONHIT")
else
    be:sd("HITLANDMODEL", "safewall0", 0, "OFFHIT")
end
